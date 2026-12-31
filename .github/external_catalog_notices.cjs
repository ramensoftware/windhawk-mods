// @ts-check
// Tells the authors of the pull requests that the external catalog lists, the
// unreviewed mods that Windhawk can show, what being listed means.
//
// Loaded by actions/github-script from the deploy workflow. All API calls run
// as the windhawk-reviewer app.

/** @typedef {import('@actions/github-script').AsyncFunctionArguments} ScriptArguments */
/** @typedef {ScriptArguments['github']} Github */
/** @typedef {ScriptArguments['context']} Context */
/** @typedef {ScriptArguments['core']} Core */

/** @typedef {Awaited<ReturnType<Github['rest']['issues']['listComments']>>['data'][number]} RestComment */

/**
 * A pull request listed at a commit it has no notice of, as externalCatalog.ts
 * finds it.
 *
 * @typedef {{ prNumber: number, commit: string, firstNotice: boolean }} Notice
 */

const WIKI_URL =
  'https://github.com/ramensoftware/windhawk-mods/wiki/Adapting-reviews-to-the-AI-era';

const IMPROVING_CHANCES_URL = `${WIKI_URL}#improving-your-submissions-chances`;

const READY_FOR_REVIEWER_COMMAND = '/ready-for-reviewer';

// Opens a notice and stamps the commit it covers, which is how externalCatalog.ts
// tells the listings that have a notice.
const NOTICE_MARKER_PATTERN = /^<!--\s*external-catalog\s+sha=([0-9a-f]{40})\s*-->/;

// GitHub asks for a pause of at least a second between requests that create
// content, and a full scan can find many pull requests without a notice.
const POST_INTERVAL_MS = 1000;

/**
 * @param {unknown} value
 * @returns {value is Notice}
 */
function isNotice(value) {
  if (typeof value !== 'object' || value === null) {
    return false;
  }

  const { prNumber, commit, firstNotice } = /** @type {Record<string, unknown>} */ (value);
  return (
    typeof prNumber === 'number' &&
    Number.isSafeInteger(prNumber) &&
    prNumber > 0 &&
    typeof commit === 'string' &&
    /^[0-9a-f]{40}$/.test(commit) &&
    typeof firstNotice === 'boolean'
  );
}

/**
 * The notices come from the deploy's build job, which runs third-party
 * packages, so only well-formed ones are accepted, and the text is this
 * script's own.
 *
 * @param {string} json
 * @returns {Notice[]}
 */
function parseNotices(json) {
  const notices = JSON.parse(json);
  if (!Array.isArray(notices) || !notices.every(isNotice)) {
    throw new Error(`Malformed notices: ${json}`);
  }

  return notices;
}

/**
 * @param {Notice} notice
 * @returns {string}
 */
function formatNotice({ commit, firstNotice }) {
  const shortSha = commit.slice(0, 7);
  const lead = firstNotice
    ? `This mod is now listed in Windhawk as an unreviewed mod, at commit ${shortSha}.`
    : `The Windhawk listing of this mod was updated to commit ${shortSha}.`;

  return (
    `<!-- external-catalog sha=${commit} -->\n` +
    `${lead}\n\n` +
    "Being listed isn't an approval. It lets users of Windhawk 2.0 beta 1 and newer who turn on " +
    "\"Show external mods\" in the settings install the mod before it's reviewed, and Windhawk tracks its " +
    'users and ratings, as it does for regular mods. The mod stays listed until this pull request is merged ' +
    `or closed, and later commits reach users only after you comment \`${READY_FOR_REVIEWER_COMMAND}\` again.\n\n` +
    'Reviews focus on the submissions that stand out, for example for their quality or user demand, so this ' +
    'pull request may wait longer or not be reviewed at all. ' +
    `See [Improving your submission's chances](${IMPROVING_CHANCES_URL}) for what makes a review more likely, ` +
    `and [Adapting reviews to the AI era](${WIKI_URL}) for the background.`
  );
}

/**
 * @param {object} params
 * @param {Github} params.github
 * @param {string} params.owner
 * @param {string} params.repo
 * @param {string} params.botLogin
 * @param {Notice} params.notice
 * @returns {Promise<boolean>}
 */
async function hasNotice({ github, owner, repo, botLogin, notice }) {
  /** @type {RestComment[]} */
  const comments = await github.paginate(github.rest.issues.listComments, {
    owner,
    repo,
    issue_number: notice.prNumber,
    per_page: 100,
  });

  return comments.some(
    (comment) =>
      comment.user?.login === botLogin &&
      (comment.body ?? '').match(NOTICE_MARKER_PATTERN)?.[1] === notice.commit,
  );
}

/**
 * Posts each notice that its pull request doesn't have yet, which makes a
 * re-run of the job safe. A failed notice doesn't hold up the others, and fails
 * the job once they're posted.
 *
 * @param {object} params
 * @param {Github} params.github
 * @param {Context} params.context
 * @param {Core} params.core
 * @param {string} params.botLogin
 * @param {string} params.noticesJson
 */
async function postNotices({ github, context, core, botLogin, noticesJson }) {
  const { owner, repo } = context.repo;
  const notices = parseNotices(noticesJson);

  let posted = 0;
  let failed = 0;

  for (const notice of notices) {
    const { prNumber, commit } = notice;

    try {
      if (await hasNotice({ github, owner, repo, botLogin, notice })) {
        core.info(`Pull request #${prNumber} already has a notice of ${commit}`);
        continue;
      }

      if (posted > 0) {
        await new Promise((resolve) => setTimeout(resolve, POST_INTERVAL_MS));
      }

      await github.rest.issues.createComment({
        owner,
        repo,
        issue_number: prNumber,
        body: formatNotice(notice),
      });
      posted++;
      core.info(`Posted a notice of ${commit} on pull request #${prNumber}`);
    } catch (error) {
      failed++;
      core.error(`Posting a notice of ${commit} on pull request #${prNumber} failed: ${error}`);
    }
  }

  if (failed > 0) {
    core.setFailed(`${failed} of ${notices.length} notices failed`);
  }
}

module.exports = {
  postNotices,
};
