// @ts-check
// Posts the reviews that a moderator marked as issues, the bug reports and
// feature requests that users wrote as reviews of a mod, to an issue of the
// mod's own. The issue's body explains where its comments come from, and each
// review is a comment, with its replies, starting with the first one. The
// issue is opened with its mod label, so issue_mod_tags.cjs leaves it alone,
// and the body mentions the mod's author in place of the tagger's comment.
//
// Loaded by actions/github-script from the deploy workflow. All API calls run
// as the windhawk-reviewer app.

const crypto = require('node:crypto');

const {
  OWN_MODS_AUTHOR,
  fetchJson,
  loadCatalog,
  createModLabel,
  modAuthorLogin,
  modLink,
  modAuthorComment,
} = require('./issue_mod_tags.cjs');

/** @typedef {import('@actions/github-script').AsyncFunctionArguments} ScriptArguments */
/** @typedef {ScriptArguments['github']} Github */
/** @typedef {ScriptArguments['context']} Context */
/** @typedef {ScriptArguments['core']} Core */

/** @typedef {import('./issue_mod_tags.cjs').CatalogMod} CatalogMod */

/** @typedef {Awaited<ReturnType<Github['rest']['issues']['listForRepo']>>['data'][number]} RestIssue */
/** @typedef {Awaited<ReturnType<Github['rest']['issues']['listComments']>>['data'][number]} RestComment */

/**
 * A row of the update server's reviews/get_issues.php: an approved review
 * that's marked as an issue, or an approved reply to one, in ascending id.
 *
 * @typedef {object} IssueReview
 * @property {number} id
 * @property {string} modId
 * @property {number | null} parentId
 * @property {number} timestamp Unix seconds.
 * @property {string} authorName
 * @property {string | null} modVersion
 * @property {string} content Markdown, with `\n` line breaks.
 */

/** @typedef {{ review: IssueReview, replies: IssueReview[] }} Thread */

/** @typedef {{ number: number, state: string, body?: string | null }} ModIssue */

const ISSUE_REVIEWS_URL = 'https://update.windhawk.net/reviews/get_issues.php';

// Every issue that the script opens has it, which is how they're found.
const LABEL = 'from-reviews';
const LABEL_COLOR = 'c5def5';
const LABEL_DESCRIPTION = 'Bug reports and feature requests that were posted as mod reviews';

// Opens the body of a mod's issue. Its synced value is the fingerprint of the
// mod's comments as of the last run that brought them all in line, so a run
// reads the comments of only the mods whose reviews changed since.
const ISSUE_MARKER_PATTERN = /^<!--\s*review-issues\s+mod=([A-Za-z0-9._-]+)(?:\s+synced=([0-9a-f]+))?\s*-->/;
// Opens the comment of a review.
const COMMENT_MARKER_PATTERN = /^<!--\s*review-issues\s+review=(\d+)\s*-->/;

// GitHub asks for a pause of at least a second between requests that create
// content, and allows about 500 of them an hour, so a large batch, like the
// one after many reviews are marked at once, is spread over several runs.
const WRITE_INTERVAL_MS = 1000;
const MAX_WRITES_PER_RUN = 100;

const ZERO_WIDTH_SPACE = '\u200B';

/**
 * Spaces out the requests that create or change content, and counts them.
 */
class Writer {
  count = 0;
  // Set when something is left for the next run.
  deferred = false;

  get exhausted() {
    return this.count >= MAX_WRITES_PER_RUN;
  }

  /**
   * @template T
   * @param {() => Promise<T>} request
   * @returns {Promise<T>}
   */
  async write(request) {
    if (this.count > 0) {
      await new Promise((resolve) => setTimeout(resolve, WRITE_INTERVAL_MS));
    }
    this.count++;
    return request();
  }
}

/**
 * @param {unknown} value
 * @returns {value is number}
 */
function isId(value) {
  return typeof value === 'number' && Number.isSafeInteger(value) && value > 0;
}

/**
 * @param {unknown} value
 * @returns {value is IssueReview}
 */
function isIssueReview(value) {
  if (typeof value !== 'object' || value === null) {
    return false;
  }

  const { id, modId, parentId, timestamp, authorName, modVersion, content } =
    /** @type {Record<string, unknown>} */ (value);
  return (
    isId(id) &&
    typeof modId === 'string' &&
    /^[A-Za-z0-9._-]+$/.test(modId) &&
    (parentId === null || isId(parentId)) &&
    typeof timestamp === 'number' &&
    Number.isSafeInteger(timestamp) &&
    typeof authorName === 'string' &&
    (modVersion === null || typeof modVersion === 'string') &&
    typeof content === 'string'
  );
}

/**
 * @param {unknown} rows
 * @returns {IssueReview[]}
 */
function parseIssueReviews(rows) {
  if (!Array.isArray(rows) || !rows.every(isIssueReview)) {
    throw new Error(`Malformed response from ${ISSUE_REVIEWS_URL}`);
  }

  return rows;
}

/**
 * The threads of each mod, a thread being a review and its replies, all in
 * ascending id.
 *
 * @param {IssueReview[]} rows
 * @returns {Map<string, Thread[]>}
 */
function groupThreads(rows) {
  /** @type {Map<number, Thread>} */
  const threads = new Map();
  /** @type {Map<string, Thread[]>} */
  const threadsByMod = new Map();
  for (const row of rows) {
    if (row.parentId !== null) {
      continue;
    }

    const thread = { review: row, replies: [] };
    threads.set(row.id, thread);
    const modThreads = threadsByMod.get(row.modId);
    if (modThreads) {
      modThreads.push(thread);
    } else {
      threadsByMod.set(row.modId, [thread]);
    }
  }

  for (const row of rows) {
    if (row.parentId !== null) {
      threads.get(row.parentId)?.replies.push(row);
    }
  }

  return threadsByMod;
}

/**
 * The text with what GitHub acts on outside the comment made inert: mentions,
 * which notify, and references and links to issues and pull requests, which
 * add an event to the one referenced. A zero-width space breaks up a mention
 * or a reference, and a link goes through redirect.github.com, which GitHub
 * keeps for links that shouldn't be tracked.
 *
 * @param {string} text
 * @returns {string}
 */
function defuse(text) {
  return text
    .replace(/(?<![\w/])@(?=[A-Za-z0-9])/g, `@${ZERO_WIDTH_SPACE}`)
    .replace(/(?<!&)#(?=\d)/g, `#${ZERO_WIDTH_SPACE}`)
    .replace(/\bGH-(?=\d)/gi, (match) => `${match}${ZERO_WIDTH_SPACE}`)
    .replace(/\b(?:https?:\/\/(?:www\.)?|www\.)github\.com\//gi, 'https://redirect.github.com/');
}

/**
 * The text on one line, with the characters that Markdown gives a meaning
 * there escaped.
 *
 * @param {string} text
 * @returns {string}
 */
function escapeInline(text) {
  return text.replace(/\s+/g, ' ').replace(/[\\`*_[\]<>&~]/g, '\\$&');
}

/**
 * @param {string} text
 * @returns {string}
 */
function quote(text) {
  return text
    .split('\n')
    .map((line) => (line === '' ? '>' : `> ${line}`))
    .join('\n');
}

/**
 * @param {IssueReview} post
 * @param {string} verb
 * @returns {string}
 */
function formatPost(post, verb) {
  const date = new Date(post.timestamp * 1000).toISOString().slice(0, 10);
  const version = post.modVersion ? `, using version ${defuse(escapeInline(post.modVersion))}` : '';
  return `**${defuse(escapeInline(post.authorName))}** ${verb} on ${date}${version}:\n\n${quote(defuse(post.content))}`;
}

/**
 * The comment of a review, which holds its replies too, so that a reply never
 * ends up apart from what it answers.
 *
 * @param {Thread} thread
 * @returns {string}
 */
function formatThread({ review, replies }) {
  return [
    `<!-- review-issues review=${review.id} -->`,
    formatPost(review, 'wrote'),
    ...replies.map((reply) => formatPost(reply, 'replied')),
  ].join('\n\n');
}

/**
 * A short hash of the comments, which changes with any of their text.
 *
 * @param {string[]} bodies
 * @returns {string}
 */
function fingerprintOf(bodies) {
  return crypto.createHash('sha256').update(bodies.join('\n')).digest('hex').slice(0, 16);
}

/**
 * @param {string} modId
 * @param {string} [fingerprint]
 * @returns {string}
 */
function issueMarker(modId, fingerprint) {
  return `<!-- review-issues mod=${modId}${fingerprint ? ` synced=${fingerprint}` : ''} -->`;
}

/**
 * @param {object} params
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {CatalogMod} params.mod
 * @param {string} params.authorLogin The login to mention as the mod's author,
 *   or an empty string.
 * @returns {string}
 */
function formatIssueBody({ owner, repo, mod, authorLogin }) {
  const modLines = authorLogin ? modAuthorComment(mod, authorLogin, true) : `Mod: ${modLink(mod)}`;
  return (
    `${issueMarker(mod.id)}\n` +
    'This issue keeps the reviews of this mod that are bug reports or feature requests.\n\n' +
    'Reviews are there to tell other users what a mod is like, so the ones that are written for the ' +
    "mod's author instead aren't shown with the others in Windhawk and on windhawk.net. What they " +
    'report is still worth keeping, so each one that a moderator marks is posted here as a comment. ' +
    'Each comment is a separate review, and the comments may be about unrelated things.\n\n' +
    "The people who wrote them aren't notified of anything posted here, so they may not see a reply. " +
    'To report a bug or suggest a feature yourself, ' +
    `[open a new issue](https://github.com/${owner}/${repo}/issues/new/choose).\n\n` +
    modLines
  );
}

/**
 * The issue that the script opened for each mod. If a mod has more than one,
 * the first one is kept.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {string} params.botLogin
 * @returns {Promise<Map<string, ModIssue>>}
 */
async function findIssues({ github, owner, repo, botLogin }) {
  /** @type {RestIssue[]} */
  const issues = await github.paginate(github.rest.issues.listForRepo, {
    owner,
    repo,
    labels: LABEL,
    state: 'all',
    per_page: 100,
  });

  /** @type {Map<string, ModIssue>} */
  const issuesByMod = new Map();
  for (const issue of issues) {
    if (issue.pull_request || issue.user?.login !== botLogin) {
      continue;
    }

    const modId = (issue.body ?? '').match(ISSUE_MARKER_PATTERN)?.[1];
    if (!modId) {
      continue;
    }

    const kept = issuesByMod.get(modId);
    if (!kept || issue.number < kept.number) {
      issuesByMod.set(modId, issue);
    }
  }

  return issuesByMod;
}

/**
 * The script's comment of each review on the issue.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {string} params.botLogin
 * @param {number} params.issueNumber
 * @returns {Promise<Map<number, RestComment>>}
 */
async function findComments({ github, owner, repo, botLogin, issueNumber }) {
  /** @type {RestComment[]} */
  const comments = await github.paginate(github.rest.issues.listComments, {
    owner,
    repo,
    issue_number: issueNumber,
    per_page: 100,
  });

  /** @type {Map<number, RestComment>} */
  const commentsByReview = new Map();
  for (const comment of comments) {
    if (comment.user?.login !== botLogin) {
      continue;
    }

    const reviewId = Number((comment.body ?? '').match(COMMENT_MARKER_PATTERN)?.[1]);
    if (reviewId && !commentsByReview.has(reviewId)) {
      commentsByReview.set(reviewId, comment);
    }
  }

  return commentsByReview;
}

/**
 * @param {object} params
 * @param {Github} params.github
 * @param {string} params.owner
 * @param {string} params.repo
 */
async function createLabel({ github, owner, repo }) {
  try {
    await github.rest.issues.createLabel({ owner, repo, name: LABEL, color: LABEL_COLOR, description: LABEL_DESCRIPTION });
  } catch (error) {
    // The label already exists.
    if (/** @type {{ status?: number }} */ (error).status !== 422) {
      throw error;
    }
  }
}

/**
 * Opens the mod's issue. Its author is mentioned as the tagger would, except
 * for OWN_MODS_AUTHOR, and the mention subscribes them to the comments.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {Core} params.core
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {CatalogMod} params.mod
 * @param {Writer} params.writer
 * @returns {Promise<ModIssue>}
 */
async function openIssue({ github, core, owner, repo, mod, writer }) {
  await writer.write(() => createLabel({ github, owner, repo }));
  const modLabel = await writer.write(() => createModLabel({ github, core, owner, repo, mod }));
  const authorLogin = mod.handle && mod.handle.toLowerCase() !== OWN_MODS_AUTHOR ? await modAuthorLogin(github, mod) : '';

  const { data: issue } = await writer.write(() =>
    github.rest.issues.create({
      owner,
      repo,
      title: `[${mod.name}] Bug reports and feature requests from reviews`,
      body: formatIssueBody({ owner, repo, mod, authorLogin }),
      labels: [LABEL, modLabel],
    }),
  );
  core.info(`Opened issue #${issue.number} for ${mod.id}`);
  return issue;
}

/**
 * Brings the mod's issue in line with its threads: posts the ones it doesn't
 * have and updates the ones that changed. A closed issue is reopened for a new
 * thread. A thread that's no longer marked keeps its comment. The fingerprint
 * goes in the issue's marker only once every comment is in line, so a run that
 * stops partway leaves the mod to be read and finished by the next one.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {Core} params.core
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {string} params.botLogin
 * @param {CatalogMod} params.mod
 * @param {Thread[]} params.threads
 * @param {ModIssue | undefined} params.issue
 * @param {Writer} params.writer
 */
async function syncMod({ github, core, owner, repo, botLogin, mod, threads, issue, writer }) {
  const formatted = threads.map((thread) => ({ thread, body: formatThread(thread) }));
  const fingerprint = fingerprintOf(formatted.map(({ body }) => body));
  if (issue && (issue.body ?? '').match(ISSUE_MARKER_PATTERN)?.[2] === fingerprint) {
    return;
  }

  // The fingerprint at least is left to write.
  if (writer.exhausted) {
    writer.deferred = true;
    return;
  }

  const comments = issue
    ? await findComments({ github, owner, repo, botLogin, issueNumber: issue.number })
    : new Map();

  const changes = formatted.filter(({ thread, body }) => {
    const comment = comments.get(thread.review.id);
    return !comment || (comment.body ?? '').replace(/\r\n/g, '\n') !== body;
  });

  const target = issue ?? (await openIssue({ github, core, owner, repo, mod, writer }));
  const issueNumber = target.number;
  if (issue?.state === 'closed' && changes.some(({ thread }) => !comments.has(thread.review.id))) {
    await writer.write(() => github.rest.issues.update({ owner, repo, issue_number: issueNumber, state: 'open' }));
    core.info(`Reopened issue #${issueNumber} for a new review`);
  }

  for (const { thread, body } of changes) {
    if (writer.exhausted) {
      writer.deferred = true;
      return;
    }

    const reviewId = thread.review.id;
    const comment = comments.get(reviewId);
    if (comment) {
      await writer.write(() => github.rest.issues.updateComment({ owner, repo, comment_id: comment.id, body }));
      core.info(`Updated the comment of review ${reviewId} on issue #${issueNumber}`);
    } else {
      await writer.write(() => github.rest.issues.createComment({ owner, repo, issue_number: issueNumber, body }));
      core.info(`Posted review ${reviewId} on issue #${issueNumber}`);
    }
  }

  if (writer.exhausted) {
    writer.deferred = true;
    return;
  }

  // Only the marker is replaced, which keeps an edit of the rest of the body.
  const body = (target.body ?? '').replace(ISSUE_MARKER_PATTERN, issueMarker(mod.id, fingerprint));
  await writer.write(() => github.rest.issues.update({ owner, repo, issue_number: issueNumber, body }));
}

/**
 * Posts the reviews that are marked as issues. A failed mod doesn't hold up
 * the others, and fails the job once they're done. Everything posted is found
 * again by its marker, which makes a re-run safe.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {Context} params.context
 * @param {Core} params.core
 * @param {string} params.botLogin
 */
async function syncReviewIssues({ github, context, core, botLogin }) {
  const { owner, repo } = context.repo;
  const threadsByMod = groupThreads(parseIssueReviews(await fetchJson(ISSUE_REVIEWS_URL)));
  if (threadsByMod.size === 0) {
    core.info('No reviews are marked as issues');
    return;
  }

  const mods = new Map((await loadCatalog()).map((mod) => [mod.id, mod]));
  const issuesByMod = await findIssues({ github, owner, repo, botLogin });
  const writer = new Writer();

  let attempted = 0;
  let failed = 0;
  for (const [modId, threads] of threadsByMod) {
    const mod = mods.get(modId);
    if (!mod) {
      // The review stays on the server, and is posted if the mod returns.
      core.warning(`Skipping the reviews of ${modId}, which isn't in the catalog`);
      continue;
    }

    attempted++;
    try {
      await syncMod({ github, core, owner, repo, botLogin, mod, threads, issue: issuesByMod.get(modId), writer });
    } catch (error) {
      failed++;
      core.error(`Posting the reviews of ${modId} failed: ${error}`);
    }
  }

  if (writer.deferred) {
    core.info(`Stopped after ${writer.count} writes, the rest are posted by the next run`);
  }

  if (failed > 0) {
    core.setFailed(`Posting the reviews of ${failed} of ${attempted} mods failed`);
  }
}

module.exports = {
  syncReviewIssues,
};
