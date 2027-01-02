// ==WindhawkMod==
// @id              media-player-dsp
// @name            Media Player DSP
// @description     The sound of AudioBurst FX / AudiophileX in Windows Media Player (classic and new), rebuilt from the original's amp presets
// @version         0.7.9
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         wmplayer.exe
// @include         Microsoft.Media.Player.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Media Player DSP

Brings back the sound of QO Labs' AudioBurst FX / AudiophileX, a Winamp plugin
from 2008, in Windows Media Player (classic, `wmplayer.exe`) and the new Media
Player. The mod sits between the player and Windows' audio engine (WASAPI), so
it works on whatever the player plays.

The four AudiophileX amps (Natural, Reference, Euphonic, Dynamic-XSPL), the nine
PowerFX presets and Studio Sound FX run on one engine, rebuilt around the
original's own preset data: a 23-band EQ, a 7-band crossover with per-band
gain, compression, transient shaping and limiting, a global compressor and
limiter, stereo width and room reverb. How the original used each number had
to be worked out, so the sound is close to the original, not identical to it.
The DSP keeps its loudness matched to normal playback as you listen
(K-weighted, the way LUFS is measured): 1 dB louder by default, never
quieter. A lookahead limiter keeps peaks just below full scale.

A Windhawk button switches Main power: lit when on, faded when off. It sits
in the new Media Player's control bar, left of the captions button, and in
classic Windows Media Player right of the volume slider. Right-click it for
quick settings: the active FX, amp, loudness, HQ processing, the frequency
curve (new Media Player), the crossfader, beeps and the output limiter. The
button and its menu remember what they set; changing the same setting in
Windhawk replaces it. Switching Main power, or changing any setting during
playback, crossfades over 40 ms, so there are no clicks or gaps.

![The power button in Media Player's control bar, switched off and on, in the dark and then the light theme](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/81ebac996942f2e27c1d522ac1cb6958c2a107f7/power-button.gif)

![The power button's quick settings menu, with the Amp selection and Loudness submenus](https://raw.githubusercontent.com/akilluminati47/windhawk-mods/81ebac996942f2e27c1d522ac1cb6958c2a107f7/quick-settings.gif)

The output settings work on the processed sound: bit depth (reduced with
dither, never above the player's own format), mono or stereo fold-down,
fade-ins where the sound starts fresh (player open, track play, seek or
skip), short beeps on playback events, and a frequency curve (the new Media
Player only): a strip above the playback controls, drawn in the player itself
in its own colours (Windows hides any separate window the player's process
opens), and the pages and the Now playing view end above it. Pause, unpause and stop can't fade: by
the time the player stops, Windows already holds the sound around it.

The original's buffer and resampler settings aren't here: the player and
Windows' audio engine own buffering and the output sample rate, and a mod
in between can't change them without breaking playback.

Sound the player was already playing when the mod loaded (turned on or
updated during playback) isn't processed until the player opens its audio
again: if nothing changes, restart the player.

The new Media Player also takes a Play queue command from a small helper
program, for a desktop or taskbar shortcut that opens Media Player straight
on its Play queue. The helper's source and a shortcut script are in the
project's repository: https://github.com/akilluminati47/media-player-dsp

Two processing modes:

* **Exact**: single-rate processing, as the original did it.
* **HQ**: the amp saturation runs 4x oversampled, so it adds no aliasing.

All processing is in 64-bit floating point. Integer output gets TPDF dither.
With Main power off, or Active FX set to (none) with the volume at full, the
audio passes through bit for bit.

This mod isn't affiliated with or endorsed by QO Labs.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mode: exact
  $name: Processing mode
  $description: >-
    Exact runs single-rate like the original. HQ runs the amp saturation 4x
    oversampled, with no aliasing. The power button's menu in Media Player
    sets this too; its choice wins until this is changed here
  $options:
  - exact: Exact (single rate, like the original)
  - hq: HQ (4x oversampled saturation)
- power: true
  $name: Main power
  $description: >-
    Off passes the audio through untouched, to hear the difference compared
    with normal playback. The Windhawk button in Media Player's control bar
    switches it too; changing it here overrides the button
- activeFx: audiophileX
  $name: Active FX component
  $description: >-
    The original runs one FX component at a time. The power button's menu in
    Media Player sets this too; its choice wins until this is changed here
  $options:
  - audiophileX: AudiophileX
  - powerFx: PowerFX
  - studioSoundFx: Studio Sound FX
  - none: (none)
- loudness: plus1
  $name: Loudness
  $description: >-
    The DSP's level compared with normal playback, measured as you listen
    (K-weighted, like LUFS). It never plays quieter than normal playback.
    The power button's menu in Media Player sets this too; its choice wins
    until this is changed here
  $options:
  - plus1: 1 dB louder than normal playback
  - plus2: 2 dB louder
  - plus3: 3 dB louder
  - match: Same loudness as normal playback
- showButton: true
  $name: Power button in the player
  $description: >-
    A Windhawk button in the player's control bar (the new Media Player: left
    of the captions button; classic Windows Media Player: right of the volume
    slider): lit when Main power is on, faded when off. Clicking it
    switches Main power and remembers it; right-clicking it opens quick
    settings, remembered the same way (also when the mod is turned off and on)
    until the same setting is changed here
- audiophileX:
  - ampType: natural
    $name: Amp selection
    $description: >-
      The four styles of amp on the AudiophileX dial. The power button's menu
      in Media Player sets this too; its choice wins until this is changed here
    $options:
    - natural: "Natural: tight presentation, natural vocal and fast bass"
    - reference: "Reference: rhythmic presentation, individual sounds separated"
    - euphonic: "Euphonic: rich presentation with a wide soundstage"
    - dynamicXspl: "Dynamic-XSPL: extreme bass and maximum dynamics"
  - ampSwitching: auto
    $name: AudiophileX mode
    $description: >-
      Tube: natural presentation, rich and warm midrange (white light). Solid
      state: high resolution detail, dynamic and powerful bass (blue light).
      Adaptive switches between them to suit the music
    $options:
    - auto: "[Auto] Adaptive tube / solid state switching"
    - tube: "[Manual] Tube amp"
    - solidState: "[Manual] Solid state amp"
  - magnitude: 0
    $name: Amplifier positioning (magnitude)
    $description: >-
      -23 to 23, the mouse wheel in the original. Scales how strongly the amp
      works the dynamics: -23 is half, 23 is double
  - speakerPosition: 0
    $name: Virtual speaker (soundstage)
    $description: >-
      -23 (inwards) to 23 (outwards). Outwards increases the soundstage,
      adding depth and richness; inwards decreases it, adjusting focus and
      balance
  - speakerMode: speakers
    $name: Speaker mode
    $description: Headphones adds a gentle crossfeed between the ears
    $options:
    - speakers: Speakers
    - headphones: Headphones
  - limiter: auto
    $name: AudiophileX limiter
    $description: >-
      The amp's own limiter. Automatic follows the selected amp. A safety
      limiter just below full scale always stays on
    $options:
    - auto: Automatic
    - on: "On"
    - off: "Off"
  $name: AudiophileX
- output:
  - masterVolume: 100
    $name: Master volume
    $description: 0 to 100
  - volumeDb: 0
    $name: Volume (dB)
    $description: -96 to 0
  - pan: 0
    $name: Pan (%)
    $description: -100 (left) to 100 (right)
  - bitDepth: source
    $name: Bit depth
    $description: >-
      Reduces the sound handed to Windows to this word length, with dither. It
      can't go above the stream's own format: the new Media Player opens most
      files as 32-bit float (every depth applies) but a 16-bit WAV as 16-bit
    $options:
    - source: (Source bits)
    - pcm8: 8-bit PCM
    - pcm16: 16-bit PCM, CD audio
    - pcm20: 20-bit PCM
    - pcm24: 24-bit PCM, DVD audio
    - pcm32: 32-bit PCM
    - float32: 32-bit float
  - dither: true
    $name: TPDF dither
    $description: Dither every reduction to integer samples
  - noiseShaping: false
    $name: Noise shaping
    $description: Moves the dither noise up in frequency, where it is less audible
  - limiter: false
    $name: Output limiter
    $description: >-
      Soft clipping just below full scale, after the volume. The power
      button's menu in Media Player sets this too; its choice wins until this
      is changed here
  - convert8to16: true
    $name: Convert 8-bit to 16-bit
    $description: With Bit depth set to 8-bit, keep 16-bit instead
  - channels: source
    $name: Channels
    $description: >-
      Convert to mono plays both sides from one mix. Convert to stereo folds
      surround sound down to the front left and right speakers
    $options:
    - source: (Source)
    - mono: Convert to mono
    - stereo: Convert to stereo
  $name: Output
- crossfader:
  - enable: true
    $name: Enable fading
    $description: >-
      Fades the sound in where it starts fresh, so it never starts with a
      click. Pause, unpause and stop can't fade: by then Windows already holds
      the sound around them in its buffer. The power button's menu in Media
      Player sets this too; its choice wins until this is changed here
  - openFade: false
    $name: On player open
    $description: The first sound after the player opens
  - openMs: 0
    $name: Player open fade (ms)
  - playFade: false
    $name: On track play
    $description: Playback starting from stopped, for example a track picked while paused
  - playMs: 0
    $name: Track play fade (ms)
  - seekFade: true
    $name: On track seek or skip
  - seekMs: 240
    $name: Track seek or skip fade (ms)
  $name: Crossfader
- beep:
  - enable: false
    $name: Enable beep sound
    $description: >-
      The power button's menu in Media Player sets this too; its choice wins
      until this is changed here
  - volumeDb: -8
    $name: Volume (dB)
  - lengthMs: 50
    $name: Length (ms)
  - note: 22
    $name: Note
    $description: Semitones above A4 (440 Hz); 22 is G6
  - endGap: 2
    $name: End gap (ms)
    $description: Silence held after the beep, before the next one
  - onOpen: false
    $name: On player open
  - onPlay: false
    $name: On track play
  - onStop: false
    $name: On track stop
  - onPause: true
    $name: On track pause
  - onUnpause: true
    $name: On track unpause
  - onSeek: false
    $name: On track seek or skip
  $name: Beep sound
- spectrum:
  - show: false
    $name: Show the frequency curve
    $description: >-
      How loud each frequency of the sound the DSP plays is, as a curve: in the
      new Media Player (only), a strip above the playback controls, in the
      player's own colours. The power button's menu in Media Player sets this
      too; its choice wins until this is changed here
  - averagingFft: true
    $name: Averaging FFT
  - freqStartHz: 10
    $name: Frequency start (Hz)
  - freqEndHz: 24000
    $name: Frequency end (Hz)
  - rangeMaxDb: 0
    $name: Range maximum (dBFS)
  - rangeMinDb: -120
    $name: Range minimum (dBFS)
    $description: The curve is always worked out in 64-bit float
  - resolutionMs: 125
    $name: Time / frequency resolution (ms)
  - response: 20
    $name: Response (%)
  - logScale: true
    $name: Logarithmic frequency scale
  - logAmount: 85
    $name: Logarithmic scale amount (%)
  $name: Frequency curve
- powerFx:
  - enable: true
    $name: Enable PowerFX
    $description: Works when PowerFX is the active FX component
  - preset: default
    $name: Preset
    $options:
    - default: Default
    - acoustic: Acoustic
    - classical: Classical
    - electronic: Electronic
    - jazz: Jazz
    - newAge: New Age
    - pop: Pop
    - reggae: Reggae
    - rock: Rock
  - style: modern
    $name: Style
    $description: Vintage adds tube warmth and a softer top end
    $options:
    - modern: Modern
    - vintage: Vintage
  - drive: 100
    $name: Drive
    $description: 0 to 200. How strongly the preset works the dynamics (100 is the preset as made)
  - fidelity: 50
    $name: Fidelity
    $description: 0 to 100. Attack detail (transient shaping)
  - ambience: 50
    $name: Ambience
    $description: 0 to 100. Room size of the ambience
  - bassType: 50
    $name: Bass type
    $description: 0 (deep) to 100 (punch)
  - trebleType: 50
    $name: Treble type
    $description: 0 (sharp) to 100 (smooth)
  - bassLevel: 0
    $name: Bass level (dB)
    $description: -12 to 12
  - midrangeLevel: 0
    $name: Midrange level (dB)
    $description: -12 to 12
  - trebleLevel: 0
    $name: Treble level (dB)
    $description: -12 to 12
  - balance: 50
    $name: Balance
    $description: 0 (bass) to 100 (treble), 50 is neutral
  - vocalLift: 0
    $name: Vocal lift
    $description: 0 to 100
  - ambienceLevel: 0
    $name: Ambience amount
    $description: 0 to 100
  $name: PowerFX
- studioSoundFx:
  - power: true
    $name: Main power
    $description: Works when Studio Sound FX is the active FX component
  - speakerMode: speakers
    $name: Speaker mode
    $description: Headphones adds a gentle crossfeed between the ears
    $options:
    - speakers: Speakers
    - headphones: Headphones
  - clarity: true
    $name: Acuity clarity
    $description: The upper bands' detail processing
  - bass: true
    $name: Acuity bass
    $description: The lower bands' processing
  - bassIntensifier: true
    $name: Bass intensifier
  - bassIntensifierLevel: 0
    $name: Bass intensifier level
    $description: 0 to 10
  - spectralBalance: true
    $name: Spectral balancer
  - analogMode: true
    $name: Spectral balancer analog mode
    $description: Adds tube warmth
  - eq1: 0
    $name: Spectral balance band 1 (sub bass, dB)
    $description: -12 to 12
  - eq2: 0
    $name: Spectral balance band 2 (low bass, dB)
    $description: -12 to 12
  - eq3: 0
    $name: Spectral balance band 3 (high bass, dB)
    $description: -12 to 12
  - eq4: 0
    $name: Spectral balance band 4 (midrange, dB)
    $description: -12 to 12
  - eq5: 0
    $name: Spectral balance band 5 (low treble, dB)
    $description: -12 to 12
  - eq6: 0
    $name: Spectral balance band 6 (high treble, dB)
    $description: -12 to 12
  - eq7: 0
    $name: Spectral balance band 7 (ultra treble, dB)
    $description: -12 to 12
  - tweeterTuner: true
    $name: Tweeter tuner
  - tweeterType: type3
    $name: Tweeter type
    $description: "Type 1: bright metal dome. Type 2: soft silk dome. Type 3: airy ribbon"
    $options:
    - type1: Type 1
    - type2: Type 2
    - type3: Type 3
  $name: Studio Sound FX
*/
// ==/WindhawkModSettings==

#ifndef MPDSP_OFFLINE
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <windhawk_utils.h>
#include <commctrl.h>
#endif
#include <mmreg.h>
#if defined(__x86_64__) || defined(__i386__)
#include <xmmintrin.h>  // DenormalsOff
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <initializer_list>
#include <new>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// ---------------------------------------------------------------------------
// The original's presets. "Adaps" is the original's name for this engine.
// ---------------------------------------------------------------------------

struct AdapsPreset {
    float headroom;          // dB taken off at the input
    float eq[23];            // linear gains: eq0..eq20 at 20 Hz..20 kHz in half
                             // octaves, eq21 at 14 Hz, eq22 at 10 Hz
    float eqall;             // linear output gain
    float magnitude;         // how strongly the dynamics stages work
    float bandLo[7];         // the 7 bands' edges (Hz); the crossovers sit
    float bandHi[7];         // between one band's hi and the next one's lo
    float atten[8];          // band gain (dB); [7] is the whole-signal stage
    float compr[8];          // compression (+) or expansion (-) amount
    float comprlim[8];       // compressor threshold (dBFS)
    float lim[8];            // limiter ceiling (dBFS); 3 is off
    float trans[7][3];       // transient shaping: amount, sustain, attack
    float del[12];           // (unused: small delays whose role is unknown)
    float tone3[3];          // 3-band tone: bass, mid, treble (dB)
    int enableTrans, enable3band, dcfilter, dynclip, softclip;
    float stereoMag;         // stereo widening
    int reverb, revMode;
    float revRoom, revDamp, revWet, revDry, revWidth;  // Freeverb-style
};

// BEGIN GENERATED PRESETS
// Generated by measure/gen_presets.py from the original's preset files.
constexpr AdapsPreset kApxPresets[4] = {
    {  // AudiophileX Natural
        4.6f,  // headroom (dB)
        {1.0f, 1.0f, 1.0f, 1.180321f, 1.0f, 0.8953648f, 1.0f, 0.8709636f, 1.0f, 1.0f, 1.148154f, 1.0f, 1.0f, 1.0f, 1.0f, 1.056818f, 1.056818f, 0.8472274f, 0.8953648f, 1.0f, 1.0f, 0.7798301f, 1.0f},  // eq0..eq22 (gain)
        0.9727472f, 0.9f,  // eqall, magnitude
        {0.0f, 40.0f, 200.0f, 800.0f, 2000.0f, 5000.0f, 9500.0f},  // band lo (Hz)
        {35.0f, 130.0f, 500.0f, 1400.0f, 3000.0f, 7500.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, -0.8f, 1.6f, 1.8f, 1.2f, 1.2f, 4.2f},  // atten (dB)
        {0.86f, -0.06f, -0.02f, -0.04f, -0.02f, -0.04f, -0.04f, -0.04f},  // compr
        {-22.5f, -1.5f, -12.0f, -7.0f, -6.0f, 2.5f, -2.0f, -5.5f},  // comprlim (dB)
        {-1.4f, 3.0f, 3.0f, 3.0f, -4.8f, -1.6f, -0.8f, -7.8f},  // lim (dB)
        {{0.06f, 0.78f, 0.34f}, {0.06f, 0.78f, 0.16f}, {0.06f, 0.78f, 0.06f}, {0.1f, 0.32f, 0.16f}, {0.02f, 0.06f, 0.12f}, {0.0f, 0.18f, 0.04f}, {0.0f, 0.48f, 0.04f}},  // trans
        {-0.0f, -0.0f, 0.0006f, -0.0002f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, 0.0f, 0.0f},  // 3band (dB)
        1, 1, 1, 1, 0,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 1, 0.24f, 1.84f, 0.26f, 0.58f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // AudiophileX Reference
        3.8f,  // headroom (dB)
        {0.9462371f, 1.0f, 1.0f, 1.213389f, 1.0f, 1.355189f, 0.6251727f, 0.6982324f, 1.148154f, 1.180321f, 0.9462371f, 1.056818f, 0.9462371f, 1.148154f, 1.056818f, 1.148154f, 0.9462371f, 1.056818f, 1.116863f, 1.0f, 1.0f, 1.247383f, 0.7379043f},  // eq0..eq22 (gain)
        0.7798301f, 0.96f,  // eqall, magnitude
        {0.0f, 75.0f, 200.0f, 800.0f, 3500.0f, 5000.0f, 9500.0f},  // band lo (Hz)
        {55.0f, 130.0f, 500.0f, 3000.0f, 4000.0f, 7500.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 1.4f, 2.6f, 1.8f, 1.2f, 0.4f, 5.2f},  // atten (dB)
        {0.36f, -0.04f, 0.08f, -0.08f, -0.04f, -0.06f, -0.02f, -0.14f},  // compr
        {-22.5f, -7.0f, -26.5f, -8.0f, -6.0f, 2.5f, -2.0f, 3.0f},  // comprlim (dB)
        {-1.4f, 3.0f, 3.0f, 3.0f, -4.8f, -1.6f, -0.8f, -7.8f},  // lim (dB)
        {{0.08f, 0.78f, 0.34f}, {0.06f, 0.78f, 0.16f}, {0.04f, 0.78f, 0.06f}, {0.1f, 0.32f, 0.16f}, {0.02f, 0.06f, 0.12f}, {0.02f, 0.18f, 0.04f}, {0.0f, 0.48f, 0.04f}},  // trans
        {-0.0f, -0.0f, 0.0002f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, 0.0f, 0.0f},  // 3band (dB)
        1, 1, 1, 1, 0,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 1, 0.24f, 1.84f, 0.26f, 0.72f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // AudiophileX Euphonic
        3.8f,  // headroom (dB)
        {0.9462371f, 1.0f, 1.0f, 1.213389f, 1.0f, 1.355189f, 0.6251727f, 1.028016f, 1.028016f, 1.180321f, 1.0f, 1.056818f, 0.9462371f, 1.148154f, 1.056818f, 1.056818f, 1.056818f, 1.056818f, 1.116863f, 1.0f, 1.0f, 1.213389f, 1.690441f},  // eq0..eq22 (gain)
        0.8709636f, 1.52f,  // eqall, magnitude
        {0.0f, 75.0f, 200.0f, 800.0f, 3500.0f, 5000.0f, 9500.0f},  // band lo (Hz)
        {55.0f, 130.0f, 500.0f, 3000.0f, 4000.0f, 7500.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 1.0f, 1.6f, 0.8f, 0.6f, 1.6f, 2.8f},  // atten (dB)
        {0.36f, -0.06f, 0.04f, -0.04f, 0.04f, -0.08f, -0.04f, -0.08f},  // compr
        {-22.5f, 3.0f, -12.0f, -5.5f, -1.0f, 9.0f, -1.5f, -6.5f},  // comprlim (dB)
        {-1.4f, 3.0f, 3.0f, -1.0f, -4.8f, -1.6f, 0.2f, -4.6f},  // lim (dB)
        {{0.1f, 0.62f, 0.34f}, {0.08f, 0.62f, 0.16f}, {0.04f, 0.78f, 0.06f}, {0.26f, 0.32f, 0.12f}, {0.06f, 0.06f, 0.12f}, {0.08f, 0.18f, 0.04f}, {0.14f, 0.08f, 0.04f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0002f, -0.0f, -0.0002f, -0.0002f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, 0.0f, 0.0f},  // 3band (dB)
        1, 1, 1, 1, 0,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.08f,  // stereo_mag
        1, 2, 0.24f, 1.84f, 0.24f, 0.72f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // AudiophileX Dynamic-XSPL
        3.8f,  // headroom (dB)
        {0.9727472f, 1.0f, 1.086426f, 1.0f, 0.9204496f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.028016f, 1.0f, 1.0f, 0.9727472f, 1.0f, 1.0f, 1.0f, 1.0f, 0.7177943f},  // eq0..eq22 (gain)
        1.116863f, 0.72f,  // eqall, magnitude
        {0.0f, 80.0f, 200.0f, 800.0f, 2000.0f, 5000.0f, 9500.0f},  // band lo (Hz)
        {45.0f, 130.0f, 500.0f, 1400.0f, 3000.0f, 7500.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.2f, 0.2f, 0.4f, 0.8f, 4.2f},  // atten (dB)
        {0.78f, -0.12f, 0.02f, -0.06f, -0.04f, -0.04f, -0.04f, -0.24f},  // compr
        {-32.5f, -10.0f, -12.0f, -11.0f, -10.0f, 6.0f, -2.0f, 2.0f},  // comprlim (dB)
        {-1.4f, 3.0f, 3.0f, 3.0f, -4.8f, -1.6f, -0.8f, -12.2f},  // lim (dB)
        {{0.08f, 0.78f, 0.34f}, {0.08f, 0.78f, 0.16f}, {0.1f, 0.78f, 0.06f}, {0.1f, 0.32f, 0.16f}, {0.02f, 0.06f, 0.12f}, {0.06f, 0.18f, 0.04f}, {0.12f, 0.48f, 0.04f}},  // trans
        {0.0006f, 0.0004f, -0.0002f, -0.0006f, -0.0002f, -0.0f, -0.0f, 0.0002f, 0.0002f, 0.0002f, 0.0002f, 0.0002f},  // del
        {0.0f, 0.0f, 0.0f},  // 3band (dB)
        1, 1, 0, 1, 0,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.24f,  // stereo_mag
        0, 1, 0.24f, 1.84f, 0.26f, 0.58f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
};
constexpr AdapsPreset kPowerFxPresets[9] = {
    {  // PowerFX Default
        3.8f,  // headroom (dB)
        {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8953648f, 0.6426877f, 0.5754399f, 0.5754399f, 0.5754399f, 0.5754399f, 1.0f, 1.0f},  // eq0..eq22 (gain)
        1.0f, 0.4642857f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -3.0f},  // atten (dB)
        {0.04f, 0.04f, 0.04f, -0.08f, -0.1f, 0.04f, 0.04f, 0.8f},  // compr
        {-18.0f, -18.0f, -12.0f, 0.0f, -12.0f, -6.0f, -6.0f, -8.5f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.14f, 0.04f}, {0.5f, 0.08f, 0.04f}, {0.38f, 0.08f, 0.06f}, {0.48f, 0.24f, 0.04f}, {0.48f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Acoustic
        3.8f,  // headroom (dB)
        {1.0f, 1.148154f, 1.318257f, 1.318257f, 1.148154f, 1.148154f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8709636f, 0.6606935f, 0.5011872f, 0.5011872f, 0.5011872f, 0.5011872f, 0.5011872f, 0.5011872f, 1.0f, 1.0f},  // eq0..eq22 (gain)
        1.0f, 0.0f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},  // atten (dB)
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},  // compr
        {-24.0f, -24.0f, -24.0f, -24.0f, -24.0f, -24.0f, -24.0f, 0.0f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        0, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Classical
        3.8f,  // headroom (dB)
        {0.6606935f, 0.6606935f, 0.6606935f, 0.6606935f, 0.6606935f, 0.6606935f, 0.6606935f, 0.9727472f, 0.9727472f, 0.9727472f, 1.0f, 1.0f, 1.0f, 1.0f, 1.116863f, 1.247383f, 1.247383f, 1.737801f, 1.737801f, 1.737801f, 1.737801f, 0.6606935f, 0.7585776f},  // eq0..eq22 (gain)
        1.0f, 0.0f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},  // atten (dB)
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},  // compr
        {-24.0f, -24.0f, -24.0f, -24.0f, -24.0f, -24.0f, -24.0f, 0.0f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}, {0.12f, 0.5f, 0.5f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        0, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Electronic
        3.2f,  // headroom (dB)
        {1.995262f, 1.028016f, 1.786488f, 0.7177943f, 0.8953648f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8953648f, 0.6426877f, 0.5754399f, 0.5754399f, 0.5754399f, 0.5754399f, 1.836538f, 1.318257f},  // eq0..eq22 (gain)
        1.0f, 0.8f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -3.0f},  // atten (dB)
        {0.86f, 0.36f, 0.02f, -0.08f, -0.1f, 0.04f, 0.04f, 0.8f},  // compr
        {-36.5f, -45.0f, -12.0f, 0.0f, -12.0f, -6.0f, -6.0f, -8.5f},  // comprlim (dB)
        {-3.8f, -3.8f, 0.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.44f, 0.12f}, {0.1f, 0.4f, 0.06f}, {0.0f, 0.08f, 0.06f}, {0.38f, 0.24f, 0.04f}, {0.48f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Jazz
        3.2f,  // headroom (dB)
        {0.7798301f, 1.318257f, 1.318257f, 1.599558f, 1.644372f, 1.0f, 0.8953648f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.213389f, 0.8953648f, 0.6426877f, 0.5754399f, 0.5754399f, 0.5754399f, 0.5754399f, 0.5296634f, 0.5296634f},  // eq0..eq22 (gain)
        1.0f, 0.0f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {3.4f, 3.8f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, -3.0f},  // atten (dB)
        {-0.1f, -0.1f, -0.06f, -0.08f, -0.1f, 0.04f, 0.04f, 0.8f},  // compr
        {-23.0f, -12.5f, -9.0f, -12.5f, -12.0f, -6.0f, -6.0f, -8.5f},  // comprlim (dB)
        {3.0f, -3.6f, -1.2f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.46f, 0.36f, 0.12f}, {0.58f, 0.28f, 0.06f}, {0.7f, 0.28f, 0.04f}, {0.48f, 0.02f, 0.04f}, {0.48f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}, {0.26f, 0.18f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX New Age
        3.2f,  // headroom (dB)
        {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8241381f, 1.0f, 1.0f, 0.8241381f, 0.8953648f, 1.0f, 0.7798301f, 1.0f, 1.0f, 0.8241381f, 0.5754399f, 0.5754399f, 0.5754399f, 0.5754399f, 1.0f, 1.0f},  // eq0..eq22 (gain)
        1.0f, 0.35f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.0f, -4.0f, 2.0f, -1.6f, -3.0f},  // atten (dB)
        {0.04f, 0.04f, 0.04f, -0.08f, -0.04f, 0.06f, 0.04f, 0.8f},  // compr
        {-18.0f, -18.0f, -12.0f, 0.0f, -12.0f, -19.5f, -6.0f, -8.5f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.14f, 0.04f}, {0.5f, 0.08f, 0.04f}, {0.42f, 0.08f, 0.06f}, {0.42f, 0.08f, 0.08f}, {0.36f, 0.82f, 0.06f}, {0.22f, 0.82f, 0.06f}, {0.26f, 0.06f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Pop
        3.2f,  // headroom (dB)
        {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8472274f, 0.7798301f, 0.8472274f, 1.0f, 1.0f, 1.318257f, 1.318257f, 1.513561f, 1.737801f, 1.318257f, 1.318257f, 1.0f, 1.0f},  // eq0..eq22 (gain)
        1.0f, 0.0f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, -3.0f, -2.0f, -1.6f, -3.6f, -3.0f},  // atten (dB)
        {0.04f, 0.04f, 0.04f, -0.14f, 0.04f, 0.16f, 0.08f, 0.8f},  // compr
        {-18.0f, -18.0f, -12.0f, 0.0f, -17.5f, -17.5f, -17.5f, -8.5f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, -1.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.14f, 0.04f}, {0.5f, 0.08f, 0.04f}, {0.38f, 0.08f, 0.06f}, {0.48f, 0.24f, 0.04f}, {-0.04f, 0.18f, 0.02f}, {-0.24f, 0.18f, 0.02f}, {0.82f, 0.18f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Reggae
        3.2f,  // headroom (dB)
        {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.6982324f, 1.282331f, 0.5011872f, 1.355189f, 0.6982324f, 1.282331f, 0.5011872f, 1.355189f, 0.6982324f, 0.5011872f, 1.0f, 0.5011872f, 0.5011872f, 1.282331f, 1.282331f, 1.0f, 1.0f},  // eq0..eq22 (gain)
        0.8016781f, 0.15f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 5.0f, 0.0f, -1.8f, -5.0f, -5.4f, -2.0f, -3.0f},  // atten (dB)
        {0.04f, 0.04f, 0.44f, 0.44f, 0.44f, 0.18f, 0.12f, 0.8f},  // compr
        {-18.0f, -18.0f, -47.0f, -47.0f, -37.0f, -47.5f, -6.0f, -8.5f},  // comprlim (dB)
        {3.0f, 3.0f, -2.8f, -2.8f, -2.8f, -2.8f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.14f, 0.04f}, {0.5f, 0.08f, 0.04f}, {0.36f, 0.08f, 0.06f}, {0.36f, 0.84f, 0.24f}, {0.36f, 0.84f, 0.24f}, {0.76f, 0.18f, 0.02f}, {0.76f, 0.18f, 0.02f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
    {  // PowerFX Rock
        3.8f,  // headroom (dB)
        {0.7585776f, 0.7585776f, 0.7585776f, 1.116863f, 0.7585776f, 0.9727472f, 1.472312f, 1.318257f, 0.8709636f, 1.318257f, 1.644372f, 1.318257f, 1.0f, 1.318257f, 1.318257f, 1.318257f, 1.0f, 1.472312f, 0.7585776f, 0.7585776f, 0.7585776f, 0.7585776f, 0.7585776f},  // eq0..eq22 (gain)
        1.0f, 0.45f,  // eqall, magnitude
        {0.0f, 75.0f, 180.0f, 250.0f, 1500.0f, 12000.0f, 16000.0f},  // band lo (Hz)
        {50.0f, 130.0f, 220.0f, 900.0f, 4500.0f, 14000.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 0.0f, -7.0f, -8.4f, -4.2f, -3.0f},  // atten (dB)
        {0.04f, 0.04f, 0.04f, 0.04f, 0.16f, 0.16f, 0.04f, 0.8f},  // compr
        {-18.0f, -18.0f, -12.0f, -17.0f, -39.0f, -16.0f, -48.0f, -36.5f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f, 0.0f},  // lim (dB)
        {{0.36f, 0.14f, 0.04f}, {0.5f, 0.08f, 0.04f}, {0.38f, 0.08f, 0.06f}, {-0.3f, 0.94f, 0.28f}, {0.26f, 0.94f, 0.28f}, {0.1f, 0.96f, 0.14f}, {0.1f, 0.96f, 0.14f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f},  // del
        {0.0f, -0.6f, 0.6f},  // 3band (dB)
        1, 1, 0, 0, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 0, 0.24f, 2.0f, 0.16f, 0.56f, 0.28f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    },
};
constexpr AdapsPreset kAcuityPreset = 
    {  // Studio Sound FX (Acuity)
        3.2f,  // headroom (dB)
        {0.5011872f, 0.5011872f, 0.6606935f, 0.7379043f, 0.6606935f, 0.9727472f, 0.8709636f, 0.8472274f, 0.8472274f, 0.8472274f, 0.8472274f, 0.8472274f, 0.8472274f, 0.9204496f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.7379043f, 0.8241381f},  // eq0..eq22 (gain)
        1.0f, 1.44f,  // eqall, magnitude
        {0.0f, 75.0f, 200.0f, 800.0f, 2000.0f, 5000.0f, 9500.0f},  // band lo (Hz)
        {60.0f, 130.0f, 500.0f, 1400.0f, 3000.0f, 7500.0f, 24000.0f},  // band hi (Hz)
        {0.0f, 0.0f, 0.0f, 1.6f, 0.0f, 1.6f, -0.8f, 2.8f},  // atten (dB)
        {-0.52f, 0.28f, -0.2f, -0.06f, -0.18f, -0.06f, -0.04f, 0.26f},  // compr
        {4.5f, -7.5f, -14.0f, -35.0f, -48.0f, -48.0f, -48.0f, 3.0f},  // comprlim (dB)
        {3.0f, 3.0f, 3.0f, 3.0f, -4.8f, -1.6f, 1.6f, -4.0f},  // lim (dB)
        {{0.22f, 0.78f, 0.16f}, {0.12f, 0.78f, 0.16f}, {0.12f, 0.78f, 0.24f}, {0.12f, 0.74f, 0.16f}, {0.1f, 0.88f, 0.08f}, {0.12f, 0.32f, 0.08f}, {0.12f, 0.32f, 0.08f}},  // trans
        {-0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.0f, -0.001f},  // del
        {0.0f, 0.0f, 0.0f},  // 3band (dB)
        1, 1, 1, 1, 1,  // enabletrans, enable3band, dcfilter, dynclip, softclip
        0.0f,  // stereo_mag
        0, 1, 0.24f, 1.7f, 0.18f, 0.58f, 1.54f,  // reverb: enable, mode, roomsize, damp, wet, dry, width
    };
// END GENERATED PRESETS

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class Fx { None, Apx, PowerFx, StudioSound };

struct Config {
    bool power = true;
    bool hq = false;
    Fx fx = Fx::Apx;
    double loudnessBias = 1.0;  // dB above normal playback
    int loudnessIndex = 0;      // plus1, plus2, plus3, match
    bool showButton = true;
    // AudiophileX
    int apxAmp = 0;          // natural, reference, euphonic, dynamicXspl
    int apxSwitching = 0;    // auto, tube, solid state
    int apxMagnitude = 0;    // -23..23
    int apxSpeakerPos = 0;   // -23..23
    bool apxHeadphones = false;
    int apxLimiter = 0;      // auto, on, off
    // Output
    double gainL = 1, gainR = 1, gainC = 1;
    bool dither = true, noiseShaping = false, outLimiter = false;
    // PowerFX
    bool pfxEnable = true;
    int pfxPreset = 0;
    bool pfxVintage = false;
    int pfxDrive = 100, pfxFidelity = 50, pfxAmbience = 50, pfxBassType = 50, pfxTrebleType = 50;
    int pfxBass = 0, pfxMid = 0, pfxTreble = 0, pfxBalance = 50, pfxVocal = 0, pfxAmbLevel = 0;
    // Studio Sound FX
    bool ssPower = true, ssHeadphones = false, ssClarity = true, ssBass = true;
    bool ssIntensifier = true, ssSpectral = true, ssAnalog = true, ssTweeter = true;
    int ssIntensifierLevel = 0, ssTweeterType = 2;
    int ssEq[7] = {};
    // Output format
    int bitDepth = 0;       // 0 = the stream's own; 8, 16, 20, 24, 32; 33 = 32-bit float
    int channelMode = 0;    // source, mono, stereo
    // Crossfader (fade-in lengths, 0 = no fade)
    bool fades = true;
    int fadeOpenMs = 0, fadePlayMs = 0, fadeSeekMs = 240;
    // Beep sound
    bool beep = false;
    double beepDb = -8;
    int beepLengthMs = 50, beepNote = 22, beepEndGap = 2;
    bool beepOn[6] = {};    // BeepEvent order
};

// Playback events, for fades and beeps.
enum BeepEvent { kEvOpen, kEvPlay, kEvStop, kEvPause, kEvUnpause, kEvSeek };

SRWLOCK g_cfgLock = SRWLOCK_INIT;
Config g_cfg;
std::atomic<uint32_t> g_cfgVersion{1};

int StringSettingIndex(PCWSTR name, std::initializer_list<PCWSTR> values, int fallback) {
    PCWSTR s = Wh_GetStringSetting(name);
    int found = fallback, i = 0;
    for (PCWSTR v : values) {
        if (s && wcscmp(s, v) == 0) {
            found = i;
            break;
        }
        i++;
    }
    Wh_FreeStringSetting(s);
    return found;
}

int IntSetting(PCWSTR name, int lo, int hi) {
    return std::clamp(Wh_GetIntSetting(name), lo, hi);
}

// Quick settings: the player button (Main power) and its right-click menu
// change a few settings without Windhawk. Each saves its choice in the mod's
// storage as <name>State, next to <name>Setting, the Windhawk setting's value
// at the time. Changing that setting in Windhawk replaces the saved choice.
enum class Quick { Power, Fx, Amp, Loudness, Hq, Spectrum, Fades, Beep, Limiter, Count };
constexpr PCWSTR kQuickNames[] = {L"power",       L"activeFx",          L"audiophileX.ampType",
                                  L"loudness",    L"mode",              L"spectrum.show",
                                  L"crossfader.enable", L"beep.enable", L"output.limiter"};
static_assert(std::size(kQuickNames) == (size_t)Quick::Count);

int QuickValue(Quick q, int setting) {
    std::wstring name = kQuickNames[(int)q];
    std::wstring saved = name + L"Setting", state = name + L"State";
    constexpr int kNone = -0x7FFF0000;
    if (Wh_GetIntValue(saved.c_str(), kNone) != setting) {
        Wh_SetIntValue(saved.c_str(), setting);
        Wh_SetIntValue(state.c_str(), setting);
        return setting;
    }
    return Wh_GetIntValue(state.c_str(), setting);
}

void SaveQuick(Quick q, int value) {
    Wh_SetIntValue((std::wstring(kQuickNames[(int)q]) + L"State").c_str(), value);
}

bool QuickBool(Quick q) {
    return QuickValue(q, Wh_GetIntSetting(kQuickNames[(int)q]) != 0) != 0;
}

void LoadSettings() {
    Config c;
    // The quick settings (Main power and the button's menu) can differ from
    // Windhawk's settings: see QuickValue.
    c.power = QuickBool(Quick::Power);
    static const double bias[4] = {1.0, 2.0, 3.0, 0.0};
    c.loudnessIndex = std::clamp(
        QuickValue(Quick::Loudness, StringSettingIndex(L"loudness", {L"plus1", L"plus2", L"plus3", L"match"}, 0)),
        0, 3);
    c.loudnessBias = bias[c.loudnessIndex];
    c.showButton = Wh_GetIntSetting(L"showButton") != 0;
    c.hq = QuickValue(Quick::Hq, StringSettingIndex(L"mode", {L"exact", L"hq"}, 0)) == 1;
    c.fx = (Fx)std::clamp(
        QuickValue(Quick::Fx,
                   StringSettingIndex(L"activeFx", {L"none", L"audiophileX", L"powerFx", L"studioSoundFx"}, 1)),
        0, 3);

    c.apxAmp = std::clamp(QuickValue(Quick::Amp, StringSettingIndex(L"audiophileX.ampType",
                                                                    {L"natural", L"reference", L"euphonic",
                                                                     L"dynamicXspl"},
                                                                    0)),
                          0, 3);
    c.apxSwitching = StringSettingIndex(L"audiophileX.ampSwitching", {L"auto", L"tube", L"solidState"}, 0);
    c.apxMagnitude = IntSetting(L"audiophileX.magnitude", -23, 23);
    c.apxSpeakerPos = IntSetting(L"audiophileX.speakerPosition", -23, 23);
    c.apxHeadphones = StringSettingIndex(L"audiophileX.speakerMode", {L"speakers", L"headphones"}, 0) == 1;
    c.apxLimiter = StringSettingIndex(L"audiophileX.limiter", {L"auto", L"on", L"off"}, 0);

    int master = IntSetting(L"output.masterVolume", 0, 100);
    int db = IntSetting(L"output.volumeDb", -96, 0);
    int pan = IntSetting(L"output.pan", -100, 100);
    double g = master / 100.0 * std::pow(10.0, db / 20.0);
    // Balance-style pan: the far side is turned down, the near side stays.
    c.gainC = g;
    c.gainL = g * (pan > 0 ? 1.0 - pan / 100.0 : 1.0);
    c.gainR = g * (pan < 0 ? 1.0 + pan / 100.0 : 1.0);
    c.dither = Wh_GetIntSetting(L"output.dither") != 0;
    static const int depths[7] = {0, 8, 16, 20, 24, 32, 33};
    c.bitDepth = depths[StringSettingIndex(L"output.bitDepth",
                                           {L"source", L"pcm8", L"pcm16", L"pcm20", L"pcm24", L"pcm32", L"float32"}, 0)];
    if (c.bitDepth == 8 && Wh_GetIntSetting(L"output.convert8to16")) {
        c.bitDepth = 16;
    }
    c.channelMode = StringSettingIndex(L"output.channels", {L"source", L"mono", L"stereo"}, 0);

    bool fades = QuickBool(Quick::Fades);
    c.fades = fades;
    auto fade = [fades](PCWSTR on, PCWSTR ms) {
        return fades && Wh_GetIntSetting(on) ? IntSetting(ms, 0, 10000) : 0;
    };
    c.fadeOpenMs = fade(L"crossfader.openFade", L"crossfader.openMs");
    c.fadePlayMs = fade(L"crossfader.playFade", L"crossfader.playMs");
    c.fadeSeekMs = fade(L"crossfader.seekFade", L"crossfader.seekMs");

    c.beep = QuickBool(Quick::Beep);
    c.beepDb = IntSetting(L"beep.volumeDb", -96, 0);
    c.beepLengthMs = IntSetting(L"beep.lengthMs", 1, 2000);
    c.beepNote = IntSetting(L"beep.note", 0, 127);
    c.beepEndGap = IntSetting(L"beep.endGap", 0, 100);
    static const PCWSTR beepNames[6] = {L"beep.onOpen", L"beep.onPlay", L"beep.onStop",
                                        L"beep.onPause", L"beep.onUnpause", L"beep.onSeek"};
    for (int i = 0; i < 6; i++) {
        c.beepOn[i] = Wh_GetIntSetting(beepNames[i]) != 0;
    }
    c.noiseShaping = Wh_GetIntSetting(L"output.noiseShaping") != 0;
    c.outLimiter = QuickBool(Quick::Limiter);

    c.pfxEnable = Wh_GetIntSetting(L"powerFx.enable") != 0;
    c.pfxPreset = StringSettingIndex(L"powerFx.preset",
                                     {L"default", L"acoustic", L"classical", L"electronic", L"jazz",
                                      L"newAge", L"pop", L"reggae", L"rock"},
                                     0);
    c.pfxVintage = StringSettingIndex(L"powerFx.style", {L"modern", L"vintage"}, 0) == 1;
    c.pfxDrive = IntSetting(L"powerFx.drive", 0, 200);
    c.pfxFidelity = IntSetting(L"powerFx.fidelity", 0, 100);
    c.pfxAmbience = IntSetting(L"powerFx.ambience", 0, 100);
    c.pfxBassType = IntSetting(L"powerFx.bassType", 0, 100);
    c.pfxTrebleType = IntSetting(L"powerFx.trebleType", 0, 100);
    c.pfxBass = IntSetting(L"powerFx.bassLevel", -12, 12);
    c.pfxMid = IntSetting(L"powerFx.midrangeLevel", -12, 12);
    c.pfxTreble = IntSetting(L"powerFx.trebleLevel", -12, 12);
    c.pfxBalance = IntSetting(L"powerFx.balance", 0, 100);
    c.pfxVocal = IntSetting(L"powerFx.vocalLift", 0, 100);
    c.pfxAmbLevel = IntSetting(L"powerFx.ambienceLevel", 0, 100);

    c.ssPower = Wh_GetIntSetting(L"studioSoundFx.power") != 0;
    c.ssHeadphones = StringSettingIndex(L"studioSoundFx.speakerMode", {L"speakers", L"headphones"}, 0) == 1;
    c.ssClarity = Wh_GetIntSetting(L"studioSoundFx.clarity") != 0;
    c.ssBass = Wh_GetIntSetting(L"studioSoundFx.bass") != 0;
    c.ssIntensifier = Wh_GetIntSetting(L"studioSoundFx.bassIntensifier") != 0;
    c.ssIntensifierLevel = IntSetting(L"studioSoundFx.bassIntensifierLevel", 0, 10);
    c.ssSpectral = Wh_GetIntSetting(L"studioSoundFx.spectralBalance") != 0;
    c.ssAnalog = Wh_GetIntSetting(L"studioSoundFx.analogMode") != 0;
    static const PCWSTR eqNames[7] = {L"studioSoundFx.eq1", L"studioSoundFx.eq2", L"studioSoundFx.eq3",
                                      L"studioSoundFx.eq4", L"studioSoundFx.eq5", L"studioSoundFx.eq6",
                                      L"studioSoundFx.eq7"};
    for (int i = 0; i < 7; i++) {
        c.ssEq[i] = IntSetting(eqNames[i], -12, 12);
    }
    c.ssTweeter = Wh_GetIntSetting(L"studioSoundFx.tweeterTuner") != 0;
    c.ssTweeterType = StringSettingIndex(L"studioSoundFx.tweeterType", {L"type1", L"type2", L"type3"}, 2);

    AcquireSRWLockExclusive(&g_cfgLock);
    g_cfg = c;
    g_cfgVersion++;
    ReleaseSRWLockExclusive(&g_cfgLock);

    static const wchar_t* fxNames[] = {L"none", L"AudiophileX", L"PowerFX", L"Studio Sound FX"};
    Wh_Log(L"Settings: power=%d mode=%s fx=%s loudness=+%d dB amp=%d switching=%d magnitude=%d "
           L"speaker=%d master=%d volume=%d dB pan=%d",
           (int)c.power, c.hq ? L"hq" : L"exact", fxNames[(int)c.fx], (int)c.loudnessBias, c.apxAmp,
           c.apxSwitching, c.apxMagnitude, c.apxSpeakerPos, master, db, pan);
}

// The settings in use, for the player button's menu.
Config DspConfig() {
    AcquireSRWLockShared(&g_cfgLock);
    Config c = g_cfg;
    ReleaseSRWLockShared(&g_cfgLock);
    return c;
}

// Main power, for the player button.
bool DspMainPower() {
    AcquireSRWLockShared(&g_cfgLock);
    bool on = g_cfg.power;
    ReleaseSRWLockShared(&g_cfgLock);
    return on;
}

void DspSetMainPower(bool on) {
    AcquireSRWLockExclusive(&g_cfgLock);
    g_cfg.power = on;
    g_cfgVersion++;
    ReleaseSRWLockExclusive(&g_cfgLock);
    SaveQuick(Quick::Power, on ? 1 : 0);
    Wh_Log(L"Main power %s (player button)", on ? L"on" : L"off");
}

// ---------------------------------------------------------------------------
// DSP building blocks
// ---------------------------------------------------------------------------

namespace dsp {

constexpr double kPi = 3.14159265358979323846;

inline double DbToLin(double db) { return std::pow(10.0, db / 20.0); }

// One-pole smoothing coefficient for a time constant (seconds).
inline double Coef(double seconds, double fs) {
    return seconds <= 0 ? 1.0 : 1.0 - std::exp(-1.0 / (seconds * fs));
}

// Second-order section, transposed direct form II. The RBJ designs below are
// bilinear transforms with prewarping, so analog identities (Linkwitz-Riley
// low + high = allpass) hold exactly.
struct Biquad {
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    double z1 = 0, z2 = 0;

    inline double Run(double x) {
        double y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
    // New coefficients, same state (no click from a reset).
    void Take(const Biquad& c) {
        b0 = c.b0;
        b1 = c.b1;
        b2 = c.b2;
        a1 = c.a1;
        a2 = c.a2;
    }
    double MagnitudeDb(double f, double fs) const {
        std::complex<double> z1c = std::polar(1.0, -2 * kPi * f / fs), z2c = z1c * z1c;
        std::complex<double> num = b0 + b1 * z1c + b2 * z2c, den = 1.0 + a1 * z1c + a2 * z2c;
        return 20 * std::log10(std::abs(num) / std::abs(den));
    }
};

Biquad Normalize(double b0, double b1, double b2, double a0, double a1, double a2) {
    Biquad q;
    q.b0 = b0 / a0;
    q.b1 = b1 / a0;
    q.b2 = b2 / a0;
    q.a1 = a1 / a0;
    q.a2 = a2 / a0;
    return q;
}

Biquad Peaking(double fs, double f, double q, double db) {
    double A = std::pow(10.0, db / 40), w = 2 * kPi * f / fs, c = std::cos(w), al = std::sin(w) / (2 * q);
    return Normalize(1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A);
}

Biquad Shelf(double fs, double f, double db, bool high) {
    double A = std::pow(10.0, db / 40), w = 2 * kPi * f / fs, c = std::cos(w);
    double al = std::sin(w) / 2 * std::sqrt(2.0), sa = 2 * std::sqrt(A) * al;
    if (!high) {
        return Normalize(A * ((A + 1) - (A - 1) * c + sa), 2 * A * ((A - 1) - (A + 1) * c),
                         A * ((A + 1) - (A - 1) * c - sa), (A + 1) + (A - 1) * c + sa,
                         -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - sa);
    }
    return Normalize(A * ((A + 1) + (A - 1) * c + sa), -2 * A * ((A - 1) + (A + 1) * c),
                     A * ((A + 1) + (A - 1) * c - sa), (A + 1) - (A - 1) * c + sa,
                     2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - sa);
}

constexpr double kButterworthQ = 0.70710678118654752;

Biquad Lowpass(double fs, double f) {
    double w = 2 * kPi * f / fs, c = std::cos(w), al = std::sin(w) / (2 * kButterworthQ);
    return Normalize((1 - c) / 2, 1 - c, (1 - c) / 2, 1 + al, -2 * c, 1 - al);
}

Biquad Highpass(double fs, double f) {
    double w = 2 * kPi * f / fs, c = std::cos(w), al = std::sin(w) / (2 * kButterworthQ);
    return Normalize((1 + c) / 2, -(1 + c), (1 + c) / 2, 1 + al, -2 * c, 1 - al);
}

Biquad HighpassQ(double fs, double f, double q) {
    double w = 2 * kPi * f / fs, c = std::cos(w), al = std::sin(w) / (2 * q);
    return Normalize((1 + c) / 2, -(1 + c), (1 + c) / 2, 1 + al, -2 * c, 1 - al);
}

Biquad Allpass(double fs, double f) {
    double w = 2 * kPi * f / fs, c = std::cos(w), al = std::sin(w) / (2 * kButterworthQ);
    return Normalize(1 - al, -2 * c, 1 + al, 1 + al, -2 * c, 1 - al);
}

// First-order DC blocker.
struct DcBlock {
    double r = 0.9995, x1 = 0, y1 = 0;
    void Setup(double fs, double hz) { r = 1.0 - 2 * kPi * hz / fs; }
    inline double Run(double x) {
        double y = x - x1 + r * y1;
        x1 = x;
        y1 = y;
        return y;
    }
};

// Soft clipping above -1 dBFS; never exceeds full scale.
inline double SoftClip(double x) {
    constexpr double t = 0.8912509381337456;  // -1 dB
    double a = std::abs(x);
    if (a <= t) {
        return x;
    }
    double y = t + (1 - t) * std::tanh((a - t) / (1 - t));
    return x < 0 ? -y : y;
}

// 4x polyphase oversampler: Kaiser-windowed sinc, 256 taps at the high rate,
// cutoff at the original rate's Nyquist. Flat to 0.45 fs, images and
// aliases down about 100 dB.
class Oversampler4 {
   public:
    static constexpr int kTaps = 256, kPhase = kTaps / 4;

    template <typename F>
    double Run(double x, F&& f) {
        const double* h = Taps();
        upPos_ = (upPos_ == 0 ? kPhase : upPos_) - 1;
        up_[upPos_] = up_[upPos_ + kPhase] = x;
        for (int p = 0; p < 4; p++) {
            double u = 0;
            const double* hist = up_ + upPos_;
            for (int k = 0; k < kPhase; k++) {
                u += h[4 * k + p] * hist[k];
            }
            double v = f(u * 4.0);
            dnPos_ = (dnPos_ == 0 ? kTaps : dnPos_) - 1;
            dn_[dnPos_] = dn_[dnPos_ + kTaps] = v;
        }
        double out = 0;
        const double* hist = dn_ + dnPos_;
        for (int j = 0; j < kTaps; j++) {
            out += h[j] * hist[j];
        }
        return out;
    }

   private:
    static const double* Taps() {
        static double taps[kTaps];
        static bool ready = [] {
            auto i0 = [](double x) {
                double sum = 1, term = 1;
                for (int k = 1; k < 40; k++) {
                    term *= (x / (2 * k)) * (x / (2 * k));
                    sum += term;
                }
                return sum;
            };
            const double beta = 10.0, fc = 0.125, mid = (kTaps - 1) / 2.0;
            double sum = 0;
            for (int n = 0; n < kTaps; n++) {
                double t = n - mid;
                double sinc = t == 0 ? 2 * fc : std::sin(2 * kPi * fc * t) / (kPi * t);
                double r = 2.0 * n / (kTaps - 1) - 1.0;
                taps[n] = sinc * i0(beta * std::sqrt(std::max(0.0, 1 - r * r))) / i0(beta);
                sum += taps[n];
            }
            for (double& t : taps) {
                t /= sum;
            }
            return true;
        }();
        (void)ready;
        return taps;
    }

    double up_[2 * kPhase] = {};
    double dn_[2 * kTaps] = {};
    int upPos_ = 0, dnPos_ = 0;
};

// Freeverb-style room (Jezar's public domain design).
class Room {
   public:
    void Setup(double fs, double room, double damp, double wet, double width) {
        static const int combs[8] = {1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617};
        static const int alls[4] = {556, 441, 341, 225};
        double scale = fs / 44100.0;
        for (int c = 0; c < 2; c++) {
            int spread = c ? 23 : 0;
            for (int i = 0; i < 8; i++) {
                comb_[c][i].Resize((size_t)((combs[i] + spread) * scale));
            }
            for (int i = 0; i < 4; i++) {
                all_[c][i].Resize((size_t)((alls[i] + spread) * scale));
            }
        }
        feedback_ = room;
        damp1_ = damp;
        damp2_ = 1 - damp;
        wet1_ = wet * (width / 2 + 0.5);
        wet2_ = wet * ((1 - width) / 2);
    }
    inline void Run(double& l, double& r) {
        double in = (l + r) * 0.015, ol = 0, orr = 0;
        for (int i = 0; i < 8; i++) {
            ol += comb_[0][i].Run(in, feedback_, damp1_, damp2_);
            orr += comb_[1][i].Run(in, feedback_, damp1_, damp2_);
        }
        for (int i = 0; i < 4; i++) {
            ol = all_[0][i].Run(ol);
            orr = all_[1][i].Run(orr);
        }
        l += ol * wet1_ + orr * wet2_;
        r += orr * wet1_ + ol * wet2_;
    }

   private:
    struct Comb {
        std::vector<double> buf;
        size_t i = 0;
        double store = 0;
        void Resize(size_t n) {
            if (buf.size() != std::max<size_t>(n, 1)) {
                buf.assign(std::max<size_t>(n, 1), 0.0);
                i = 0;
            }
        }
        inline double Run(double x, double fb, double d1, double d2) {
            double y = buf[i];
            store = y * d2 + store * d1;
            buf[i] = x + store * fb;
            if (++i >= buf.size()) i = 0;
            return y;
        }
    };
    struct All {
        std::vector<double> buf;
        size_t i = 0;
        void Resize(size_t n) {
            if (buf.size() != std::max<size_t>(n, 1)) {
                buf.assign(std::max<size_t>(n, 1), 0.0);
                i = 0;
            }
        }
        inline double Run(double x) {
            double b = buf[i];
            buf[i] = x + b * 0.5;
            if (++i >= buf.size()) i = 0;
            return b - x;
        }
    };
    Comb comb_[2][8];
    All all_[2][4];
    double feedback_ = 0.77, damp1_ = 0.5, damp2_ = 0.5, wet1_ = 0, wet2_ = 0;
};

// Headphone crossfeed: each ear hears the other channel's lows, a little
// later and quieter, as with speakers.
class Crossfeed {
   public:
    void Setup(double fs) {
        a_ = Coef(1.0 / (2 * kPi * 700.0), fs);
        delay_ = std::clamp((int)std::lround(0.0003 * fs), 1, kMax - 1);
    }
    inline void Run(double& l, double& r) {
        lpL_ += a_ * (l - lpL_);
        lpR_ += a_ * (r - lpR_);
        bufL_[pos_] = lpL_;
        bufR_[pos_] = lpR_;
        int rd = pos_ - delay_;
        if (rd < 0) rd += kMax;
        double fromL = bufL_[rd], fromR = bufR_[rd];
        pos_ = (pos_ + 1) % kMax;
        constexpr double g = 0.3, norm = 1.0 / 1.3;
        double nl = (l + g * fromR) * norm, nr = (r + g * fromL) * norm;
        l = nl;
        r = nr;
    }

   private:
    static constexpr int kMax = 256;
    double bufL_[kMax] = {}, bufR_[kMax] = {};
    double lpL_ = 0, lpR_ = 0, a_ = 0.1;
    int pos_ = 0, delay_ = 14;
};

// ---------------------------------------------------------------------------
// The engine
// ---------------------------------------------------------------------------

// The preset turned into processing parameters, with the settings applied.
struct EngineParams {
    bool active = false;
    double inDb = 0;
    bool dc = false;
    double eqDb[23] = {};
    bool tone = false;
    double toneDb[3] = {};
    double tweeterDb = 0, tweeterHz = 10000;
    double xover[6] = {};
    double bandDb[7] = {};
    double comp[8] = {}, compThr[8] = {}, limThr[8] = {};
    bool trans = false;
    double transAmt[7] = {}, transSustain[7] = {}, transAttack[7] = {};
    double globalDb = 0;
    double width = 1;
    bool reverb = false;
    double revRoom = 0.24, revDamp = 2, revWet = 0, revWidth = 0.28;
    int character = -1;  // -1 none, 0 solid state, 1 tube, 2 adaptive
    double vintageDb = 0;
    double outGain = 1;
    bool crossfeed = false;
    bool match = false;      // keep the loudness matched to the input
    double matchBias = 1.0;  // by this much above it (dB)

    bool operator==(const EngineParams&) const = default;
};

// EQ band centres: eq0..eq20 run from 20 Hz to 20 kHz in half octaves;
// eq21 and eq22 continue below eq0.
inline double EqFrequency(int i) {
    if (i <= 20) return 20.0 * std::pow(1000.0, i / 20.0);
    return i == 21 ? 20.0 / std::sqrt(2.0) : 10.0;
}

EngineParams FromPreset(const AdapsPreset& p, double magScale) {
    EngineParams e;
    e.active = true;
    e.inDb = -p.headroom;
    e.dc = p.dcfilter != 0;
    for (int i = 0; i < 23; i++) {
        e.eqDb[i] = 20 * std::log10(std::max(p.eq[i], 1e-3f));
    }
    e.tone = p.enable3band != 0;
    for (int i = 0; i < 3; i++) {
        e.toneDb[i] = p.tone3[i];
    }
    for (int j = 0; j < 6; j++) {
        double hi = p.bandHi[j], lo = p.bandLo[j + 1];
        e.xover[j] = lo > 0 && hi > 0 ? std::sqrt(hi * lo) : std::max(hi, lo);
    }
    double mag = std::max(0.0, (double)p.magnitude * magScale);
    for (int k = 0; k < 7; k++) {
        e.bandDb[k] = p.atten[k];
    }
    for (int k = 0; k < 8; k++) {
        e.comp[k] = std::clamp(p.compr[k] * mag, -0.6, 0.95);
        e.compThr[k] = p.comprlim[k];
        e.limThr[k] = p.lim[k];
    }
    e.globalDb = p.atten[7];
    e.trans = p.enableTrans != 0 && mag > 0;
    for (int k = 0; k < 7; k++) {
        e.transAmt[k] = p.trans[k][0] * mag;
        e.transSustain[k] = p.trans[k][1];
        e.transAttack[k] = p.trans[k][2];
    }
    e.width = 1 + p.stereoMag * mag;
    e.reverb = p.reverb != 0;
    e.revRoom = p.revRoom;
    e.revDamp = p.revDamp;
    e.revWet = p.revWet * 3.0 / std::max(p.revDry * 2.0, 0.1) * 0.5;
    e.revWidth = p.revWidth;
    e.outGain = p.eqall;
    return e;
}

EngineParams ParamsFor(const Config& c) {
    EngineParams e;
    if (c.fx == Fx::Apx) {
        e = FromPreset(kApxPresets[std::clamp(c.apxAmp, 0, 3)], std::pow(2.0, c.apxMagnitude / 23.0));
        e.width *= 1 + 0.5 * c.apxSpeakerPos / 23.0;
        e.character = c.apxSwitching == 1 ? 1 : c.apxSwitching == 2 ? 0 : 2;
        e.crossfeed = c.apxHeadphones;
        if (c.apxLimiter == 1 && e.limThr[7] > 2.9) {
            e.limThr[7] = -1.0;
        } else if (c.apxLimiter == 2) {
            e.limThr[7] = 3;
        }
    } else if (c.fx == Fx::PowerFx && c.pfxEnable) {
        e = FromPreset(kPowerFxPresets[std::clamp(c.pfxPreset, 0, 8)], c.pfxDrive / 100.0);
        for (int k = 0; k < 7; k++) {
            e.transAmt[k] *= c.pfxFidelity / 50.0;
            double level = k <= 2 ? c.pfxBass : k == 3 ? c.pfxMid : c.pfxTreble;
            double tilt = (c.pfxBalance - 50) / 50.0 * 3.0 * (k - 3) / 3.0;
            e.bandDb[k] += level + tilt;
        }
        e.bandDb[3] += 3.0 * c.pfxVocal / 100.0;
        e.bandDb[4] += 1.5 * c.pfxVocal / 100.0;
        double deep = (50 - c.pfxBassType) / 50.0;   // + deep, - punch
        e.bandDb[0] += 2.0 * deep;
        e.transAmt[1] -= 0.15 * deep;
        e.transAmt[2] -= 0.15 * deep;
        double sharp = (50 - c.pfxTrebleType) / 50.0;  // + sharp, - smooth
        e.bandDb[5] += 1.5 * sharp;
        e.bandDb[6] += 1.0 * sharp;
        if (c.pfxAmbLevel > 0) {
            e.reverb = true;
            e.revWet = 0.4 * c.pfxAmbLevel / 100.0;
            e.revRoom = 0.1 + 0.8 * c.pfxAmbience / 100.0;
        }
        if (c.pfxVintage) {
            e.character = 1;
            e.vintageDb = -1.5;
        }
    } else if (c.fx == Fx::StudioSound && c.ssPower) {
        e = FromPreset(kAcuityPreset, 1.0);
        e.crossfeed = c.ssHeadphones;
        if (!c.ssClarity) {
            for (int k = 3; k < 7; k++) {
                e.bandDb[k] = 0;
                e.transAmt[k] = 0;
                e.comp[k] = 0;
            }
        }
        if (!c.ssBass) {
            for (int k = 0; k < 3; k++) {
                e.bandDb[k] = 0;
                e.transAmt[k] = 0;
                e.comp[k] = 0;
            }
        }
        if (c.ssIntensifier) {
            e.bandDb[0] += 0.4 * c.ssIntensifierLevel;
            e.bandDb[1] += 0.6 * c.ssIntensifierLevel;
        }
        if (c.ssSpectral) {
            for (int k = 0; k < 7; k++) {
                e.bandDb[k] += c.ssEq[k];
            }
            if (c.ssAnalog) {
                e.character = 1;
            }
        }
        if (c.ssTweeter) {
            static const double db[3] = {1.5, -0.5, 1.0}, hz[3] = {10000, 10000, 14000};
            int t = std::clamp(c.ssTweeterType, 0, 2);
            e.tweeterDb = db[t];
            e.tweeterHz = hz[t];
        }
    }
    e.match = true;
    e.matchBias = c.loudnessBias;
    return e;
}

// Lookahead peak limiter: the signal is delayed 1 ms, so the gain is down
// before a peak arrives and nothing gets past the ceiling.
class PeakLimiter {
   public:
    void Setup(double fs, double ceilingDb, double releaseSec) {
        int d = std::clamp((int)std::lround(0.001 * fs), 8, kMax);
        if (d != d_) {
            d_ = d;
            Reset();
        }
        ceiling_ = DbToLin(ceilingDb);
        aRel_ = Coef(releaseSec, fs);
    }
    // Returns the delayed, limited pair.
    inline void Run(double& l, double& r) {
        double m = std::max(std::abs(l), std::abs(r));
        need_[pos_] = m > ceiling_ ? ceiling_ / m : 1.0;
        dl_[pos_] = l;
        dr_[pos_] = r;
        double held = 1.0;
        for (int i = 0; i < d_; i++) held = std::min(held, need_[i]);
        rel_ = held < rel_ ? held : rel_ + aRel_ * (held - rel_);
        sum_ += rel_ - box_[pos_];
        box_[pos_] = rel_;
        double g = std::min(sum_ / d_, 1.0);
        int out = pos_ + 1 == d_ ? 0 : pos_ + 1;  // oldest = d - 1 samples ago
        l = dl_[out] * g;
        r = dr_[out] * g;
        pos_ = out;
    }

   private:
    static constexpr int kMax = 512;
    void Reset() {
        for (int i = 0; i < kMax; i++) {
            need_[i] = box_[i] = 1.0;
            dl_[i] = dr_[i] = 0.0;
        }
        sum_ = d_;
        rel_ = 1.0;
        pos_ = 0;
    }
    double need_[kMax], box_[kMax], dl_[kMax], dr_[kMax];
    double ceiling_ = 1, aRel_ = 0.001, sum_ = 0, rel_ = 1;
    int d_ = 0, pos_ = 0;
};

// One band's (or the whole signal's) dynamics: gain, compressor, transient
// shaper and limiter. Levels and gains are worked out every 4 samples; the
// gain is smoothed every sample.
struct Dynamics {
    double staticDb = 0, extraDb = 0;
    bool useComp = false, useTrans = false, useLim = false;
    double comp = 0, thr = 0, limLin = 2, transAmt = 0;
    double aRmsA = 1, aRmsR = 1, aFast = 1, aSlow = 1, aLimA = 1, aLimR = 1, aSmooth = 1;
    double rms = 0, envF = 0, envS = 0, target = 1, gain = 1, limGain = 1;
    int ctl = 0;

    void Setup(double fs, double fc, double db, double compAmount, double compThr, double limDb,
               bool trans, double tAmt, double tSustain, double tAttack, double rmsAttack, double rmsRelease) {
        staticDb = db;
        comp = compAmount;
        thr = compThr;
        useComp = std::abs(comp) > 1e-4;
        limLin = DbToLin(limDb);
        useLim = limDb < 2.9;
        transAmt = tAmt;
        useTrans = trans && std::abs(tAmt) > 1e-4;
        aRmsA = Coef(rmsAttack, fs);
        aRmsR = Coef(rmsRelease, fs);
        double fast = std::max(0.0005 * std::pow(20.0, std::clamp(tAttack, 0.0, 1.0)), 1.0 / fc);
        double slow = std::max(0.005 * std::pow(100.0, std::clamp(tSustain, 0.0, 1.0)), 4 * fast);
        aFast = Coef(fast, fs);
        aSlow = Coef(slow, fs);
        aLimA = Coef(std::clamp(0.25 / fc, 0.0001, 0.005), fs);
        aLimR = Coef(std::clamp(4.0 / fc, 0.03, 0.25), fs);
        aSmooth = Coef(std::clamp(0.5 / fc, 0.0003, 0.01), fs);
    }

    inline double Run(double l, double r) {
        double p = 0.5 * (l * l + r * r);
        rms += (p > rms ? aRmsA : aRmsR) * (p - rms);
        double m = std::max(std::abs(l), std::abs(r));
        if (useTrans) {
            envF += aFast * (m - envF);
            envS += aSlow * (m - envS);
        }
        if (--ctl <= 0) {
            ctl = 4;
            double db = staticDb + extraDb;
            if (useComp) {
                constexpr double knee = 6.0;
                double over = 10 * std::log10(rms + 1e-24) - thr, g;
                if (over <= -knee / 2) {
                    g = 0;
                } else if (over < knee / 2) {
                    g = -comp * (over + knee / 2) * (over + knee / 2) / (2 * knee);
                } else {
                    g = -comp * over;
                }
                db += std::clamp(g, -24.0, 12.0);
            }
            if (useTrans) {
                double ratio = 20 * std::log10((envF + 1e-9) / (envS + 1e-9));
                db += std::clamp(2.0 * transAmt * ratio, -9.0, 9.0);
            }
            target = DbToLin(db);
        }
        gain += aSmooth * (target - gain);
        double g = gain;
        if (useLim) {
            double y = m * g;
            double need = y > limLin ? limLin / y : 1.0;
            limGain += (need < limGain ? aLimA : aLimR) * (need - limGain);
            g *= limGain;
        }
        return g;
    }
};

class Engine {
   public:
    void Setup(const EngineParams& p, double fs, bool hq) {
        p_ = p;
        fs_ = fs;
        hq_ = hq;
        inGain_ = DbToLin(p.inDb);
        globalGain_ = DbToLin(p.globalDb);
        for (int c = 0; c < 2; c++) {
            dc_[c].Setup(fs, 5.0);
            dcPost_[c].Setup(fs, 5.0);
        }

        // 23-band EQ. The bands overlap, so each band's gain is corrected
        // until the cascade hits every preset value at the band centres.
        double target[23], gain[23];
        bool use[23];
        int count = 0;
        for (int i = 0; i < 23; i++) {
            target[i] = p.eqDb[i];
            gain[i] = target[i];
            use[i] = EqFrequency(i) < 0.45 * fs;
        }
        constexpr double q = 2.0;
        for (int iter = 0; iter < 10; iter++) {
            for (int i = 0; i < 23; i++) {
                if (!use[i]) continue;
                double resp = 0;
                for (int j = 0; j < 23; j++) {
                    if (use[j] && std::abs(gain[j]) > 1e-6) {
                        resp += Peaking(fs, EqFrequency(j), q, gain[j]).MagnitudeDb(EqFrequency(i), fs);
                    }
                }
                gain[i] = std::clamp(gain[i] + (target[i] - resp), -18.0, 18.0);
            }
        }
        for (int i = 0; i < 23; i++) {
            // A band at 0 dB may still need a correction for its neighbours.
            if (use[i] && std::abs(gain[i]) > 0.005) {
                Biquad b = Peaking(fs, EqFrequency(i), q, gain[i]);
                eqIndex_[count++] = i;
                for (int c = 0; c < 2; c++) eq_[c][i].Take(b);
            }
        }
        eqCount_ = count;

        // Tone stage: 3-band tone, tweeter tuner, vintage softening.
        toneCount_ = 0;
        auto addTone = [&](const Biquad& b) {
            for (int c = 0; c < 2; c++) tone_[c][toneCount_].Take(b);
            toneCount_++;
        };
        if (p.tone) {
            if (p.toneDb[0]) addTone(Shelf(fs, 200, p.toneDb[0], false));
            if (p.toneDb[1]) addTone(Peaking(fs, 1000, 0.7, p.toneDb[1]));
            if (p.toneDb[2]) addTone(Shelf(fs, 4000, p.toneDb[2], true));
        }
        if (p.tweeterDb && p.tweeterHz < 0.45 * fs) addTone(Shelf(fs, p.tweeterHz, p.tweeterDb, true));
        if (p.vintageDb && 9000 < 0.45 * fs) addTone(Shelf(fs, 9000, p.vintageDb, true));

        // Crossovers: increasing, at least 1.15x apart, below 0.42 fs.
        double x[6];
        for (int j = 0; j < 6; j++) x[j] = std::max(p.xover[j], 15.0);
        for (int j = 5; j >= 0; j--) {
            double cap = j == 5 ? 0.42 * fs : x[j + 1] / 1.15;
            x[j] = std::min(x[j], cap);
        }
        for (int j = 1; j < 6; j++) x[j] = std::max(x[j], x[j - 1] * 1.15);
        for (int j = 0; j < 6; j++) {
            Biquad lp = Lowpass(fs, x[j]), hp = Highpass(fs, x[j]), ap = Allpass(fs, x[j]);
            for (int c = 0; c < 2; c++) {
                lp_[c][j][0].Take(lp);
                lp_[c][j][1].Take(lp);
                hp_[c][j][0].Take(hp);
                hp_[c][j][1].Take(hp);
                for (int k = 0; k < 6; k++) ap_[c][k][j].Take(ap);
            }
        }

        // Band and whole-signal dynamics.
        for (int k = 0; k < 7; k++) {
            double fc = k == 0 ? x[0] / 2 : k == 6 ? std::min(2 * x[5], 0.45 * fs) : std::sqrt(x[k - 1] * x[k]);
            band_[k].Setup(fs, fc, p.bandDb[k], p.comp[k], p.compThr[k], p.limThr[k], p.trans, p.transAmt[k],
                           p.transSustain[k], p.transAttack[k], std::clamp(2.0 / fc, 0.003, 0.05),
                           std::clamp(10.0 / fc, 0.06, 0.4));
        }
        // The whole-signal compressor has automatic make-up gain: a full-scale
        // signal keeps its level, quieter ones come up (PowerFX's loudness).
        double makeup = std::max(p.comp[7], 0.0) * std::max(-p.compThr[7], 0.0);
        global_.Setup(fs, 100.0, makeup, p.comp[7], p.compThr[7], 3.0, false, 0, 0.5, 0.5, 0.01, 0.2);
        global_.aSmooth = Coef(0.002, fs);
        useLimiter_ = p.limThr[7] < 2.9;
        limiter_.Setup(fs, p.limThr[7], 0.1);

        if (p.reverb) {
            room_.Setup(fs, p.revRoom * 0.28 + 0.7, std::min(p.revDamp * 0.4, 0.95), p.revWet, p.revWidth);
        }
        crossfeed_.Setup(fs);

        // Loudness matching: K-weighting (ITU-R BS.1770) of the input and of
        // the processed sound. A new sound is measured afresh: both averages
        // start from zero together, so their ratio is right from the start.
        Biquad kShelf = Shelf(fs, 1681.974450955533, 3.999843853973347, true);
        Biquad kHigh = HighpassQ(fs, 38.13547087602444, 0.5003270373238773);
        for (int c = 0; c < 2; c++) {
            kDry_[c][0].Take(kShelf);
            kDry_[c][1].Take(kHigh);
            kWet_[c][0].Take(kShelf);
            kWet_[c][1].Take(kHigh);
            kOut_[c][0].Take(kShelf);
            kOut_[c][1].Take(kHigh);
        }
        aLoud_ = Coef(5.0, fs);
        aCheck_ = Coef(1.0, fs);
        kCorr_ = 64.0 / fs / 1.5;  // integrates the output error with a 1.5 s time constant
        aMatch_ = Coef(0.5, fs / 64);
        aGain_ = Coef(0.05, fs);
        pDry_ = pWet_ = pDryCheck_ = pOut_ = 0;
        if (!p.match) {
            matchDb_ = 0;
            matchGain_ = matchTarget_ = 1;
        } else if (!primed_) {
            primed_ = true;
            matchDb_ = -p.inDb + p.matchBias;  // first guess: give the headroom back
            matchGain_ = matchTarget_ = DbToLin(matchDb_);
        }
        final_.Setup(fs, -0.5, 0.08);

        if (p.character == 0) tube_ = 0;
        if (p.character == 1) tube_ = 1;
        Voice();
        aCrestRms_ = Coef(3.0, fs);
        aCrestPeak_ = std::exp(-1.0 / (1.5 * fs));
        aTube_ = Coef(2.0, fs);
    }

    // The gain the engine applies to signals it doesn't process (surround
    // channels), so they stay in balance with the processed pair.
    double CurrentGain() const { return inGain_ * globalGain_ * p_.outGain * matchGain_; }

    void Process(double* L, double* R, size_t n) {
        for (size_t i = 0; i < n; i++) {
            double kl = kDry_[0][1].Run(kDry_[0][0].Run(L[i]));
            double kr = kDry_[1][1].Run(kDry_[1][0].Run(R[i]));
            pDry_ += aLoud_ * (kl * kl + kr * kr - pDry_);
            double l = L[i] * inGain_, r = R[i] * inGain_;
            if (p_.dc) {
                l = dc_[0].Run(l);
                r = dc_[1].Run(r);
            }
            for (int e = 0; e < eqCount_; e++) {
                int k = eqIndex_[e];
                l = eq_[0][k].Run(l);
                r = eq_[1][k].Run(r);
            }
            for (int t = 0; t < toneCount_; t++) {
                l = tone_[0][t].Run(l);
                r = tone_[1][t].Run(r);
            }

            // Split into 7 bands (Linkwitz-Riley, 4th order); every band
            // gets the allpass of the splits after it, so they sum flat.
            double bl[7], br[7], restL = l, restR = r;
            for (int j = 0; j < 6; j++) {
                bl[j] = lp_[0][j][1].Run(lp_[0][j][0].Run(restL));
                br[j] = lp_[1][j][1].Run(lp_[1][j][0].Run(restR));
                restL = hp_[0][j][1].Run(hp_[0][j][0].Run(restL));
                restR = hp_[1][j][1].Run(hp_[1][j][0].Run(restR));
            }
            bl[6] = restL;
            br[6] = restR;
            double sl = 0, sr = 0;
            for (int k = 0; k < 7; k++) {
                for (int j = k + 1; j < 6; j++) {
                    bl[k] = ap_[0][k][j].Run(bl[k]);
                    br[k] = ap_[1][k][j].Run(br[k]);
                }
                double g = band_[k].Run(bl[k], br[k]);
                sl += bl[k] * g;
                sr += br[k] * g;
            }
            double g = global_.Run(sl, sr);
            l = sl * g;
            r = sr * g;
            if (useLimiter_) limiter_.Run(l, r);
            l *= globalGain_;
            r *= globalGain_;

            if (p_.width != 1.0) {
                double m = 0.5 * (l + r), s = 0.5 * (l - r) * p_.width;
                l = m + s;
                r = m - s;
            }
            if (p_.reverb) room_.Run(l, r);
            if (p_.crossfeed) crossfeed_.Run(l, r);

            if (p_.character == 2) Adapt(0.5 * (l + r));

            // Amp character and output gain.
            if (p_.character >= 0) {
                double t = tube_, og = p_.outGain;
                auto stage = [t, og](double x) {
                    double tube = x + 0.05 * x * x - 0.01 * x * x * x;
                    double solid = x - 0.006 * x * x * x;
                    return (t * tube + (1 - t) * solid) * og;
                };
                if (hq_) {
                    l = os_[0].Run(l, stage);
                    r = os_[1].Run(r, stage);
                } else {
                    l = stage(l);
                    r = stage(r);
                }
                l = dcPost_[0].Run(l);
                r = dcPost_[1].Run(r);
            } else {
                l *= p_.outGain;
                r *= p_.outGain;
            }

            // Loudness matched to the input, then the safety limiter.
            double wl = kWet_[0][1].Run(kWet_[0][0].Run(l));
            double wr = kWet_[1][1].Run(kWet_[1][0].Run(r));
            pWet_ += aLoud_ * (wl * wl + wr * wr - pWet_);
            matchGain_ += aGain_ * (matchTarget_ - matchGain_);
            l *= matchGain_;
            r *= matchGain_;
            final_.Run(l, r);
            double ol = kOut_[0][1].Run(kOut_[0][0].Run(l));
            double orr = kOut_[1][1].Run(kOut_[1][0].Run(r));
            pOut_ += aCheck_ * (ol * ol + orr * orr - pOut_);
            pDryCheck_ += aCheck_ * (kl * kl + kr * kr - pDryCheck_);
            if (++loudCount_ >= 64) {
                loudCount_ = 0;
                Match();
            }
            L[i] = l;
            R[i] = r;
        }
    }

   private:
    // Steers the output gain so the processed sound's loudness sits
    // matchBias dB above the input's. Silence (below -70 dB) is ignored.
    // The gain comes from comparing the input with the processed sound;
    // a check on the final output (after the safety limiter) trims it, adding
    // up to 4 dB when the limiter costs loudness, so it never ends up quieter.
    void Match() {
        if (!p_.match || pDry_ < 1e-7 || pWet_ < 1e-14) {
            return;
        }
        double want = 10 * std::log10(pDry_ / pWet_) + p_.matchBias;
        if (pDryCheck_ > 1e-7 && pOut_ > 1e-14) {
            double short_ = 10 * std::log10(pDryCheck_ / pOut_) + p_.matchBias;  // > 0: too quiet
            corrDb_ = std::clamp(corrDb_ + kCorr_ * short_, -2.0, 4.0);
        }
        want = std::clamp(want + corrDb_, -12.0, 18.0);
        matchDb_ += aMatch_ * (want - matchDb_);
        matchTarget_ = DbToLin(matchDb_);
    }

    // Adaptive tube / solid state: dynamic music (high crest factor) leans
    // to the tube, dense music to solid state.
    void Adapt(double m) {
        crestPeak_ = std::max(std::abs(m), crestPeak_ * aCrestPeak_);
        crestRms_ += aCrestRms_ * (m * m - crestRms_);
        if (++crestCount_ >= 256) {
            crestCount_ = 0;
            if (crestRms_ > 1e-10) {
                double crest = 20 * std::log10(crestPeak_ / std::sqrt(crestRms_));
                tubeTarget_ = std::clamp((crest - 10.0) / 6.0, 0.0, 1.0);
            }
            Voice();
        }
        tube_ += aTube_ * (tubeTarget_ - tube_);
    }

    // Solid state: dynamic, powerful bass. Tube: warm midrange.
    void Voice() {
        bool on = p_.character >= 0;
        band_[0].extraDb = band_[1].extraDb = on ? 0.6 * (1 - tube_) : 0.0;
        band_[2].extraDb = band_[3].extraDb = on ? 0.4 * tube_ : 0.0;
        for (int k = 4; k < 7; k++) band_[k].extraDb = 0;
    }

    EngineParams p_;
    double fs_ = 48000;
    bool hq_ = false;
    double inGain_ = 1, globalGain_ = 1;
    DcBlock dc_[2], dcPost_[2];
    Biquad eq_[2][23];
    int eqIndex_[23] = {}, eqCount_ = 0;
    Biquad tone_[2][6];
    int toneCount_ = 0;
    Biquad lp_[2][6][2], hp_[2][6][2], ap_[2][7][6];
    Dynamics band_[7], global_;
    PeakLimiter limiter_;
    bool useLimiter_ = false;
    Room room_;
    Crossfeed crossfeed_;
    Oversampler4 os_[2];
    double tube_ = 0.5, tubeTarget_ = 0.5, crestPeak_ = 0, crestRms_ = 0;
    double aCrestRms_ = 0, aCrestPeak_ = 0, aTube_ = 0;
    int crestCount_ = 0;
    Biquad kDry_[2][2], kWet_[2][2], kOut_[2][2];
    double pDry_ = 0, pWet_ = 0, pDryCheck_ = 0, pOut_ = 0, corrDb_ = 0;
    double aLoud_ = 0, aCheck_ = 0, kCorr_ = 0, aMatch_ = 0, aGain_ = 0;
    double matchDb_ = 0, matchGain_ = 1, matchTarget_ = 1;
    int loudCount_ = 0;
    bool primed_ = false;
    PeakLimiter final_;
};

}  // namespace dsp

// ---------------------------------------------------------------------------
// Streams
// ---------------------------------------------------------------------------

enum class SampleType { Unsupported, Float32, Int16, Int24, Int32 };

struct Format {
    SampleType type = SampleType::Unsupported;
    WORD channels = 0;
    DWORD rate = 0;
    WORD blockAlign = 0;
    DWORD mask = 0;  // speaker positions (SPEAKER_*), one bit per channel
};

// The usual speaker layout for formats that don't name one.
DWORD DefaultChannelMask(WORD channels) {
    constexpr DWORD kStereo = SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT;
    constexpr DWORD kBack = SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT;
    switch (channels) {
        case 1: return SPEAKER_FRONT_CENTER;
        case 2: return kStereo;
        case 3: return kStereo | SPEAKER_FRONT_CENTER;
        case 4: return kStereo | kBack;
        case 5: return kStereo | SPEAKER_FRONT_CENTER | kBack;
        case 6: return kStereo | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | kBack;
        case 7: return kStereo | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | kBack | SPEAKER_BACK_CENTER;
        case 8: return kStereo | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | kBack | SPEAKER_SIDE_LEFT |
                       SPEAKER_SIDE_RIGHT;
        default: return 0;
    }
}

Format ParseFormat(const WAVEFORMATEX* wf) {
    Format f;
    if (!wf) {
        return f;
    }
    f.channels = wf->nChannels;
    f.rate = wf->nSamplesPerSec;
    f.blockAlign = wf->nBlockAlign;
    f.mask = DefaultChannelMask(f.channels);

    // KSDATAFORMAT_SUBTYPE_PCM / _IEEE_FLOAT share everything but Data1.
    constexpr GUID kSubtypeBase = {
        0x00000000, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71}};
    WORD tag = wf->wFormatTag;
    WORD bits = wf->wBitsPerSample;
    WORD valid = bits;
    if (tag == WAVE_FORMAT_EXTENSIBLE && wf->cbSize >= 22) {
        auto* ext = (const WAVEFORMATEXTENSIBLE*)wf;
        GUID sub = ext->SubFormat;
        DWORD kind = sub.Data1;
        sub.Data1 = 0;
        if (!IsEqualGUID(sub, kSubtypeBase)) {
            return f;
        }
        tag = (WORD)kind;
        if (ext->Samples.wValidBitsPerSample) {
            valid = ext->Samples.wValidBitsPerSample;
        }
        if (ext->dwChannelMask) {
            f.mask = ext->dwChannelMask;
        }
    }

    if (f.channels == 0 || f.blockAlign != f.channels * (bits / 8)) {
        return f;
    }
    if (tag == WAVE_FORMAT_IEEE_FLOAT && bits == 32) {
        f.type = SampleType::Float32;
    } else if (tag == WAVE_FORMAT_PCM && bits == 16) {
        f.type = SampleType::Int16;
    } else if (tag == WAVE_FORMAT_PCM && bits == 24) {
        f.type = SampleType::Int24;
    } else if (tag == WAVE_FORMAT_PCM && bits == 32 && valid >= 24) {
        f.type = SampleType::Int32;
    }
    return f;
}

const wchar_t* TypeName(SampleType t) {
    switch (t) {
        case SampleType::Float32: return L"float32";
        case SampleType::Int16: return L"int16";
        case SampleType::Int24: return L"int24";
        case SampleType::Int32: return L"int32";
        default: return L"unsupported";
    }
}

// Word length; 33 stands for 32-bit float.
int TypeBits(SampleType t) {
    switch (t) {
        case SampleType::Int16: return 16;
        case SampleType::Int24: return 24;
        case SampleType::Int32: return 32;
        default: return 33;
    }
}

constexpr int kMaxChannels = 32;

// Flushes denormals to zero while the DSP runs (the IIR tails would otherwise
// decay into them), and puts the thread's own setting back after. x86 and x64
// only (MXCSR); ARM64 takes denormals at full speed.
class DenormalsOff {
   public:
#if defined(__x86_64__) || defined(__i386__)
    DenormalsOff() : old_(_mm_getcsr()) { _mm_setcsr(old_ | 0x8040); }
    ~DenormalsOff() { _mm_setcsr(old_); }
#else
    DenormalsOff() {}
#endif
    DenormalsOff(const DenormalsOff&) = delete;
    DenormalsOff& operator=(const DenormalsOff&) = delete;
#if defined(__x86_64__) || defined(__i386__)

   private:
    unsigned old_;
#endif
};

// One stream's processing: reads the player's samples, runs the engine and
// the output stage, writes them out (dithered when reduced to integers).
// The output goes back into the player's own buffer (the test bench also
// runs it between two buffers in different formats).
//
// Settings changes (the power button included) never switch abruptly: the
// old sound and the new one both run for 40 ms and are crossfaded. A new
// engine starts as a copy of the old one, so its filters, dynamics and
// reverb carry on. The engine keeps running while Main power is off, so
// switching back on starts warm.
class DspChain {
   public:
    // Called on the stream's thread when the settings change. The first call
    // sets up; later ones take effect at the next block, with a crossfade.
    // `in` is the player's format, `out` the device stream's (same channels
    // and rate).
    void Configure(const Config& c, const Format& in, const Format& out, uint32_t seed) {
        if (!rng_) rng_ = seed | 1;
        if (!started_) {
            started_ = true;
            fmt_ = in;
            out_ = out;
            SetupChannels();
            fadeLen_ = std::max<size_t>(1, (size_t)(in.rate * 0.04));
            cur_ = c;
            curParams_ = dsp::ParamsFor(c);
            if (curParams_.active) {
                eng_ = std::make_unique<dsp::Engine>();
                eng_->Setup(curParams_, in.rate, c.hq);
            }
            return;
        }
        pending_ = c;
        hasPending_ = true;
    }

    void Configure(const Config& c, const Format& f, uint32_t seed) { Configure(c, f, f, seed); }

    // Fades the sound in over `ms` (snapped to the original's slider steps),
    // from the next block on.
    void FadeIn(int ms) {
        ms = SnapFadeMs(ms);
        fadeInLen_ = (size_t)std::floor(ms * (double)(float)(fmt_.rate / 1000.0));
        fadeInPos_ = 0;
    }

    // The original's fade slider: 10 ms steps to 100, 20 to 300, 50 to 1000,
    // 100 to 2000, 200 to 5000, 500 to 30000. Any length snaps to the nearest
    // step (a tie goes to the shorter one).
    static int SnapFadeMs(int ms) {
        static const int steps[6][2] = {{0, 10}, {100, 20}, {300, 50}, {1000, 100}, {2000, 200}, {5000, 500}};
        int best = 0;
        for (int i = 0; i < 6; i++) {
            int end = i < 5 ? steps[i + 1][0] : 30001;
            for (int v = steps[i][0]; v < end; v += steps[i][1]) {
                if (std::abs(v - ms) < std::abs(best - ms)) best = v;
            }
        }
        return best;
    }

    // Processes `frames` frames of the player's samples at `in` into `out`
    // (the same buffer unless the stream was switched to float).
    void Run(const BYTE* in, BYTE* out, size_t frames) {
        int ch = fmt_.channels;
        if (!started_ || ch <= 0 || ch > kMaxChannels) {
            return;
        }
        if (hasPending_ && !fadeLeft_) {
            Apply();
        }
        if (!cur_.power) {
            fadeInLen_ = 0;  // a fade-in only plays with Main power on
        }
        if (!fadeLeft_ && !eng_ && fadeInPos_ >= fadeInLen_ && Dry(cur_, false)) {
            if (in != out) Copy(in, out, frames * ch);  // nothing runs, nothing changes
            return;
        }
        DenormalsOff denormalsOff;
        constexpr size_t kBlock = 512;
        if (buf_.size() < kBlock * ch) {
            buf_.assign(kBlock * ch, 0.0);
            for (auto* v : {&curL_, &curR_, &prevL_, &prevR_}) v->assign(kBlock, 0.0);
        }
        for (size_t done = 0; done < frames;) {
            size_t n = std::min(kBlock, frames - done);
            if (hasPending_ && !fadeLeft_) {
                Apply();
            }
            Read(in, done * ch, n * ch);
            if (Work(n, ch)) {
                Write(out, done * ch, n * ch, ch);
            } else if (in != out) {
                WriteExact(out, done * ch, n * ch);
            }
            done += n;
        }
    }

    void Run(BYTE* data, size_t frames) { Run(data, data, frames); }

    // Converts without processing (Main power off, or no settings yet).
    void Copy(const BYTE* in, BYTE* out, size_t samples) {
        constexpr size_t kBlock = 4096;
        if (buf_.size() < kBlock) buf_.assign(kBlock, 0.0);
        for (size_t done = 0; done < samples;) {
            size_t n = std::min(kBlock, samples - done);
            Read(in, done, n);
            WriteExact(out, done, n);
            done += n;
        }
    }

   private:
    // True when a state's output is the input, bit for bit.
    bool Dry(const Config& c, bool engine) const {
        return !c.power || (!engine && c.gainL == 1.0 && c.gainR == 1.0 && c.gainC == 1.0 && !c.outLimiter &&
                            ChannelsNeutral(c) && TargetBits(c) >= TypeBits(fmt_.type));
    }

    // Channel conversion: each channel's share of the left and right mix
    // (ITU-R BS.775 fold-down: centre and surrounds at -3 dB, LFE left out).
    void SetupChannels() {
        leftAt_ = rightAt_ = -1;
        int ch = fmt_.channels, c = 0;
        constexpr double k = 0.70710678118654752;
        for (int bit = 0; bit < 32 && c < ch; bit++) {
            DWORD b = 1u << bit;
            if (!(fmt_.mask & b)) continue;
            double l = 0, r = 0;
            if (b == SPEAKER_FRONT_LEFT) {
                l = 1, leftAt_ = c;
            } else if (b == SPEAKER_FRONT_RIGHT) {
                r = 1, rightAt_ = c;
            } else if (b == SPEAKER_LOW_FREQUENCY) {
            } else if (b & (SPEAKER_FRONT_CENTER | SPEAKER_BACK_CENTER | SPEAKER_TOP_CENTER |
                            SPEAKER_TOP_FRONT_CENTER | SPEAKER_TOP_BACK_CENTER)) {
                l = r = k;
            } else if (b & (SPEAKER_BACK_LEFT | SPEAKER_FRONT_LEFT_OF_CENTER | SPEAKER_SIDE_LEFT |
                            SPEAKER_TOP_FRONT_LEFT | SPEAKER_TOP_BACK_LEFT)) {
                l = k;
            } else {
                r = k;
            }
            toL_[c] = l;
            toR_[c] = r;
            c++;
        }
        if (c != ch) {
            leftAt_ = rightAt_ = -1;  // the layout doesn't name every channel: leave it alone
        }
    }

    bool ChannelsNeutral(const Config& c) const {
        int ch = fmt_.channels;
        return c.channelMode == 0 || ch < 2 || leftAt_ < 0 || rightAt_ < 0 || (c.channelMode == 2 && ch == 2);
    }

    // The word length to reduce the output to; 33 = keep float.
    int TargetBits(const Config& c) const {
        int want = c.bitDepth ? c.bitDepth : TypeBits(fmt_.type);
        int bits = std::min(want, TypeBits(out_.type));
        // A float stream carries 32-bit PCM at float precision.
        return out_.type == SampleType::Float32 && bits >= 32 ? 33 : bits;
    }

    void Apply() {
        hasPending_ = false;
        Config c = pending_;
        dsp::EngineParams p = dsp::ParamsFor(c);
        prev_ = cur_;
        prevShares_ = p == curParams_ && c.hq == cur_.hq;
        if (prevShares_) {
            prevEng_.reset();  // the engine is unchanged; only the output side differs
        } else {
            prevEng_ = std::move(eng_);
            if (p.active) {
                eng_ = prevEng_ ? std::make_unique<dsp::Engine>(*prevEng_) : std::make_unique<dsp::Engine>();
                eng_->Setup(p, fmt_.rate, c.hq);
            }
        }
        cur_ = c;
        curParams_ = p;
        fadeLeft_ = fadeLen_;
    }

    // One state's output for frame f, all channels, into o.
    void OutFrame(const Config& cfg, const double* L, const double* R, double other, const double* dry, size_t f,
                  int ch, double* o) const {
        if (!cfg.power) {
            for (int c = 0; c < ch; c++) o[c] = dry[c];
            return;
        }
        for (int c = 0; c < ch; c++) {
            double v = dry[c];
            if (L) {
                v = ch == 1 ? 0.5 * (L[f] + R[f]) : c == 0 ? L[f] : c == 1 ? R[f] : dry[c] * other;
            }
            o[c] = v * (ch < 2 ? cfg.gainC : c == 0 ? cfg.gainL : c == 1 ? cfg.gainR : cfg.gainC);
        }
        if (!ChannelsNeutral(cfg)) {
            double l = 0, r = 0;
            for (int c = 0; c < ch; c++) {
                l += toL_[c] * o[c];
                r += toR_[c] * o[c];
                o[c] = 0;
            }
            if (cfg.channelMode == 1) {
                l = r = 0.5 * (l + r);
            }
            o[leftAt_] = l;
            o[rightAt_] = r;
        }
        if (cfg.outLimiter) {
            for (int c = 0; c < ch; c++) o[c] = dsp::SoftClip(o[c] * 1.0292) / 1.0292;  // ceiling -0.25 dBFS
        }
    }

    static void RunEngine(dsp::Engine& e, const double* buf, size_t n, int ch, double* L, double* R) {
        for (size_t f = 0; f < n; f++) {
            L[f] = buf[f * ch];
            R[f] = buf[f * ch + (ch > 1 ? 1 : 0)];
        }
        e.Process(L, R, n);
    }

    // Returns false when the block is to be left as it is (bit for bit).
    bool Work(size_t n, int ch) {
        bool fading = fadeLeft_ > 0;
        bool fadingIn = fadeInPos_ < fadeInLen_;
        dsp::Engine* prevEng = prevShares_ ? eng_.get() : prevEng_.get();
        if (eng_) {
            RunEngine(*eng_, buf_.data(), n, ch, curL_.data(), curR_.data());
        }
        if (fading && !prevShares_ && prevEng_) {
            RunEngine(*prevEng_, buf_.data(), n, ch, prevL_.data(), prevR_.data());
        }
        if (!fading && !fadingIn && Dry(cur_, eng_ != nullptr)) {
            return false;
        }
        const double *cl = eng_ ? curL_.data() : nullptr, *cr = eng_ ? curR_.data() : nullptr;
        const double *pl = !prevEng ? nullptr : prevShares_ ? curL_.data() : prevL_.data();
        const double *pr = !prevEng ? nullptr : prevShares_ ? curR_.data() : prevR_.data();
        double curOther = eng_ ? eng_->CurrentGain() : 1.0, prevOther = prevEng ? prevEng->CurrentGain() : 1.0;
        double o[kMaxChannels], p[kMaxChannels];
        for (size_t f = 0; f < n; f++) {
            double* frame = &buf_[f * ch];
            OutFrame(cur_, cl, cr, curOther, frame, f, ch, o);
            if (fadeLeft_) {
                double t = (double)(fadeLen_ - --fadeLeft_) / fadeLen_;
                double g = 0.5 - 0.5 * std::cos(dsp::kPi * t);
                OutFrame(prev_, pl, pr, prevOther, frame, f, ch, p);
                for (int c = 0; c < ch; c++) o[c] = p[c] + (o[c] - p[c]) * g;
            }
            if (fadeInPos_ < fadeInLen_) {
                double g = FadeInGain(fadeInPos_++, fadeInLen_);
                for (int c = 0; c < ch; c++) o[c] *= g;
            }
            for (int c = 0; c < ch; c++) frame[c] = o[c];
        }
        if (fading && !fadeLeft_) {
            prevEng_.reset();
        }
        return true;
    }

    // The original's fade-in: linear, sample i of n at (i + 0.5) / n.
    static double FadeInGain(size_t i, size_t n) { return std::min(1.0, (i + 0.5) / n); }

    static double Scale(SampleType t) {
        switch (t) {
            case SampleType::Int16: return 32768.0;
            case SampleType::Int24: return 8388608.0;
            case SampleType::Int32: return 2147483648.0;
            default: return 1.0;
        }
    }

    void Read(const BYTE* data, size_t at, size_t count) {
        double inv = 1.0 / Scale(fmt_.type);
        for (size_t i = 0; i < count; i++) {
            size_t k = at + i;
            double v;
            switch (fmt_.type) {
                case SampleType::Float32: v = ((const float*)data)[k]; break;
                case SampleType::Int16: v = ((const int16_t*)data)[k]; break;
                case SampleType::Int24: {
                    const BYTE* b = data + k * 3;
                    v = (int32_t)((uint32_t)b[0] << 8 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 24) >> 8;
                    break;
                }
                case SampleType::Int32: v = ((const int32_t*)data)[k]; break;
                default: v = 0;
            }
            buf_[i] = v * inv;
        }
    }

    inline double Tpdf() {
        auto next = [this] {
            rng_ ^= rng_ << 13;
            rng_ ^= rng_ >> 17;
            rng_ ^= rng_ << 5;
            return rng_ * (1.0 / 4294967296.0);
        };
        return next() + next() - 1.0;
    }

    void Store(BYTE* data, size_t k, int64_t v) const {
        switch (out_.type) {
            case SampleType::Int16: ((int16_t*)data)[k] = (int16_t)v; break;
            case SampleType::Int24: {
                BYTE* b = data + k * 3;
                b[0] = (BYTE)v;
                b[1] = (BYTE)(v >> 8);
                b[2] = (BYTE)(v >> 16);
                break;
            }
            case SampleType::Int32: ((int32_t*)data)[k] = (int32_t)v; break;
            default: break;
        }
    }

    // Writes unprocessed samples into another format (float holds any
    // 16- or 24-bit sample exactly).
    void WriteExact(BYTE* data, size_t at, size_t count) {
        if (out_.type == SampleType::Float32) {
            for (size_t i = 0; i < count; i++) ((float*)data)[at + i] = (float)buf_[i];
            return;
        }
        double scale = Scale(out_.type);
        for (size_t i = 0; i < count; i++) {
            Store(data, at + i, (int64_t)std::clamp(std::nearbyint(buf_[i] * scale), -scale, scale - 1));
        }
    }

    // Reduces to the target word length (dithered, optionally noise shaped)
    // and stores in the output format.
    void Write(BYTE* data, size_t at, size_t count, int ch) {
        int bits = TargetBits(cur_);
        if (bits > 32) {
            for (size_t i = 0; i < count; i++) ((float*)data)[at + i] = (float)buf_[i];
            return;
        }
        double scale = std::ldexp(1.0, bits - 1), lo = -scale, hi = scale - 1;
        bool toFloat = out_.type == SampleType::Float32;
        double back = toFloat ? 1.0 / scale : 1.0;
        int shift = toFloat ? 0 : TypeBits(out_.type) - bits;
        // In mono every channel gets the same dither, so both sides stay identical.
        bool sameDither = cur_.channelMode == 1 && !ChannelsNeutral(cur_);
        double d = 0;
        for (size_t i = 0; i < count; i++) {
            int c = (int)(i % ch);
            double w = buf_[i] * scale;
            if (cur_.noiseShaping) {
                // Second-order error feedback: noise transfer (1 - z^-1)^2.
                w -= 2 * err_[c][0] - err_[c][1];
            }
            if (cur_.dither && (c == 0 || !sameDither)) d = Tpdf();
            double q = std::clamp(std::nearbyint(w + (cur_.dither ? d : 0.0)), lo, hi);
            if (cur_.noiseShaping) {
                err_[c][1] = err_[c][0];
                err_[c][0] = std::clamp(q - w, -4.0, 4.0);
            }
            if (toFloat) {
                ((float*)data)[at + i] = (float)(q * back);
            } else {
                Store(data, at + i, (int64_t)q * ((int64_t)1 << shift));
            }
        }
    }

    bool started_ = false;
    Format fmt_, out_;
    Config cur_, prev_, pending_;
    bool hasPending_ = false;
    dsp::EngineParams curParams_;
    std::unique_ptr<dsp::Engine> eng_, prevEng_;
    bool prevShares_ = false;
    size_t fadeLen_ = 1920, fadeLeft_ = 0;
    size_t fadeInLen_ = 0, fadeInPos_ = 0;
    std::vector<double> buf_, curL_, curR_, prevL_, prevR_;
    uint32_t rng_ = 0;
    double err_[kMaxChannels][2] = {};
    double toL_[kMaxChannels] = {}, toR_[kMaxChannels] = {};
    int leftAt_ = -1, rightAt_ = -1;
};

// The original's beep, as measured: semitones above A4, a band-limited wave
// of odd harmonics (the fundamental at 1/2.7, harmonic k at 1/k, only those
// below rate / 2.18) starting at its peak, cut after whole half periods, at
// the chosen volume less the engine's 6 dB of headroom.
inline double NoteHz(int note) { return 440.0 * std::pow(2.0, note / 12.0); }

inline std::vector<double> BeepWave(int note, int lengthMs, double gain, uint32_t rate) {
    double f = NoteHz(note);
    double half = rate / (2.0 * f);
    double frames = std::floor(lengthMs * (double)(float)(rate / 1000.0));
    size_t halves = std::max<size_t>(1, (size_t)std::floor(frames / half));
    size_t n = (size_t)std::floor(halves * half + 0.5);
    double peak = 1 / 2.7;
    for (int k = 3; k < 38; k += 2) peak += 1.0 / k;
    double scale = gain * std::pow(10.0, -6.0 / 20) / peak;
    std::vector<double> x(n, 0.0);
    for (int k = 1; k < 38; k += 2) {  // 1, 3, 5 ... 37
        if (k * f >= rate / 2.18) continue;
        double a = (k == 1 ? 1 / 2.7 : 1.0 / k) * scale;
        double w = 2 * dsp::kPi * k * f / rate;
        for (size_t i = 0; i < n; i++) x[i] += a * std::cos(w * i);
    }
    return x;
}

#ifndef MPDSP_OFFLINE

// ---------------------------------------------------------------------------
// Spectrum analyzer (the new Media Player only): the spectrum of the sound
// the mod hands to Windows, as a strip in the player's own XAML (see
// g_embed). Its own thread draws; the audio thread only copies samples into
// a ring.
// ---------------------------------------------------------------------------

namespace spectrum {

struct Settings {
    bool show = false, averaging = true, logScale = true;
    int freqStartHz = 10, freqEndHz = 24000, rangeMaxDb = 0, rangeMinDb = -120;
    int resolutionMs = 125, response = 20, logAmount = 85;
    bool operator==(const Settings&) const = default;
};

namespace detail {

constexpr double kPi = 3.14159265358979323846;
constexpr uint32_t kRingFrames = 1u << 17;  // stereo frames kept (2 MB)
constexpr uint64_t kRingMask = kRingFrames - 1;
constexpr int kMinFftLog2 = 8;   // 256 points
constexpr int kMaxFftLog2 = 15;  // 32768 points (needs slack in the ring)
constexpr int kMaxAverage = 8;   // frames in the Welch average
constexpr UINT kTimerMs = 33;    // about 30 fps
constexpr UINT_PTR kTimerId = 1;
constexpr UINT kMsgSettings = WM_APP + 0x5A1;
constexpr UINT kMsgQuit = WM_APP + 0x5A2;
constexpr double kSilenceSec = 0.5;
constexpr int kStripHeightDip = 120;  // the strip's height in the new Media Player
constexpr wchar_t kClassName[] = L"MediaPlayerDsp.SpectrumAnalyzer";
constexpr wchar_t kTitle[] = L"Frequency curve";

// ------------------------------------------------------------------ ring ---
struct Ring {
    std::atomic<uint64_t> write{0};      // total frames written
    std::atomic<uint64_t> rateSince{0};  // first frame at the current rate
    std::atomic<uint32_t> rate{0};
    double data[kRingFrames * 2];        // interleaved L, R
};

std::atomic<Ring*> g_ring{nullptr};
std::atomic<bool> g_accepting{false};
std::atomic<int> g_pushers{0};

// -------------------------------------------------------------- settings ---
SRWLOCK g_settingsLock = SRWLOCK_INIT;
Settings g_settings;
std::atomic<uint32_t> g_settingsSeq{0};

Settings ReadSettings() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings s = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return s;
}

// --------------------------------------------------------------- control ---
SRWLOCK g_ctlLock = SRWLOCK_INIT;  // Configure / Shutdown only
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
bool g_shutdown = false;
bool g_haveLast = false;
Settings g_last;
std::atomic<HWND> g_hwnd{nullptr};
std::atomic<bool> g_quit{false};

// ----------------------------------------------------------------- utils ---
double NowSec() {
    static const double freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return static_cast<double>(f.QuadPart);
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) / freq;
}

int Scale(int v, UINT dpi) { return MulDiv(v, static_cast<int>(dpi), 96); }

HINSTANCE ModuleInstance() {
    static const char anchor = 0;
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&anchor), &m);
    return m;
}

enum class Host { Other, Wmp, Uwp };

Host GetHost() {
    static const Host host = [] {
        wchar_t path[MAX_PATH];
        DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
        if (!n || n >= MAX_PATH) return Host::Other;
        const wchar_t* name = path;
        for (DWORD i = 0; i < n; ++i)
            if (path[i] == L'\\' || path[i] == L'/') name = path + i + 1;
        if (!_wcsicmp(name, L"wmplayer.exe")) return Host::Wmp;
        if (!_wcsicmp(name, L"Microsoft.Media.Player.exe")) return Host::Uwp;
        return Host::Other;
    }();
    return host;
}

// The curve is the new Media Player's only. The shell keeps every top-level
// window of the player's process hidden (cloaked, DWM_CLOAKED_SHELL), so the
// analyzer's window is never shown: it draws, each frame is copied to g_embed
// and the UI thread (ui::StripTick) shows it in a strip inside the player.
struct EmbedFrame {
    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<uint32_t> px;  // BGRA, opaque
    int w = 0, h = 0;
    uint64_t seq = 0;
};
EmbedFrame g_embed;
std::atomic<int> g_embedW{0}, g_embedH{0};  // pixels the strip shows (0: not on screen)
std::atomic<int> g_embedDpi{96};
// The player's theme, set by the UI thread: 0 not known yet, 1 dark, 2 light;
// and its accent colours (0xRRGGBB): the plain one and the one for text and
// lines on the theme's background.
std::atomic<int> g_embedTheme{0};
std::atomic<uint32_t> g_embedAccent{0x0078D7}, g_embedAccentText{0x99EBFF};

bool Embedded() { return GetHost() == Host::Uwp; }

Settings Sanitize(Settings s) {
    s.freqStartHz = std::clamp(s.freqStartHz, 0, 1000000);
    s.freqEndHz = std::clamp(s.freqEndHz, 0, 1000000);
    if (s.freqEndHz < s.freqStartHz) std::swap(s.freqStartHz, s.freqEndHz);
    if (s.freqEndHz - s.freqStartHz < 10) s.freqEndHz = s.freqStartHz + 10;
    s.rangeMinDb = std::clamp(s.rangeMinDb, -380, 100);
    s.rangeMaxDb = std::clamp(s.rangeMaxDb, -380, 100);
    if (s.rangeMaxDb < s.rangeMinDb) std::swap(s.rangeMinDb, s.rangeMaxDb);
    if (s.rangeMaxDb - s.rangeMinDb < 6) s.rangeMinDb = s.rangeMaxDb - 6;
    s.resolutionMs = std::clamp(s.resolutionMs, 1, 10000);
    s.response = std::clamp(s.response, 1, 100);
    s.logAmount = std::clamp(s.logAmount, 0, 100);
    return s;
}

// ------------------------------------------------------------------- FFT ---
struct Fft {
    int n = 0;
    std::vector<double> cosT, sinT;  // n/2 twiddles, exp(-2 pi i k / n)
    std::vector<uint32_t> rev;

    void Init(int size) {
        n = size;
        int bits = 0;
        while ((1 << bits) < n) ++bits;
        rev.resize(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i) {
            uint32_t r = 0;
            for (int b = 0; b < bits; ++b)
                if (i & (1 << b)) r |= 1u << (bits - 1 - b);
            rev[static_cast<size_t>(i)] = r;
        }
        cosT.resize(static_cast<size_t>(n / 2));
        sinT.resize(static_cast<size_t>(n / 2));
        for (int i = 0; i < n / 2; ++i) {
            double a = -2.0 * kPi * i / n;
            cosT[static_cast<size_t>(i)] = std::cos(a);
            sinT[static_cast<size_t>(i)] = std::sin(a);
        }
    }

    // In place; the input must already be in bit-reversed order.
    void Run(double* re, double* im) const {
        for (int len = 2; len <= n; len <<= 1) {
            const int half = len >> 1, step = n / len;
            for (int i = 0; i < n; i += len) {
                for (int j = 0; j < half; ++j) {
                    const double wr = cosT[static_cast<size_t>(j * step)];
                    const double wi = sinT[static_cast<size_t>(j * step)];
                    const int a = i + j, b = a + half;
                    const double xr = re[b] * wr - im[b] * wi;
                    const double xi = re[b] * wi + im[b] * wr;
                    re[b] = re[a] - xr;
                    im[b] = im[a] - xi;
                    re[a] += xr;
                    im[a] += xi;
                }
            }
        }
    }
};

int PickFftSize(uint32_t rate, int ms) {
    double samples = std::max(1.0, rate * (ms / 1000.0));
    int e = static_cast<int>(std::lround(std::log2(samples)));
    return 1 << std::clamp(e, kMinFftLog2, kMaxFftLog2);
}

struct Analyzer {
    int n = 0;
    uint32_t rate = 0;
    Fft fft;
    std::vector<double> win, re, im, db;
    std::vector<double> hist;  // histK slots of n/2+1 powers
    int histK = 0, histCount = 0, histPos = 0;

    void Init(int size, uint32_t r) {
        n = size;
        rate = r;
        fft.Init(n);
        win.resize(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i)  // periodic Hann, sum = n/2
            win[static_cast<size_t>(i)] = 0.5 - 0.5 * std::cos(2.0 * kPi * i / n);
        re.assign(static_cast<size_t>(n), 0.0);
        im.assign(static_cast<size_t>(n), 0.0);
        db.assign(static_cast<size_t>(n / 2 + 1), -400.0);
        histK = 0;
        ResetHistory(1);
    }

    void ResetHistory(int k) {
        histK = k;
        histCount = 0;
        histPos = 0;
        hist.assign(static_cast<size_t>(k) * static_cast<size_t>(n / 2 + 1), 0.0);
    }

    // Analyses the newest n frames before write position w. False when the
    // producer overwrote them while they were read (practically never).
    bool Compute(Ring* ring, uint64_t w, uint64_t since) {
        const int64_t first = static_cast<int64_t>(w) - n;
        for (int i = 0; i < n; ++i) {
            const int64_t p = first + i;
            double l = 0.0, r = 0.0;
            if (p >= 0 && static_cast<uint64_t>(p) >= since) {
                const size_t idx = static_cast<size_t>(static_cast<uint64_t>(p) & kRingMask) * 2;
                l = ring->data[idx];
                r = ring->data[idx + 1];
                if (!std::isfinite(l)) l = 0.0;
                if (!std::isfinite(r)) r = 0.0;
            }
            const size_t j = fft.rev[static_cast<size_t>(i)];
            const double wv = win[static_cast<size_t>(i)];
            re[j] = l * wv;
            im[j] = r * wv;
        }
        const uint64_t start = first > 0 ? static_cast<uint64_t>(first) : 0;
        if (ring->write.load(std::memory_order_acquire) > start + kRingFrames) return false;

        fft.Run(re.data(), im.data());

        // X = FFT(l + i r): |L_k|^2 + |R_k|^2 = (|X_k|^2 + |X_{n-k}|^2) / 2.
        // Mean channel power, scaled so a full-scale sine peaks at 0 dBFS
        // (Hann coherent gain: amplitude = |L_k| * 4 / n).
        const int h = n / 2;
        const double norm = 16.0 / (static_cast<double>(n) * n);
        double* slot = hist.data() + static_cast<size_t>(histPos) * static_cast<size_t>(h + 1);
        slot[0] = (re[0] * re[0] + im[0] * im[0]) * 0.5 * norm * 0.25;
        slot[h] = (re[static_cast<size_t>(h)] * re[static_cast<size_t>(h)] +
                   im[static_cast<size_t>(h)] * im[static_cast<size_t>(h)]) * 0.5 * norm * 0.25;
        for (int k = 1; k < h; ++k) {
            const size_t a = static_cast<size_t>(k), b = static_cast<size_t>(n - k);
            slot[k] = (re[a] * re[a] + im[a] * im[a] + re[b] * re[b] + im[b] * im[b]) * 0.25 * norm;
        }
        histPos = (histPos + 1) % histK;
        if (histCount < histK) ++histCount;

        // Welch: mean of the overlapped frames' powers (unfilled slots are 0).
        const double inv = 1.0 / histCount;
        const size_t stride = static_cast<size_t>(h + 1);
        for (int k = 0; k <= h; ++k) {
            double sum = 0.0;
            for (int s = 0; s < histK; ++s) sum += hist[static_cast<size_t>(s) * stride + static_cast<size_t>(k)];
            db[static_cast<size_t>(k)] = 10.0 * std::log10(std::max(sum * inv, 1e-40));
        }
        return true;
    }
};

// ------------------------------------------------------------------ axis ---
// Position u in [0, 1] = (1 - a) * linear(f) + a * log(f): a monotonic blend.
struct Axis {
    double fs = 10, fe = 24000, a = 0.85, lfs = 10, lfe = 24000, logSpan = 1;

    void Set(const Settings& s) {
        fs = s.freqStartHz;
        fe = s.freqEndHz;
        a = s.logScale ? s.logAmount / 100.0 : 0.0;
        lfs = std::max(fs, 1.0);
        lfe = std::max(fe, lfs * 1.001);
        logSpan = std::log(lfe / lfs);
    }
    double U(double f) const {
        const double ul = (f - fs) / (fe - fs);
        const double ug = f <= lfs ? 0.0 : std::log(f / lfs) / logSpan;
        return (1.0 - a) * ul + a * ug;
    }
    double F(double u) const {
        if (a <= 0.0) return fs + u * (fe - fs);
        if (a >= 1.0 && fs >= 1.0) return lfs * std::exp(u * logSpan);
        double lo = fs, hi = fe;
        for (int i = 0; i < 48; ++i) {
            const double mid = 0.5 * (lo + hi);
            (U(mid) < u ? lo : hi) = mid;
        }
        return 0.5 * (lo + hi);
    }
};

struct Column {
    double bc;   // centre bin (fractional)
    int k0, k1;  // bins spanned (k1 < k0: interpolate at bc instead)
};

// ------------------------------------------------------------------ view ---
struct Rgb {
    int r, g, b;
};

// The strip's colours. It is see-through: drawn twice, over black and over
// white, and Publish works out each pixel's alpha from the two, so the
// player's own background (and its Mica tint) shows through. Its grid and
// labels follow the player's theme and its curve the Windows accent colour.
struct Palette {
    Rgb plotTint{255, 255, 255};  // the plot area, laid over the background
    double plotTintAlpha = 0;
    Rgb label{}, grid{};
    Rgb fillTop{}, fillBottom{}, glow{}, line{};
};

inline Rgb FromHex(uint32_t c) {
    return {static_cast<int>(c >> 16 & 255), static_cast<int>(c >> 8 & 255), static_cast<int>(c & 255)};
}

Palette StripPalette(bool dark, uint32_t accent, uint32_t accentText) {
    Palette p;
    p.plotTint = {255, 255, 255};
    p.plotTintAlpha = dark ? 0.05 : 0.5;  // like a card: a little lighter than the page
    p.label = dark ? Rgb{150, 150, 150} : Rgb{110, 110, 110};
    p.grid = dark ? Rgb{255, 255, 255} : Rgb{0, 0, 0};
    p.fillTop = p.fillBottom = p.glow = FromHex(accent);
    p.line = FromHex(accentText);
    return p;
}

inline uint32_t Pack(Rgb c) {
    return static_cast<uint32_t>(c.r) << 16 | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b);
}
inline Rgb Mix(Rgb a, Rgb b, double t) {
    return {a.r + static_cast<int>(std::lround((b.r - a.r) * t)),
            a.g + static_cast<int>(std::lround((b.g - a.g) * t)),
            a.b + static_cast<int>(std::lround((b.b - a.b) * t))};
}
inline void Blend(uint32_t& p, Rgb c, int a256) {
    int pr = (p >> 16) & 255, pg = (p >> 8) & 255, pb = p & 255;
    pr += ((c.r - pr) * a256) / 256;
    pg += ((c.g - pg) * a256) / 256;
    pb += ((c.b - pb) * a256) / 256;
    p = static_cast<uint32_t>(pr) << 16 | static_cast<uint32_t>(pg) << 8 | static_cast<uint32_t>(pb);
}

struct View {
    HWND hwnd = nullptr;
    bool dirty = false;  // settings changed: draw the next tick
    Settings s;
    uint32_t settingsSeq = 0;
    UINT dpi = 96;

    // back buffer
    HDC memDC = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBmp = nullptr;
    uint32_t* bits = nullptr;
    int bw = 0, bh = 0;
    HFONT font = nullptr;
    UINT fontDpi = 0;
    int textH = 12;
    std::vector<uint32_t> base;  // background, grid and labels, over black
    std::vector<uint32_t> baseWhite, frameBlack;  // the white pass, the black frame
    bool baseValid = false;
    Palette pal;
    uint64_t palKey = 0;  // the theme and accent the strip's palette came from
    int px0 = 0, px1 = 1, py0 = 0, py1 = 1;  // plot area

    // analysis
    Analyzer an;
    Axis axis;
    std::vector<Column> cols;
    std::vector<double> target, disp, ycol;
    bool mapValid = false;
    double lastTick = 0, lastAdvance = -1e9;
    uint64_t lastWrite = 0, lastAnalyzed = ~0ull;
    bool lastFrameVisible = true;
};

void FreeGdi(View* v) {
    if (v->memDC) {
        if (v->oldBmp) SelectObject(v->memDC, v->oldBmp);
        DeleteDC(v->memDC);
    }
    if (v->dib) DeleteObject(v->dib);
    if (v->font) DeleteObject(v->font);
    v->memDC = nullptr;
    v->dib = nullptr;
    v->oldBmp = nullptr;
    v->bits = nullptr;
    v->font = nullptr;
    v->bw = v->bh = 0;
}

// ---------------------------------------------------------------- layout ---
void EnsureFont(View* v) {
    if (v->font && v->fontDpi == v->dpi) return;
    if (v->font) DeleteObject(v->font);
    // Grayscale anti-aliasing: ClearType fringes on the dark background and
    // has the wrong subpixel order on rotated (portrait) monitors.
    v->font = CreateFontW(-Scale(11, v->dpi), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                          DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    v->fontDpi = v->dpi;
    v->baseValid = false;
}

void Layout(View* v) {
    EnsureFont(v);
    int labelW = Scale(26, v->dpi);
    if (v->memDC && v->font) {
        HGDIOBJ old = SelectObject(v->memDC, v->font);
        TEXTMETRICW tm{};
        GetTextMetricsW(v->memDC, &tm);
        v->textH = tm.tmHeight;
        SIZE sz{};
        if (GetTextExtentPoint32W(v->memDC, L"\u2212120", 4, &sz)) labelW = sz.cx;
        SelectObject(v->memDC, old);
    }
    const UINT d = v->dpi;
    v->px0 = labelW + Scale(10, d);
    v->px1 = v->bw - Scale(10, d);
    v->py0 = std::max(Scale(8, d), v->textH / 2 + 2);
    v->py1 = v->bh - (v->textH + Scale(6, d));
    if (v->px1 < v->px0 + 8) v->px1 = std::min(v->bw, v->px0 + 8);
    if (v->py1 < v->py0 + 8) v->py1 = std::min(v->bh, v->py0 + 8);
    v->baseValid = false;
    v->mapValid = false;
}

void Resize(View* v) {
    if (!v->hwnd) return;
    RECT rc{};
    GetClientRect(v->hwnd, &rc);
    const int w = std::max(1, static_cast<int>(rc.right)), h = std::max(1, static_cast<int>(rc.bottom));
    v->dpi = static_cast<UINT>(g_embedDpi.load());
    if (!v->memDC) v->memDC = CreateCompatibleDC(nullptr);
    if (!v->memDC) return;
    if (w != v->bw || h != v->bh || !v->dib) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;  // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(v->memDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib) return;
        HGDIOBJ prev = SelectObject(v->memDC, dib);
        if (!v->oldBmp) v->oldBmp = prev;
        if (v->dib) DeleteObject(v->dib);
        v->dib = dib;
        v->bits = static_cast<uint32_t*>(bits);
        v->bw = w;
        v->bh = h;
    }
    Layout(v);
}

// Keeps the analyzer in step with the stream rate and the resolution setting.
void UpdateAnalyzer(View* v, uint32_t rate) {
    const uint32_t r = rate ? rate : (v->an.rate ? v->an.rate : 48000);
    const int n = PickFftSize(r, v->s.resolutionMs);
    if (n != v->an.n || r != v->an.rate) {
        v->an.Init(n, r);
        v->mapValid = false;
        v->lastAnalyzed = ~0ull;
    }
    const double hop = r * (kTimerMs / 1000.0);
    const int k = v->s.averaging ? std::clamp(static_cast<int>(std::lround(n / hop)), 2, kMaxAverage) : 1;
    if (k != v->an.histK) v->an.ResetHistory(k);
}

void EnsureMapping(View* v) {
    const int ncols = std::max(0, v->px1 - v->px0);
    if (v->mapValid && static_cast<int>(v->cols.size()) == ncols) return;
    v->axis.Set(v->s);
    const double binsPerHz = static_cast<double>(v->an.n) / v->an.rate;
    const int h = v->an.n / 2;
    v->cols.resize(static_cast<size_t>(ncols));
    double fPrev = v->axis.F(0.0);
    for (int c = 0; c < ncols; ++c) {
        const double fNext = v->axis.F((c + 1.0) / ncols);
        const double fMid = v->axis.F((c + 0.5) / ncols);
        Column& col = v->cols[static_cast<size_t>(c)];
        const double bLo = fPrev * binsPerHz, bHi = fNext * binsPerHz;
        col.bc = fMid * binsPerHz;
        col.k0 = 1;
        col.k1 = 0;
        if (bHi - bLo >= 1.0) {  // several bins per pixel: keep the peak
            col.k0 = static_cast<int>(std::ceil(bLo));
            col.k1 = std::min(static_cast<int>(std::floor(bHi)), h);
        }
        fPrev = fNext;
    }
    // Keep the current curve across resizes (nearest-neighbour resample).
    const double floorDb = v->s.rangeMinDb - 30.0;
    if (static_cast<int>(v->disp.size()) != ncols) {
        std::vector<double> nd(static_cast<size_t>(ncols), floorDb);
        if (!v->disp.empty())
            for (int c = 0; c < ncols; ++c)
                nd[static_cast<size_t>(c)] = v->disp[static_cast<size_t>(c) * v->disp.size() / static_cast<size_t>(ncols)];
        v->disp.swap(nd);
    }
    v->target.assign(static_cast<size_t>(ncols), floorDb);
    v->mapValid = true;
    v->lastAnalyzed = ~0ull;  // refresh the targets with the new mapping
}

void MapTargets(View* v) {
    const std::vector<double>& db = v->an.db;
    const int h = v->an.n / 2;
    for (size_t c = 0; c < v->cols.size(); ++c) {
        const Column& col = v->cols[c];
        double val = -400.0;
        if (col.k1 >= col.k0) {
            for (int k = col.k0; k <= col.k1; ++k) val = std::max(val, db[static_cast<size_t>(k)]);
        } else if (col.bc <= h) {
            // Catmull-Rom in dB, clamped to its two neighbours (no overshoot).
            const int k = static_cast<int>(std::floor(col.bc));
            const double t = col.bc - k;
            auto at = [&](int i) { return db[static_cast<size_t>(std::clamp(i, 0, h))]; };
            const double p0 = at(k - 1), p1 = at(k), p2 = at(k + 1), p3 = at(k + 2);
            const double t2 = t * t, t3 = t2 * t;
            val = 0.5 * (2 * p1 + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 +
                         (-p0 + 3 * p1 - 3 * p2 + p3) * t3);
            val = std::clamp(val, std::min(p1, p2), std::max(p1, p2));
        }
        v->target[c] = val;
    }
}

// -------------------------------------------------------------- analysis ---
// Returns true when the frame needs drawing.
bool Analyze(View* v, double now, double dt) {
    Ring* ring = g_ring.load(std::memory_order_acquire);
    const uint32_t rate = ring ? ring->rate.load(std::memory_order_acquire) : 0;
    const uint64_t w = ring ? ring->write.load(std::memory_order_acquire) : 0;
    if (w != v->lastWrite) {
        v->lastWrite = w;
        v->lastAdvance = now;
    }
    const bool live = ring && rate && (now - v->lastAdvance) < kSilenceSec;
    UpdateAnalyzer(v, live ? rate : 0);
    EnsureMapping(v);

    const double floorDb = v->s.rangeMinDb - 30.0;
    if (live) {
        if (w != v->lastAnalyzed) {
            const uint64_t since = ring->rateSince.load(std::memory_order_relaxed);
            if (v->an.Compute(ring, w, since)) {
                v->lastAnalyzed = w;
                MapTargets(v);
            }
        }
    } else if (v->an.histCount) {
        v->an.ResetHistory(v->an.histK);  // start fresh when audio resumes
        v->lastAnalyzed = ~0ull;
        std::fill(v->target.begin(), v->target.end(), floorDb);
    } else {
        std::fill(v->target.begin(), v->target.end(), floorDb);
    }

    // Display smoothing in dB: rises 3x faster than it falls.
    const double a = std::clamp(v->s.response / 100.0, 0.01, 1.0);
    const double fall = a >= 1.0 ? 1.0 : 1.0 - std::pow(1.0 - a, dt * 30.0);
    const double rise = a >= 1.0 ? 1.0 : 1.0 - std::pow(1.0 - a, dt * 90.0);
    const double visibleFloor = v->s.rangeMinDb - 0.25;
    const double hi = v->s.rangeMaxDb + 30.0;
    bool visible = false;
    for (size_t c = 0; c < v->disp.size(); ++c) {
        const double t = v->target[c];
        double d = v->disp[c];
        d += (t > d ? rise : fall) * (t - d);
        d = std::clamp(d, floorDb, hi);
        v->disp[c] = d;
        if (d > visibleFloor) visible = true;
    }
    const bool draw = visible || v->lastFrameVisible;
    v->lastFrameVisible = visible;
    return draw;
}

// --------------------------------------------------------------- drawing ---
void HLine(View* v, int x0, int x1, int y, double alpha) {
    if (y < 0 || y >= v->bh) return;
    const int a = static_cast<int>(alpha * 256);
    uint32_t* row = v->bits + static_cast<size_t>(y) * static_cast<size_t>(v->bw);
    for (int x = std::max(0, x0); x < std::min(v->bw, x1); ++x) Blend(row[x], v->pal.grid, a);
}

void VLine(View* v, int x, int y0, int y1, double alpha) {
    if (x < 0 || x >= v->bw) return;
    const int a = static_cast<int>(alpha * 256);
    for (int y = std::max(0, y0); y < std::min(v->bh, y1); ++y)
        Blend(v->bits[static_cast<size_t>(y) * static_cast<size_t>(v->bw) + static_cast<size_t>(x)], v->pal.grid, a);
}

double DbToY(const View* v, double db) {
    const double range = v->s.rangeMaxDb - v->s.rangeMinDb;
    return v->py0 + (v->s.rangeMaxDb - db) / range * (v->py1 - v->py0);
}

void FormatHz(double f, wchar_t* out, size_t cap) {
    if (f < 1000.0) {
        swprintf(out, cap, L"%d", static_cast<int>(std::lround(f)));
    } else {
        const double k = f / 1000.0;
        if (std::fabs(k - std::round(k)) < 1e-6) swprintf(out, cap, L"%dk", static_cast<int>(std::lround(k)));
        else swprintf(out, cap, L"%.1fk", k);
    }
}

// Background, grid and labels into `out`, over `bg`.
void BuildBaseOver(View* v, Rgb bg, std::vector<uint32_t>& out) {
    const int W = v->bw, H = v->bh;
    uint32_t* px = v->bits;
    GdiFlush();
    std::fill(px, px + static_cast<size_t>(W) * H, Pack(bg));
    const int x0 = v->px0, x1 = v->px1, y0 = v->py0, y1 = v->py1;
    const Palette& pal = v->pal;
    for (int y = y0; y < y1; ++y) {
        uint32_t* row = px + static_cast<size_t>(y) * W;
        const int a = static_cast<int>(pal.plotTintAlpha * 256);
        for (int x = x0; x < x1; ++x) Blend(row[x], pal.plotTint, a);
    }

    HDC dc = v->memDC;
    HGDIOBJ oldFont = SelectObject(dc, v->font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(pal.label.r, pal.label.g, pal.label.b));
    const UINT d = v->dpi;
    const int th = v->textH;
    wchar_t buf[32];

    // dB grid: the smallest step that keeps the lines apart.
    struct Label {
        int x, y;
        UINT align;
        wchar_t text[16];
    };
    std::vector<Label> labels;
    {
        const double range = v->s.rangeMaxDb - v->s.rangeMinDb;
        const double pxPerDb = (y1 - y0) / range;
        const double minGap = std::max<double>(Scale(22, d), th * 1.6);
        static const int steps[] = {1, 2, 3, 5, 10, 20, 30, 40, 50, 60, 80, 100, 150, 200};
        int step = steps[std::size(steps) - 1];
        for (int s : steps)
            if (s * pxPerDb >= minGap) {
                step = s;
                break;
            }
        const int top = static_cast<int>(std::floor(v->s.rangeMaxDb / static_cast<double>(step))) * step;
        for (int db = top; db >= v->s.rangeMinDb; db -= step) {
            const int y = std::clamp(static_cast<int>(std::lround(DbToY(v, db))), y0, y1 - 1);
            HLine(v, x0, x1, y, db == top ? 0.075 : 0.06);
            if (y - th / 2 < 0 || y + th - th / 2 > H) continue;
            Label l{x0 - Scale(6, d), y - th / 2, TA_RIGHT | TA_TOP, {}};
            if (db < 0) swprintf(l.text, 16, L"\u2212%d", -db);
            else swprintf(l.text, 16, L"%d", db);
            labels.push_back(l);
        }
    }

    // Frequency grid: decades with 2x and 5x on a log-like axis, nice steps
    // on a (nearly) linear one. Labels by priority, none overlapping.
    {
        const Axis& ax = v->axis;
        const int pw = x1 - x0;
        struct Tick {
            double f;
            int prio;  // 0 decade, 1 five, 2 two, 3 minor (unlabelled)
            int x;
            bool labelled;
        };
        std::vector<Tick> ticks;
        if (ax.a >= 0.3) {
            for (double dec = 1.0; dec <= 1e6; dec *= 10.0)
                for (int k = 1; k <= 9; ++k) {
                    const double f = k * dec;
                    if (f < ax.fs - 1e-9 || f > ax.fe + 1e-9 || f < ax.lfs * 0.999) continue;
                    ticks.push_back({f, k == 1 ? 0 : k == 5 ? 1 : k == 2 ? 2 : 3, 0, false});
                }
        } else {
            const double raw = (ax.fe - ax.fs) * Scale(64, d) / std::max(1, pw);
            double mag = std::pow(10.0, std::floor(std::log10(std::max(raw, 1e-9))));
            double step = mag;
            for (double m : {1.0, 2.0, 5.0, 10.0})
                if (m * mag >= raw) {
                    step = m * mag;
                    break;
                }
            for (double f = std::ceil(ax.fs / step) * step; f <= ax.fe + 1e-9; f += step)
                ticks.push_back({f, 0, 0, false});
        }
        for (Tick& t : ticks) t.x = x0 + static_cast<int>(std::lround(ax.U(t.f) * (pw - 1)));

        std::vector<std::pair<int, int>> used;  // placed label spans
        const int gap = Scale(8, d);
        for (int prio = 0; prio <= 2; ++prio)
            for (Tick& t : ticks) {
                if (t.prio != prio) continue;
                FormatHz(t.f, buf, 32);
                SIZE sz{};
                GetTextExtentPoint32W(dc, buf, static_cast<int>(wcslen(buf)), &sz);
                const int l = t.x - sz.cx / 2, r = l + sz.cx;
                if (l < 0 || r > W) continue;
                bool clash = false;
                for (auto& u : used)
                    if (l < u.second + gap && r + gap > u.first) clash = true;
                if (clash) continue;
                used.push_back({l, r});
                t.labelled = true;
                Label lab{t.x, y1 + Scale(3, d), TA_CENTER | TA_TOP, {}};
                wcsncpy(lab.text, buf, 15);
                lab.text[15] = 0;
                labels.push_back(lab);
            }
        int lastMinor = -1000;
        for (const Tick& t : ticks) {
            if (t.x <= x0 || t.x >= x1) continue;
            if (t.labelled || t.prio < 3) {
                VLine(v, t.x, y0, y1, t.labelled ? 0.085 : 0.05);
            } else if (t.x - lastMinor >= Scale(4, d)) {
                VLine(v, t.x, y0, y1, 0.03);
                lastMinor = t.x;
            }
        }
    }

    GdiFlush();
    for (const Label& l : labels) {
        SetTextAlign(dc, l.align);
        TextOutW(dc, l.x, l.y, l.text, static_cast<int>(wcslen(l.text)));
    }
    SelectObject(dc, oldFont);
    GdiFlush();
    out.assign(px, px + static_cast<size_t>(W) * H);
}

void BuildBase(View* v) {
    BuildBaseOver(v, {0, 0, 0}, v->base);
    BuildBaseOver(v, {255, 255, 255}, v->baseWhite);
    v->baseValid = true;
}

void DrawCurve(View* v) {
    const int W = v->bw;
    uint32_t* px = v->bits;
    const int x0 = v->px0, y0 = v->py0, y1 = v->py1;
    const int ncols = static_cast<int>(v->disp.size());
    if (ncols <= 0 || y1 - y0 < 2) return;
    v->ycol.resize(static_cast<size_t>(ncols));
    for (int i = 0; i < ncols; ++i)
        v->ycol[static_cast<size_t>(i)] = std::clamp(DbToY(v, v->disp[static_cast<size_t>(i)]),
                                                     static_cast<double>(y0), static_cast<double>(y1));
    const double* yc = v->ycol.data();

    // Fill, row by row: gradient by height, anti-aliased top edge.
    for (int y = y0; y < y1; ++y) {
        const double t = (y + 0.5 - y0) / (y1 - y0);
        const Rgb c = Mix(v->pal.fillTop, v->pal.fillBottom, t);
        const int a = static_cast<int>((0.42 + (0.06 - 0.42) * t) * 256);
        uint32_t* row = px + static_cast<size_t>(y) * W + x0;
        for (int i = 0; i < ncols; ++i) {
            const double cy = yc[i];
            if (cy >= y + 1) continue;
            if (cy <= y) Blend(row[i], c, a);
            else Blend(row[i], c, static_cast<int>(a * (y + 1 - cy)));
        }
    }

    // Glow and line, column by column (vertical box filter = anti-aliasing).
    const double sc = v->dpi / 96.0;
    const double hw = 0.75 * sc, gw = 4.0 * sc, fadePx = 3.0 * sc;
    for (int i = 0; i < ncols; ++i) {
        const double c = yc[i], l = yc[std::max(i - 1, 0)], r = yc[std::min(i + 1, ncols - 1)];
        const double m0 = 0.5 * (c + l), m1 = 0.5 * (c + r);
        const double lo = std::min({c, m0, m1}), hi = std::max({c, m0, m1});
        const double fade = std::clamp((y1 - c) / fadePx, 0.0, 1.0);
        if (fade <= 0.0) continue;
        uint32_t* col = px + x0 + i;
        for (int y = std::max(y0, static_cast<int>(std::floor(lo - gw)));
             y < std::min(y1, static_cast<int>(std::ceil(hi + gw))); ++y) {
            const double ym = y + 0.5;
            const double dist = ym < lo ? lo - ym : ym > hi ? ym - hi : 0.0;
            const double g = 1.0 - dist / gw;
            if (g > 0) Blend(col[static_cast<size_t>(y) * W], v->pal.glow, static_cast<int>(256 * 0.14 * g * g * fade));
        }
        const double t0 = lo - hw, t1 = hi + hw;
        for (int y = std::max(y0, static_cast<int>(std::floor(t0)));
             y < std::min(y1, static_cast<int>(std::ceil(t1))); ++y) {
            const double cov = std::min(1.0, std::min(y + 1.0, t1) - std::max(static_cast<double>(y), t0));
            if (cov > 0) Blend(col[static_cast<size_t>(y) * W], v->pal.line, static_cast<int>(256 * cov * fade));
        }
    }
}

void Render(View* v) {
    if (!v->hwnd || !v->bits) return;
    Ring* ring = g_ring.load(std::memory_order_acquire);
    if (!v->an.n) UpdateAnalyzer(v, ring ? ring->rate.load(std::memory_order_relaxed) : 0);
    EnsureMapping(v);
    if (!v->baseValid) BuildBase(v);
    GdiFlush();
    std::memcpy(v->bits, v->base.data(), v->base.size() * sizeof(uint32_t));
    DrawCurve(v);
    if (v->baseWhite.size() == v->base.size()) {
        v->frameBlack.assign(v->bits, v->bits + v->base.size());
        std::memcpy(v->bits, v->baseWhite.data(), v->baseWhite.size() * sizeof(uint32_t));
        DrawCurve(v);
    }
}

// ---------------------------------------------------------------- window ---
void ApplySettings(View* v) {
    v->settingsSeq = g_settingsSeq.load();
    const Settings s = ReadSettings();
    const Settings& o = v->s;
    const bool axis = s.freqStartHz != o.freqStartHz || s.freqEndHz != o.freqEndHz ||
                      s.rangeMaxDb != o.rangeMaxDb || s.rangeMinDb != o.rangeMinDb ||
                      s.logScale != o.logScale || s.logAmount != o.logAmount;
    v->s = s;
    if (axis) {
        v->mapValid = false;
        v->baseValid = false;
        v->lastFrameVisible = true;
    }
    v->dirty = true;  // also when paused: the strip shows the change at once
}

// Copies the frame for the UI thread, as premultiplied BGRA. See-through:
// a pixel drawn over black is its colour times its alpha, and over white
// it is that plus 255 times (1 - alpha).
void Publish(View* v) {
    if (!v->bits || v->bw <= 0 || v->bh <= 0) return;
    GdiFlush();
    const size_t n = static_cast<size_t>(v->bw) * static_cast<size_t>(v->bh);
    if (v->frameBlack.size() != n) return;
    AcquireSRWLockExclusive(&g_embed.lock);
    bool ok = true;
    try {
        g_embed.px.resize(n);
    } catch (...) {
        ok = false;
    }
    if (ok) {
        uint32_t* d = g_embed.px.data();
        const uint32_t* k = v->frameBlack.data();
        for (size_t i = 0; i < n; i++) {
            const uint32_t b = k[i], w = v->bits[i];
            const int br = b >> 16 & 255, bg = b >> 8 & 255, bb = b & 255;
            const int gap = (static_cast<int>(w >> 16 & 255) - br) + (static_cast<int>(w >> 8 & 255) - bg) +
                            (static_cast<int>(w & 255) - bb);
            const int a = std::clamp(255 - gap / 3, 0, 255);
            d[i] = static_cast<uint32_t>(a) << 24 | static_cast<uint32_t>(std::min(br, a)) << 16 |
                   static_cast<uint32_t>(std::min(bg, a)) << 8 | static_cast<uint32_t>(std::min(bb, a));
        }
        g_embed.w = v->bw;
        g_embed.h = v->bh;
        g_embed.seq++;
    }
    ReleaseSRWLockExclusive(&g_embed.lock);
}

// The new Media Player: draws at the strip's size while it is on screen.
void TickEmbedded(View* v, double now, double dt) {
    const int w = g_embedW.load(), h = g_embedH.load();
    if (w <= 0 || h <= 0) return;  // the strip isn't showing: no work
    bool force = v->dirty;
    v->dirty = false;
    const int theme = g_embedTheme.load();
    const uint32_t accent = g_embedAccent.load(), accentText = g_embedAccentText.load();
    const uint64_t key = (static_cast<uint64_t>(theme) + 1) << 48 ^ static_cast<uint64_t>(accent) << 24 ^ accentText;
    if (key != v->palKey) {
        v->palKey = key;
        v->pal = StripPalette(theme != 2, accent, accentText);
        v->baseValid = false;
        force = true;
    }
    const UINT dpi = static_cast<UINT>(g_embedDpi.load());
    if (dpi != v->dpi) {
        v->dpi = dpi;
        v->baseValid = false;
        v->mapValid = false;
        Layout(v);
        force = true;
    }
    if (w != v->bw || h != v->bh) {
        SetWindowPos(v->hwnd, nullptr, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        Resize(v);
        force = true;
    }
    const bool fresh = Analyze(v, now, dt);
    if (fresh || force) {
        Render(v);
        Publish(v);
    }
}

void OnTick(View* v) {
    if (g_quit.load()) {
        DestroyWindow(v->hwnd);
        return;
    }
    if (g_settingsSeq.load() != v->settingsSeq) ApplySettings(v);
    const double now = NowSec();
    const double dt = std::clamp(now - v->lastTick, 0.0, 0.25);
    v->lastTick = now;
    TickEmbedded(v, now, dt);
}

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    View* v = reinterpret_cast<View*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCREATE:
            SetWindowLongPtrW(h, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams));
            break;
        case WM_CREATE:
            SetTimer(h, kTimerId, kTimerMs, nullptr);
            return 0;
        case WM_TIMER:
            if (v && v->hwnd == h && wp == kTimerId) OnTick(v);
            return 0;
        case kMsgSettings:
            if (v && v->hwnd == h) ApplySettings(v);
            return 0;
        case kMsgQuit:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY: {
            KillTimer(h, kTimerId);
            if (v && v->hwnd == h) v->hwnd = nullptr;
            HWND expected = h;
            g_hwnd.compare_exchange_strong(expected, nullptr);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// Never shown (see g_embed): it only owns the timer and the bitmap.
bool CreateViewWindow(View* v) {
    HWND h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassName, kTitle, WS_POPUP, 0, 0,
                             std::max(1, g_embedW.load()), std::max(1, g_embedH.load()), nullptr, nullptr,
                             ModuleInstance(), v);
    if (!h) {
        Wh_Log(L"Spectrum: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    v->hwnd = h;
    g_hwnd.store(h);
    Resize(v);
    return true;
}

DWORD WINAPI ThreadProc(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE inst = ModuleInstance();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Spectrum: RegisterClassEx failed (%lu)", GetLastError());
        return 0;
    }
    auto* v = new (std::nothrow) View;
    if (!v) {
        UnregisterClassW(kClassName, inst);
        return 0;
    }
    v->settingsSeq = g_settingsSeq.load();
    v->s = ReadSettings();
    v->lastTick = NowSec();
    if (!g_quit.load() && CreateViewWindow(v)) {
        MSG msg;
        while (!g_quit.load()) {
            const BOOL r = GetMessageW(&msg, nullptr, 0, 0);
            if (r <= 0) break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (!v->hwnd) break;
        }
    }
    if (v->hwnd) DestroyWindow(v->hwnd);
    FreeGdi(v);
    delete v;
    g_hwnd.store(nullptr);
    UnregisterClassW(kClassName, inst);
    return 0;
}

// ---------------------------------------------------------- control impl ---
void StartAudio() {
    if (!g_ring.load()) {
        Ring* r = new (std::nothrow) Ring;
        if (!r) {
            Wh_Log(L"Spectrum: out of memory for the sample ring");
            return;
        }
        g_ring.store(r, std::memory_order_release);
    }
    g_accepting.store(true);
}

void StopAudio(bool freeRing) {
    g_accepting.store(false);  // seq_cst, pairs with Push
    for (int i = 0; g_pushers.load() != 0; ++i) {
        if (i > 2000) {  // a Push never takes this long; leak rather than risk it
            Wh_Log(L"Spectrum: audio thread still inside Push, ring kept");
            return;
        }
        if (i < 50) YieldProcessor();
        else Sleep(1);
    }
    if (freeRing) delete g_ring.exchange(nullptr);
}

void StartThread() {
    g_quit.store(false);
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) Wh_Log(L"Spectrum: CreateThread failed (%lu)", GetLastError());
}

// Waits for the window thread to end (it never waits on the caller).
bool StopThread() {
    if (!g_thread) return true;
    g_quit.store(true);
    if (HWND h = g_hwnd.load()) PostMessageW(h, kMsgQuit, 0, 0);
    PostThreadMessageW(g_threadId, WM_NULL, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
    g_threadId = 0;
    return true;
}

void ReapThreadIfExited() {
    if (g_thread && WaitForSingleObject(g_thread, 0) == WAIT_OBJECT_0) {
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
}

}  // namespace detail

void Configure(const Settings& in) {
    using namespace detail;
    const Settings s = Sanitize(in);
    AcquireSRWLockExclusive(&g_ctlLock);
    if (g_shutdown) {
        ReleaseSRWLockExclusive(&g_ctlLock);
        return;
    }
    const bool changed = !g_haveLast || !(s == g_last);
    g_last = s;
    g_haveLast = true;
    if (changed) {
        AcquireSRWLockExclusive(&g_settingsLock);
        g_settings = s;
        ReleaseSRWLockExclusive(&g_settingsLock);
        g_settingsSeq.fetch_add(1);
    }
    ReapThreadIfExited();
    if (!s.show) {
        StopAudio(StopThread());
    } else {
        StartAudio();
        if (!g_thread) StartThread();
        else if (changed)
            if (HWND h = g_hwnd.load()) PostMessageW(h, kMsgSettings, 0, 0);
    }
    ReleaseSRWLockExclusive(&g_ctlLock);
}

void Push(const double* L, const double* R, size_t n, uint32_t rate) {
    using namespace detail;
    if (!L || !n || !rate || !g_accepting.load(std::memory_order_relaxed)) return;
    g_pushers.fetch_add(1);
    if (g_accepting.load()) {
        if (Ring* r = g_ring.load(std::memory_order_acquire)) {
            const uint64_t w = r->write.load(std::memory_order_relaxed);
            if (r->rate.load(std::memory_order_relaxed) != rate) {
                r->rateSince.store(w, std::memory_order_relaxed);
                r->rate.store(rate, std::memory_order_release);
            }
            const size_t skip = n > kRingFrames ? n - kRingFrames : 0;
            uint64_t pos = w + skip;
            for (size_t i = skip; i < n; ++i, ++pos) {
                const size_t idx = static_cast<size_t>(pos & kRingMask) * 2;
                r->data[idx] = L[i];
                r->data[idx + 1] = R ? R[i] : L[i];
            }
            r->write.store(w + n, std::memory_order_release);
        }
    }
    g_pushers.fetch_sub(1);
}

void Shutdown() {
    using namespace detail;
    AcquireSRWLockExclusive(&g_ctlLock);
    g_shutdown = true;
    StopAudio(StopThread());
    ReleaseSRWLockExclusive(&g_ctlLock);
}

}  // namespace spectrum

std::atomic<bool> g_spectrumOn{false};

void ConfigureSpectrum() {
    spectrum::Settings s;
    // The new Media Player only: a window of its own over classic Windows
    // Media Player looked out of place (and that player has no room for a
    // strip of the mod's own).
    s.show = QuickBool(Quick::Spectrum) && spectrum::detail::Embedded();
    s.averaging = Wh_GetIntSetting(L"spectrum.averagingFft") != 0;
    s.logScale = Wh_GetIntSetting(L"spectrum.logScale") != 0;
    s.freqStartHz = IntSetting(L"spectrum.freqStartHz", 1, 96000);
    s.freqEndHz = IntSetting(L"spectrum.freqEndHz", 2, 192000);
    s.rangeMaxDb = IntSetting(L"spectrum.rangeMaxDb", -200, 50);
    s.rangeMinDb = IntSetting(L"spectrum.rangeMinDb", -250, 0);
    s.resolutionMs = IntSetting(L"spectrum.resolutionMs", 5, 2000);
    s.response = IntSetting(L"spectrum.response", 0, 100);
    s.logAmount = IntSetting(L"spectrum.logAmount", 0, 100);
    spectrum::Configure(s);
    g_spectrumOn = s.show;
}

// Hands one processed block (in the device's format) to the analyzer. L and
// R are the stream's own buffers.
void FeedSpectrum(const BYTE* data, const Format& f, UINT32 frames, std::vector<double>& L,
                  std::vector<double>& R) {
    if (L.size() < frames) {
        L.resize(frames);
        R.resize(frames);
    }
    int ch = f.channels;
    for (UINT32 i = 0; i < frames; i++) {
        for (int c = 0; c < std::min(ch, 2); c++) {
            size_t k = (size_t)i * ch + c;
            double v = 0;
            switch (f.type) {
                case SampleType::Float32: v = ((const float*)data)[k]; break;
                case SampleType::Int16: v = ((const int16_t*)data)[k] / 32768.0; break;
                case SampleType::Int24: {
                    const BYTE* b = data + k * 3;
                    v = ((int32_t)((uint32_t)b[0] << 8 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 24) >> 8) /
                        8388608.0;
                    break;
                }
                case SampleType::Int32: v = ((const int32_t*)data)[k] / 2147483648.0; break;
                default: break;
            }
            (c == 0 ? L : R)[i] = v;
        }
    }
    spectrum::Push(L.data(), ch > 1 ? R.data() : nullptr, frames, f.rate);
}

// ---------------------------------------------------------------------------
// WASAPI hooks
// ---------------------------------------------------------------------------

constexpr GUID kClsidMMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
constexpr GUID kIidIMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
constexpr GUID kIidIAudioClient = {
    0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2}};
constexpr GUID kIidIAudioRenderClient = {
    0xF294ACFC, 0x3146, 0x4483, {0xA7, 0xBF, 0xAD, 0xDC, 0xA7, 0xC2, 0x60, 0xE2}};

// Set on the beep's own thread while it uses WASAPI: its stream isn't the
// player's and is left alone.
thread_local bool t_ownAudio = false;

// Where a client's playback stands, from its Start, Stop and Reset calls.
// Media Player stops the stream on pause; on a seek or skip it stops and
// resets it at once, writes the new sound, then starts it again.
enum class PlayState { Idle, Running, Paused, Interrupted };

// The stream keeps the player's own format, whatever Bit depth says: if a
// stream were switched to float, the player would write its 16-bit samples
// into a float buffer the moment the mod unloads (Windhawk removes the hooks
// mid-playback), and that plays as full-scale noise.
struct Client {
    Format fmt;
    uint64_t gen = 0;
    PlayState state = PlayState::Idle;
    ULONGLONG stoppedAt = 0;
    uint32_t seq = 0;      // bumps at every Start, Stop and Reset
    uint32_t fadeSeq = 1;  // bumps when the sound starts fresh: a fade-in is due
    int fadeMs = 0;
};

struct Stream {
    Format fmt;
    void* client = nullptr;
    uint64_t clientGen = 0;
    uint64_t gen = 0;
    BYTE* buffer = nullptr;  // From the last GetBuffer.
    UINT32 bufferFrames = 0;
    uint64_t frames = 0;
    uint64_t nextReport = 0;
    uint32_t cfgVersion = 0;
    uint32_t fadeSeq = 0;
    std::unique_ptr<DspChain> chain;
    std::vector<double> specL, specR;  // FeedSpectrum's buffers
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::unordered_map<void*, Client> g_clients;   // IAudioClient -> its format and playback state
std::atomic<uint64_t> g_gen{1};                // tells apart objects that reuse an address
std::unordered_map<void*, Stream> g_streams;   // IAudioRenderClient -> state
bool g_opened = false;                         // some stream has started (under g_lock)

// ---------------------------------------------------------------------------
// Playback events: delayed checks and the beep
// ---------------------------------------------------------------------------

namespace events {

struct Check {
    ULONGLONG due;
    void* client;
    uint64_t gen;
    uint32_t seq;
    BeepEvent ev;
};

SRWLOCK g_qLock = SRWLOCK_INIT;
std::vector<Check> g_checks;    // under g_qLock
std::vector<BeepEvent> g_beeps; // under g_qLock
HANDLE g_wake = nullptr;
HANDLE g_thread = nullptr;
std::atomic<bool> g_quit{false};
ULONGLONG g_lastBeep[6] = {};   // events thread only

void Queue(BeepEvent ev) {
    if (!g_wake) return;
    AcquireSRWLockExclusive(&g_qLock);
    g_beeps.push_back(ev);
    ReleaseSRWLockExclusive(&g_qLock);
    SetEvent(g_wake);
}

// Runs `ev` at `due` if nothing has happened to the client since.
void Later(ULONGLONG due, void* client, uint64_t gen, uint32_t seq, BeepEvent ev) {
    if (!g_wake) return;
    AcquireSRWLockExclusive(&g_qLock);
    g_checks.push_back({due, client, gen, seq, ev});
    ReleaseSRWLockExclusive(&g_qLock);
    SetEvent(g_wake);
}

// Plays the beep on its own stream, on the default device, and returns once
// it and its end gap are over.
void PlayBeep(const Config& c) {
    t_ownAudio = true;
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioClient* client = nullptr;
    IAudioRenderClient* render = nullptr;
    WAVEFORMATEX* mix = nullptr;
    do {
        if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL, kIidIMMDeviceEnumerator,
                                    (void**)&en)) ||
            FAILED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) ||
            FAILED(dev->Activate(kIidIAudioClient, CLSCTX_ALL, nullptr, (void**)&client)) ||
            FAILED(client->GetMixFormat(&mix))) {
            break;
        }
        Format f = ParseFormat(mix);
        if (f.type != SampleType::Float32 && f.type != SampleType::Int16) break;
        std::vector<double> wave = BeepWave(c.beepNote, c.beepLengthMs, std::pow(10.0, c.beepDb / 20.0), f.rate);
        double totalMs = 1000.0 * wave.size() / f.rate + c.beepEndGap;
        REFERENCE_TIME dur = (REFERENCE_TIME)((totalMs + 100) * 10000);
        if (FAILED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, dur, 0, mix, nullptr))) break;
        UINT32 size = 0;
        BYTE* data = nullptr;
        if (FAILED(client->GetBufferSize(&size)) ||
            FAILED(client->GetService(kIidIAudioRenderClient, (void**)&render))) {
            break;
        }
        UINT32 frames = std::min<UINT32>(size, (UINT32)(f.rate * totalMs / 1000));
        if (!frames || FAILED(render->GetBuffer(frames, &data))) break;
        for (UINT32 i = 0; i < frames; i++) {
            double v = i < wave.size() ? wave[i] : 0.0;
            for (int ch = 0; ch < f.channels; ch++) {
                size_t k = (size_t)i * f.channels + ch;
                if (f.type == SampleType::Float32) {
                    ((float*)data)[k] = (float)v;
                } else {
                    ((int16_t*)data)[k] = (int16_t)std::lround(v * 32767);
                }
            }
        }
        render->ReleaseBuffer(frames, 0);
        if (FAILED(client->Start())) break;
        Sleep((DWORD)(1000.0 * frames / f.rate) + 30);
        client->Stop();
    } while (false);
    if (mix) CoTaskMemFree(mix);
    if (render) render->Release();
    if (client) client->Release();
    if (dev) dev->Release();
    if (en) en->Release();
    t_ownAudio = false;
}

void Beep(BeepEvent ev) {
    static const wchar_t* names[6] = {L"open", L"play", L"stop", L"pause", L"unpause", L"seek or skip"};
    ULONGLONG now = GetTickCount64();
    if (g_lastBeep[ev] && now - g_lastBeep[ev] < 300) return;  // one seek can stop and start twice
    g_lastBeep[ev] = now;
    AcquireSRWLockShared(&g_cfgLock);
    Config c = g_cfg;
    ReleaseSRWLockShared(&g_cfgLock);
    if (c.power && c.beep && c.beepOn[ev]) {
        Wh_Log(L"Beep: %s", names[ev]);
        PlayBeep(c);
    }
}

// A delayed check is due: is the client still where the event left it?
void RunCheck(const Check& k) {
    bool fire = false;
    AcquireSRWLockExclusive(&g_lock);
    auto it = g_clients.find(k.client);
    if (it != g_clients.end() && it->second.gen == k.gen && it->second.seq == k.seq) {
        Client& c = it->second;
        if (k.ev == kEvPause && c.state == PlayState::Paused) {
            fire = true;
        } else if (k.ev == kEvStop && c.state == PlayState::Interrupted) {
            c.state = PlayState::Idle;  // reset and never started again: playback stopped
            fire = true;
        }
    }
    ReleaseSRWLockExclusive(&g_lock);
    if (fire) {
        Wh_Log(L"Playback: %s", k.ev == kEvPause ? L"pause" : L"stop");
        Beep(k.ev);
    }
}

DWORD WINAPI Thread(void*) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    while (!g_quit) {
        std::vector<BeepEvent> beeps;
        std::vector<Check> due;
        ULONGLONG now = GetTickCount64(), next = now + 60000;
        AcquireSRWLockExclusive(&g_qLock);
        beeps.swap(g_beeps);
        for (size_t i = 0; i < g_checks.size();) {
            if (g_checks[i].due <= now) {
                due.push_back(g_checks[i]);
                g_checks[i] = g_checks.back();
                g_checks.pop_back();
            } else {
                next = std::min(next, g_checks[i].due);
                i++;
            }
        }
        ReleaseSRWLockExclusive(&g_qLock);
        for (auto ev : beeps) Beep(ev);
        for (auto& k : due) RunCheck(k);
        if (beeps.empty() && due.empty()) {
            WaitForSingleObject(g_wake, (DWORD)std::min<ULONGLONG>(next - now, 60000));
        }
    }
    CoUninitialize();
    return 0;
}

void Start() {
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_wake) g_thread = CreateThread(nullptr, 0, Thread, nullptr, 0, nullptr);
}

void Stop() {
    if (g_thread) {
        g_quit = true;
        SetEvent(g_wake);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_wake) {
        CloseHandle(g_wake);
        g_wake = nullptr;
    }
}

}  // namespace events

// Start, Stop and Reset on a tracked client: works out what the player did
// (see PlayState), marks fresh sound for a fade-in and queues beeps.
enum class Op { Start, Stop, Reset };

void OnClientOp(void* self, Op op) {
    if (t_ownAudio) return;
    AcquireSRWLockShared(&g_cfgLock);
    int openMs = g_cfg.fadeOpenMs, playMs = g_cfg.fadePlayMs, seekMs = g_cfg.fadeSeekMs;
    ReleaseSRWLockShared(&g_cfgLock);
    ULONGLONG now = GetTickCount64();
    int beep = -1;
    const wchar_t* what = nullptr;
    AcquireSRWLockExclusive(&g_lock);
    auto it = g_clients.find(self);
    if (it == g_clients.end()) {
        ReleaseSRWLockExclusive(&g_lock);
        return;
    }
    Client& c = it->second;
    uint32_t seq = ++c.seq;
    switch (op) {
        case Op::Start:
            if (c.state == PlayState::Paused) {
                beep = kEvUnpause, what = L"unpause";
            } else if (c.state == PlayState::Interrupted) {
                beep = kEvSeek, what = L"seek or skip";
            } else if (c.state == PlayState::Idle) {
                beep = g_opened ? kEvPlay : kEvOpen, what = g_opened ? L"play" : L"open";
            }
            c.state = PlayState::Running;
            g_opened = true;
            break;
        case Op::Stop:
            if (c.state == PlayState::Running) {
                c.state = PlayState::Paused;  // a pause, unless a Reset follows at once
                c.stoppedAt = now;
                events::Later(now + 250, self, c.gen, seq, kEvPause);
            }
            break;
        case Op::Reset:
            if (c.state == PlayState::Paused && now - c.stoppedAt < 250) {
                c.state = PlayState::Interrupted;  // a seek or skip, unless no Start follows
                c.fadeMs = seekMs;
                events::Later(now + 1000, self, c.gen, seq, kEvStop);
            } else {
                c.state = PlayState::Idle;
                c.fadeMs = g_opened ? playMs : openMs;
            }
            c.fadeSeq++;
            break;
    }
    ReleaseSRWLockExclusive(&g_lock);
    if (what) {
        Wh_Log(L"Playback: %s", what);
    }
    if (beep >= 0) {
        events::Queue((BeepEvent)beep);
    }
}

void Process(void* key, Stream& s, const BYTE* in, BYTE* out, UINT32 frames) {
    uint32_t v = g_cfgVersion.load(std::memory_order_acquire);
    if (!s.chain || s.cfgVersion != v) {
        if (!s.chain) s.chain = std::make_unique<DspChain>();
        AcquireSRWLockShared(&g_cfgLock);
        Config c = g_cfg;
        v = g_cfgVersion.load();
        ReleaseSRWLockShared(&g_cfgLock);
        s.chain->Configure(c, s.fmt, (uint32_t)(uintptr_t)key ^ 0x9E3779B9u);
        s.cfgVersion = v;
    }
    // Fresh sound after a Reset (or the stream's first): fade it in.
    if (auto it = g_clients.find(s.client); it != g_clients.end() && it->second.gen == s.clientGen &&
                                            it->second.fadeSeq != s.fadeSeq) {
        s.fadeSeq = it->second.fadeSeq;
        s.chain->FadeIn(it->second.fadeMs);
    }
    s.chain->Run(in, out, frames);
    if (g_spectrumOn.load(std::memory_order_relaxed)) {
        FeedSpectrum(out, s.fmt, frames, s.specL, s.specR);
    }
}

using Initialize_t = HRESULT(STDMETHODCALLTYPE*)(IAudioClient*, AUDCLNT_SHAREMODE,
                                                 DWORD, REFERENCE_TIME,
                                                 REFERENCE_TIME,
                                                 const WAVEFORMATEX*, LPCGUID);
using GetService_t = HRESULT(STDMETHODCALLTYPE*)(IAudioClient*, REFIID, void**);
using Control_t = HRESULT(STDMETHODCALLTYPE*)(IAudioClient*);
using GetBuffer_t = HRESULT(STDMETHODCALLTYPE*)(IAudioRenderClient*, UINT32, BYTE**);
using ReleaseBuffer_t = HRESULT(STDMETHODCALLTYPE*)(IAudioRenderClient*, UINT32, DWORD);
using Release_t = ULONG(STDMETHODCALLTYPE*)(IUnknown*);

Initialize_t Initialize_Original;
GetService_t GetService_Original;
Control_t Start_Original;
Control_t Stop_Original;
Control_t Reset_Original;
GetBuffer_t GetBuffer_Original;
ReleaseBuffer_t ReleaseBuffer_Original;
Release_t ReleaseClient_Original;
Release_t ReleaseRender_Original;

HRESULT STDMETHODCALLTYPE Initialize_Hook(IAudioClient* self,
                                          AUDCLNT_SHAREMODE mode,
                                          DWORD flags,
                                          REFERENCE_TIME duration,
                                          REFERENCE_TIME period,
                                          const WAVEFORMATEX* wf,
                                          LPCGUID session) {
    HRESULT hr = Initialize_Original(self, mode, flags, duration, period, wf, session);
    if (SUCCEEDED(hr) && !t_ownAudio) {
        Format f = ParseFormat(wf);
        Wh_Log(L"Audio client %p: %s, %u Hz, %u ch, %s mode", self,
               TypeName(f.type), f.rate, f.channels,
               mode == AUDCLNT_SHAREMODE_EXCLUSIVE ? L"exclusive" : L"shared");
        AcquireSRWLockShared(&g_cfgLock);
        int openMs = g_cfg.fadeOpenMs, playMs = g_cfg.fadePlayMs;
        ReleaseSRWLockShared(&g_cfgLock);
        AcquireSRWLockExclusive(&g_lock);
        Client c;
        c.fmt = f;
        c.gen = g_gen++;
        c.fadeMs = g_opened ? playMs : openMs;
        g_clients[self] = c;
        ReleaseSRWLockExclusive(&g_lock);
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE GetService_Hook(IAudioClient* self, REFIID riid, void** ppv) {
    HRESULT hr = GetService_Original(self, riid, ppv);
    if (SUCCEEDED(hr) && !t_ownAudio && ppv && *ppv && IsEqualGUID(riid, kIidIAudioRenderClient)) {
        AcquireSRWLockExclusive(&g_lock);
        auto it = g_clients.find(self);
        Stream& s = g_streams[*ppv];
        s = Stream();
        s.gen = g_gen++;
        if (it != g_clients.end()) {
            s.fmt = it->second.fmt;
            s.client = self;
            s.clientGen = it->second.gen;
        }
        SampleType type = s.fmt.type;
        ReleaseSRWLockExclusive(&g_lock);
        Wh_Log(L"Render client %p for audio client %p (%s)", *ppv, self, TypeName(type));
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE Start_Hook(IAudioClient* self) {
    HRESULT hr = Start_Original(self);
    if (hr == S_OK) OnClientOp(self, Op::Start);
    return hr;
}

HRESULT STDMETHODCALLTYPE Stop_Hook(IAudioClient* self) {
    HRESULT hr = Stop_Original(self);
    if (hr == S_OK) OnClientOp(self, Op::Stop);
    return hr;
}

HRESULT STDMETHODCALLTYPE Reset_Hook(IAudioClient* self) {
    HRESULT hr = Reset_Original(self);
    if (hr == S_OK) OnClientOp(self, Op::Reset);
    return hr;
}

HRESULT STDMETHODCALLTYPE GetBuffer_Hook(IAudioRenderClient* self, UINT32 frames, BYTE** data) {
    HRESULT hr = GetBuffer_Original(self, frames, data);
    if (SUCCEEDED(hr) && data) {
        AcquireSRWLockShared(&g_lock);
        auto it = g_streams.find(self);
        if (it != g_streams.end()) {
            // Only this stream's own thread touches its buffer fields.
            it->second.buffer = *data;
            it->second.bufferFrames = frames;
        }
        ReleaseSRWLockShared(&g_lock);
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE ReleaseBuffer_Hook(IAudioRenderClient* self, UINT32 frames, DWORD flags) {
    AcquireSRWLockShared(&g_lock);
    auto it = g_streams.find(self);
    if (it != g_streams.end()) {
        Stream& s = it->second;
        if (s.buffer && frames && frames <= s.bufferFrames &&
            !(flags & AUDCLNT_BUFFERFLAGS_SILENT) &&
            s.fmt.type != SampleType::Unsupported) {
            Process(self, s, s.buffer, s.buffer, frames);
        }
        s.buffer = nullptr;
        s.frames += frames;
        if (s.fmt.rate && s.frames >= s.nextReport) {
            Wh_Log(L"Render client %p: %llu frames (%llu s) processed", self,
                   (unsigned long long)s.frames,
                   (unsigned long long)(s.frames / s.fmt.rate));
            s.nextReport = s.frames + (uint64_t)s.fmt.rate * 10;
        }
    }
    ReleaseSRWLockShared(&g_lock);
    return ReleaseBuffer_Original(self, frames, flags);
}

// Forget a client or stream when its last reference goes. The original
// Release never runs under the lock (it may call Release on other objects).
// If a new object reuses the address before the entry is erased, its
// generation differs and its entry is kept.
ULONG ReleaseTracked(Release_t original, IUnknown* self) {
    uint64_t clientGen = 0, streamGen = 0;
    AcquireSRWLockShared(&g_lock);
    if (auto it = g_clients.find(self); it != g_clients.end()) clientGen = it->second.gen;
    if (auto it = g_streams.find(self); it != g_streams.end()) streamGen = it->second.gen;
    ReleaseSRWLockShared(&g_lock);
    ULONG r = original(self);
    if (r == 0 && (clientGen || streamGen)) {
        AcquireSRWLockExclusive(&g_lock);
        if (auto it = g_clients.find(self); it != g_clients.end() && it->second.gen == clientGen) {
            g_clients.erase(it);
        }
        if (auto it = g_streams.find(self); it != g_streams.end() && it->second.gen == streamGen) {
            g_streams.erase(it);
        }
        ReleaseSRWLockExclusive(&g_lock);
    }
    return r;
}

ULONG STDMETHODCALLTYPE ReleaseClient_Hook(IUnknown* self) {
    return ReleaseTracked(ReleaseClient_Original, self);
}

ULONG STDMETHODCALLTYPE ReleaseRender_Hook(IUnknown* self) {
    return ReleaseTracked(ReleaseRender_Original, self);
}

// ---------------------------------------------------------------------------
// Finding the WASAPI methods: make a throwaway render client on the default
// device and hook the functions its vtables point to (AudioSes.dll's own,
// shared by every client in the process).
// ---------------------------------------------------------------------------

bool HookWasapi() {
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool ok = false;
    IMMDeviceEnumerator* enumerator = nullptr;
    IMMDevice* device = nullptr;
    IAudioClient* client = nullptr;
    IAudioRenderClient* render = nullptr;
    WAVEFORMATEX* mix = nullptr;

    do {
        if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                    kIidIMMDeviceEnumerator, (void**)&enumerator))) {
            Wh_Log(L"No device enumerator");
            break;
        }
        if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device))) {
            Wh_Log(L"No default render device");
            break;
        }
        if (FAILED(device->Activate(kIidIAudioClient, CLSCTX_ALL, nullptr, (void**)&client))) {
            Wh_Log(L"Activate failed");
            break;
        }
        if (FAILED(client->GetMixFormat(&mix))) {
            Wh_Log(L"GetMixFormat failed");
            break;
        }
        // The hooks aren't active yet, so this client doesn't get tracked.
        if (FAILED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 0, 0, mix, nullptr))) {
            Wh_Log(L"Initialize failed");
            break;
        }
        if (FAILED(client->GetService(kIidIAudioRenderClient, (void**)&render))) {
            Wh_Log(L"GetService failed");
            break;
        }

        void** clientVtbl = *(void***)client;
        void** renderVtbl = *(void***)render;
        // IUnknown: 2 Release. IAudioClient: 3 Initialize, 10 Start, 11 Stop,
        // 12 Reset, 14 GetService. IAudioRenderClient: 3 GetBuffer,
        // 4 ReleaseBuffer.
        ok = WindhawkUtils::SetFunctionHook((Initialize_t)clientVtbl[3], Initialize_Hook,
                                               &Initialize_Original) &&
             WindhawkUtils::SetFunctionHook((GetService_t)clientVtbl[14], GetService_Hook,
                                               &GetService_Original) &&
             WindhawkUtils::SetFunctionHook((GetBuffer_t)renderVtbl[3], GetBuffer_Hook,
                                               &GetBuffer_Original) &&
             WindhawkUtils::SetFunctionHook((ReleaseBuffer_t)renderVtbl[4], ReleaseBuffer_Hook,
                                               &ReleaseBuffer_Original);
        if (!ok) {
            Wh_Log(L"Hooking failed");
            break;
        }
        // Start, Stop and Reset only feed the fades and beeps.
        if (!WindhawkUtils::SetFunctionHook((Control_t)clientVtbl[10], Start_Hook, &Start_Original) ||
            !WindhawkUtils::SetFunctionHook((Control_t)clientVtbl[11], Stop_Hook, &Stop_Original) ||
            !WindhawkUtils::SetFunctionHook((Control_t)clientVtbl[12], Reset_Hook, &Reset_Original)) {
            Wh_Log(L"No playback event hooks: no fades or beeps");
        }
        // Release hooks are only for cleanup: without them, streams would
        // just not be forgotten.
        if (!WindhawkUtils::SetFunctionHook((Release_t)clientVtbl[2], ReleaseClient_Hook,
                                                &ReleaseClient_Original)) {
            Wh_Log(L"No Release hook for audio clients");
        }
        if (renderVtbl[2] != clientVtbl[2] &&
            !WindhawkUtils::SetFunctionHook((Release_t)renderVtbl[2], ReleaseRender_Hook,
                                                &ReleaseRender_Original)) {
            Wh_Log(L"No Release hook for render clients");
        }
    } while (false);

    // Released before the hooks are applied (Wh_ModInit returns first).
    if (mix) CoTaskMemFree(mix);
    if (render) render->Release();
    if (client) client->Release();
    if (device) device->Release();
    if (enumerator) enumerator->Release();
    if (SUCCEEDED(co)) CoUninitialize();
    return ok;
}

// ---------------------------------------------------------------------------
// The new Media Player's UI (Microsoft.Media.Player.exe only)
//
// * The power button: a Windhawk logo in the control bar, left of the
//   captions button. Lit (accent colour) when Main power is on, faded when
//   off; a click switches Main power and saves it. Its right-click menu
//   (ContextFlyout) changes the quick settings; a change is saved at once and
//   applied on the helper thread (kMsgReload), as a settings change would be.
// * The Play queue command: Media Player has no link to its Play queue page,
//   so launcher\PlayQueue.exe starts Media Player and posts kMsgOpenPlayQueue
//   to this mod's message-only window; the mod then clicks the Play queue
//   item in the navigation pane, through its automation peer.
//
// All XAML work runs on the UI thread. A helper thread owns the message
// window and a 1 s timer that keeps the button in place (the control bar's
// template can be rebuilt); it runs that work on the UI thread and waits for
// it (RunOnUi), so at unload the button, its menu and the strip are known to
// be gone before the mod is.
// ---------------------------------------------------------------------------

#undef GetCurrentTime  // windows.h's macro breaks the XAML headers
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Display.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace ui {

namespace wf = winrt::Windows::Foundation;
namespace wuc = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxa = winrt::Windows::UI::Xaml::Automation;

constexpr wchar_t kCommandClass[] = L"MediaPlayerDsp.Commands";
constexpr UINT kMsgOpenPlayQueue = WM_APP + 1;
constexpr UINT kMsgShutdown = WM_APP + 2;
constexpr UINT kMsgReload = WM_APP + 3;  // a quick setting changed: apply it
constexpr wchar_t kButtonName[] = L"MediaPlayerDspPowerButton";
// The Windhawk logo in a 16 x 16 box.
constexpr wchar_t kLogo[] =
    L"F1 M4.25,5.26 L4.33,5.24 C3.85,5.47 3.22,5.93 2.8,6.26 C2.11,6.79 1.57,7.57 1.12,8.36 "
    L"C3.02,7.32 4.78,7.17 5.16,7.27 C5.16,7.27 4.98,8.3 4.33,9.16 C3.64,10.06 2.47,10.79 2.47,10.79 "
    L"C2.9,10.84 3.33,10.85 3.75,10.81 C4.48,10.74 5.23,10.53 5.82,10.03 C6.08,9.8 6.56,9.15 6.51,9.24 "
    L"C6.22,9.94 6.18,10.75 6.23,11.51 C6.25,11.96 6.3,12.41 6.43,12.83 C6.55,13.19 6.71,13.54 6.9,13.85 "
    L"L7.08,14 C7.09,13.98 6.91,11.48 8.18,10.24 C10.5,7.98 13.06,10.13 13.06,10.13 "
    L"C13.06,10.13 12.96,8.43 11.03,7.6 C15.64,7.18 14.64,9.91 14.64,9.91 C14.64,9.91 16.22,9.23 15.98,7.31 "
    L"C15.76,5.57 14.06,5.16 13.7,5.09 C13.4,4.6 11.14,0.87 7.38,2.34 C3.3,3.93 0,3.55 0,3.55 "
    L"C0.49,4.11 1.05,4.56 1.67,4.87 C2.48,5.29 3.37,5.41 4.25,5.26 Z "
    L"M11.34,4.9 C11.48,4.95 11.62,4.99 11.77,5.04 C11.76,5.18 11.66,5.29 11.54,5.29 "
    L"C11.42,5.29 11.31,5.16 11.31,5.01 C11.32,4.97 11.32,4.93 11.34,4.9 Z "
    L"M10.43,4.95 C10.43,4.84 10.45,4.73 10.49,4.63 C10.58,4.65 10.66,4.67 10.74,4.7 "
    L"C10.83,4.72 10.91,4.75 11,4.78 C10.97,4.85 10.96,4.93 10.96,5.01 C10.96,5.36 11.22,5.64 11.54,5.64 "
    L"C11.83,5.64 12.06,5.42 12.12,5.13 C12.18,5.15 12.24,5.16 12.3,5.17 C12.2,5.59 11.82,5.9 11.38,5.9 "
    L"C10.85,5.9 10.43,5.48 10.43,4.95 Z";

// Shared between threads.
std::atomic<bool> g_stopping{false};
std::atomic<ULONGLONG> g_queueUntil{0};   // a Play queue request is live until then
std::atomic<bool> g_queueRestart{false};  // a new request: start its steps over
HANDLE g_thread = nullptr;
std::atomic<HWND> g_window{nullptr};

// UI thread only. The XAML objects are released on the UI thread by
// ReleaseUi(); [[clang::no_destroy]] keeps their destructors from running at
// process exit, after the XAML core is gone (weak references are safe there).
winrt::weak_ref<wuxc::AppBarButton> g_button;
winrt::event_token g_clickToken{};
// The button's right-click menu. Each entry is a quick setting: value -1 is
// an on/off item, any other value one choice of several.
struct MenuEntry {
    wuxc::ToggleMenuFlyoutItem item{nullptr};
    winrt::event_token token{};
    Quick quick;
    int value;
};
[[clang::no_destroy]] wuxc::MenuFlyout g_menu{nullptr};
winrt::event_token g_menuOpening{};
// Emplaced by MakeMenu, reset on the UI thread by RemoveMenu.
[[clang::no_destroy]] std::optional<std::vector<MenuEntry>> g_menuEntries;
int g_shownPower = -1;  // look the button has: bit 0 on, bit 1 dark theme; -1 none yet
bool g_loggedAnchor = false;
int g_waitLogged = 0;  // bit flags: what the button is waiting for has been logged once
ULONGLONG g_queueSelectedAt = 0;
bool g_queueLeftNowPlaying = false;
bool g_queueClicked = false;
// The spectrum strip: a popup with the analyzer's frames, just above the
// playback bar, refreshed by a timer on the UI thread.
winrt::weak_ref<wux::FrameworkElement> g_specBar;
// The player's NavigationView: given a bottom margin as tall as the strip
// while it shows, so pages end above it instead of under it.
winrt::weak_ref<wux::FrameworkElement> g_specNav;
double g_specNavAdded = 0;  // bottom margin added (taken back, not reset, so
bool g_specNavHeld = false;  // another copy's change in between survives)
// The Now playing view, which the NavigationView doesn't hold, fills the
// window behind the transport controls: a blurred cover at the back, and in
// front the album art's box (thumbnailContainer), which already keeps clear
// of the playback bar. Only that box is given the strip's height as a
// bottom margin, so the art sits above the strip and the cover stays put.
// The view's presenter is there with the bar (see NowPlayingHost); the box
// comes a moment later, and is taken the moment it's laid out (the
// presenter's LayoutUpdated, subscribed only while it's awaited).
winrt::weak_ref<wux::FrameworkElement> g_specVisHost;
winrt::weak_ref<wux::FrameworkElement> g_specVis;
double g_specVisAdded = 0;
bool g_specVisHeld = false;
winrt::event_token g_specVisWaitToken{};
bool g_specVisWaiting = false;
// The room slides in and out instead of jumping: how far it's in (0 to 1),
// eased frame by frame by CompositionTarget::Rendering, subscribed only
// while it moves. The strip fades in with it. Applied: how much of each
// element's Added amount is in its margin now.
constexpr double kRoomSlideMs = 260;
double g_roomShown = 0, g_roomFrom = 0, g_roomTo = 0, g_roomMs = 0, g_roomStart = 0;
bool g_roomSliding = false;
winrt::event_token g_roomToken{};
double g_specNavApplied = 0, g_specVisApplied = 0;
[[clang::no_destroy]] wuxc::Primitives::Popup g_specPopup{nullptr};
[[clang::no_destroy]] wuxc::Image g_specImage{nullptr};
[[clang::no_destroy]] wuxm::Imaging::WriteableBitmap g_specBitmap{nullptr};
[[clang::no_destroy]] wux::DispatcherTimer g_specTimer{nullptr};
winrt::event_token g_specTickToken{};
uint64_t g_specSeq = 0;
std::vector<uint32_t> g_specPixels;

bool ShowButtonSetting() {
    AcquireSRWLockShared(&g_cfgLock);
    bool show = g_cfg.showButton;
    ReleaseSRWLockShared(&g_cfgLock);
    return show;
}

// The player's CoreWindow (inside ApplicationFrameHost's frame window in
// Windows 11, so children are searched too).
struct CoreWindowSearch {
    DWORD pid;
    HWND found;
};

BOOL CALLBACK FindCoreWindow(HWND h, LPARAM lp) {
    auto* c = (CoreWindowSearch*)lp;
    wchar_t cls[64];
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == c->pid && GetClassNameW(h, cls, 64) && wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        c->found = h;
    }
    return !c->found;
}

BOOL CALLBACK FindCoreWindowTop(HWND h, LPARAM lp) {
    auto* c = (CoreWindowSearch*)lp;
    FindCoreWindow(h, lp);
    if (!c->found) EnumChildWindows(h, FindCoreWindow, lp);
    return !c->found;
}

HWND PlayerCoreWindow() {
    CoreWindowSearch c{GetCurrentProcessId(), nullptr};
    EnumWindows(FindCoreWindowTop, (LPARAM)&c);
    return c.found;
}

// The player's CoreWindow, whose thread is the XAML UI thread. Agent thread
// only.
HWND g_core = nullptr;

HWND CoreWindowNow() {
    if (!g_core || !IsWindow(g_core)) {
        g_core = PlayerCoreWindow();
    }
    return g_core;
}

// Runs f on a window's thread and returns once it has run (the
// RunFromWindowThread pattern): a WH_CALLWNDPROC hook on that thread, set for
// this call only, runs it when our message arrives.
UINT g_runMsg = 0;

struct UiCall {
    void (*run)(const void*);
    const void* f;
};

LRESULT CALLBACK UiCallHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* m = (const CWPSTRUCT*)lp;
        if (m->message == g_runMsg && m->lParam) {
            auto* call = (const UiCall*)m->lParam;
            call->run(call->f);
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

template <typename F>
bool RunOnWindowThread(HWND target, F const& f) {
    DWORD thread = target ? GetWindowThreadProcessId(target, nullptr) : 0;
    if (!thread) {
        return false;
    }
    if (!g_runMsg) {
        g_runMsg = RegisterWindowMessageW(L"MediaPlayerDsp.RunOnUi");
    }
    UiCall call{[](const void* p) {
                    try {
                        (*(const F*)p)();
                    } catch (winrt::hresult_error const& e) {
                        Wh_Log(L"UI error %08X: %s", (unsigned)e.code(), e.message().c_str());
                    } catch (...) {
                        Wh_Log(L"UI error");
                    }
                },
                &f};
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, UiCallHook, nullptr, thread);
    if (!hook) {
        static bool logged = false;
        if (!logged) {
            logged = true;
            Wh_Log(L"UI: can't reach the UI thread (%u)", GetLastError());
        }
        return false;
    }
    SendMessageW(target, g_runMsg, 0, (LPARAM)&call);
    UnhookWindowsHookEx(hook);
    return true;
}

// The same on the new player's UI thread. Agent thread only.
template <typename F>
bool RunOnUi(F const& f) {
    return RunOnWindowThread(CoreWindowNow(), f);
}

// Visible on screen: the element and every parent are visible and opaque.
bool Shown(wux::FrameworkElement const& el) {
    if (el.ActualWidth() <= 0 || el.ActualHeight() <= 0) {
        return false;
    }
    for (wux::DependencyObject o = el; o; o = wuxm::VisualTreeHelper::GetParent(o)) {
        if (auto u = o.try_as<wux::UIElement>()) {
            if (u.Visibility() != wux::Visibility::Visible || u.Opacity() <= 0.01) {
                return false;
            }
        }
    }
    return true;
}

struct Found {
    wux::FrameworkElement anchor{nullptr};      // the captions button
    wux::FrameworkElement queueItem{nullptr};   // Play queue in the navigation pane
    wux::FrameworkElement exitNowPlaying{nullptr};
    wux::FrameworkElement seekSlider{nullptr};  // the playback bar's seek slider
    wux::FrameworkElement nav{nullptr};         // the NavigationView (pages and pane)
    std::vector<wuxc::AppBarButton> mine;       // ours, this load's or an older one's
};

void Walk(wux::DependencyObject const& root, Found& f) {
    std::vector<wux::DependencyObject> stack{root};
    for (int budget = 40000; !stack.empty() && budget > 0; budget--) {
        wux::DependencyObject o = stack.back();
        stack.pop_back();
        if (auto fe = o.try_as<wux::FrameworkElement>()) {
            winrt::hstring name = fe.Name();
            if (!name.empty()) {
                if (name == L"MTCLanguageButton") {
                    if (!f.anchor) f.anchor = fe;
                } else if (name == kButtonName) {
                    if (auto b = fe.try_as<wuxc::AppBarButton>()) f.mine.push_back(b);
                } else if (name == L"openPlayQueueNavigationViewItem") {
                    if (!f.queueItem) f.queueItem = fe;
                } else if (name == L"exitNowPlayingButton") {
                    if (!f.exitNowPlaying) f.exitNowPlaying = fe;
                } else if (name == L"ProgressSlider") {
                    if (!f.seekSlider) f.seekSlider = fe;
                } else if (name == L"navigationBar") {
                    if (!f.nav) f.nav = fe;
                }
            }
        }
        int n = wuxm::VisualTreeHelper::GetChildrenCount(o);
        for (int i = n - 1; i >= 0; i--) {
            stack.push_back(wuxm::VisualTreeHelper::GetChild(o, i));
        }
    }
}

wuxm::Brush AccentBrush(wux::FrameworkElement const& el) {
    bool dark = el.ActualTheme() != wux::ElementTheme::Light;
    auto res = wux::Application::Current().Resources();
    auto key = winrt::box_value(dark ? L"SystemAccentColorLight2" : L"SystemAccentColorDark1");
    if (auto v = res.TryLookup(key)) {
        return wuxm::SolidColorBrush(winrt::unbox_value<winrt::Windows::UI::Color>(v));
    }
    return wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 0, 120, 215});
}

void Refresh() {
    auto b = g_button.get();
    if (!b) {
        return;
    }
    bool on = DspMainPower();
    // The lit colour follows the theme as well (it can change while the
    // player is open), so redo the look when either one changes.
    bool dark = b.ActualTheme() != wux::ElementTheme::Light;
    int shown = (on ? 1 : 0) | (dark ? 2 : 0);
    if (g_shownPower == shown) {
        return;
    }
    g_shownPower = shown;
    if (auto icon = b.Icon().try_as<wuxc::PathIcon>()) {
        if (on) {
            icon.Foreground(AccentBrush(b));
            icon.Opacity(1.0);
        } else {
            icon.ClearValue(wuxc::IconElement::ForegroundProperty());
            icon.Opacity(0.35);
        }
    }
    wuxc::ToolTipService::SetToolTip(
        b, winrt::box_value(on ? L"Media Player DSP: on\nRight-click for quick settings"
                               : L"Media Player DSP: off\nRight-click for quick settings"));
    wuxa::AutomationProperties::SetName(b, on ? L"Media Player DSP, on" : L"Media Player DSP, off");
}

void Detach(wuxc::AppBarButton const& b) {
    if (auto panel = wuxm::VisualTreeHelper::GetParent(b).try_as<wuxc::Panel>()) {
        uint32_t i = 0;
        if (panel.Children().IndexOf(b, i)) {
            panel.Children().RemoveAt(i);
        }
    }
}

// What a quick setting is now (Main power and the DSP's from the settings in
// use, the spectrum from its own switch).
int QuickNow(Quick q) {
    Config c = DspConfig();
    switch (q) {
        case Quick::Power: return c.power;
        case Quick::Fx: return (int)c.fx;
        case Quick::Amp: return c.apxAmp;
        case Quick::Loudness: return c.loudnessIndex;
        case Quick::Hq: return c.hq;
        case Quick::Spectrum: return g_spectrumOn.load();
        case Quick::Fades: return c.fades;
        case Quick::Beep: return c.beep;
        case Quick::Limiter: return c.outLimiter;
        default: return 0;
    }
}

void SyncMenu() {
    if (!g_menuEntries) {
        return;
    }
    for (auto const& e : *g_menuEntries) {
        int v = QuickNow(e.quick);
        e.item.IsChecked(e.value < 0 ? v != 0 : v == e.value);
    }
}

void OnMenuItem(Quick q, int value) {
    int now = QuickNow(q);
    int next = value < 0 ? !now : value;
    if (q == Quick::Power) {
        DspSetMainPower(next != 0);
        Refresh();
        return;
    }
    if (next == now) {
        return;  // the choice already in use, clicked again
    }
    SaveQuick(q, next);
    Wh_Log(L"Quick setting %s = %d (player menu)", kQuickNames[(int)q], next);
    if (HWND w = g_window.load()) {
        PostMessageW(w, kMsgReload, 0, 0);
    }
}

using MenuItems = wf::Collections::IVector<wuxc::MenuFlyoutItemBase>;

void AddMenuItem(MenuItems const& items, PCWSTR text, Quick q, int value = -1) {
    wuxc::ToggleMenuFlyoutItem it;
    it.Text(text);
    auto token = it.Click([q, value](wf::IInspectable const&, wux::RoutedEventArgs const&) {
        OnMenuItem(q, value);
    });
    items.Append(it);
    g_menuEntries->push_back({it, token, q, value});
}

MenuItems AddSubMenu(MenuItems const& items, PCWSTR text) {
    wuxc::MenuFlyoutSubItem sub;
    sub.Text(text);
    items.Append(sub);
    return sub.Items();
}

wuxc::MenuFlyout MakeMenu() {
    g_menuEntries.emplace();
    g_menu = wuxc::MenuFlyout();
    auto items = g_menu.Items();
    AddMenuItem(items, L"Main power", Quick::Power);
    items.Append(wuxc::MenuFlyoutSeparator());
    auto fx = AddSubMenu(items, L"Active FX");
    AddMenuItem(fx, L"AudiophileX", Quick::Fx, (int)Fx::Apx);
    AddMenuItem(fx, L"PowerFX", Quick::Fx, (int)Fx::PowerFx);
    AddMenuItem(fx, L"Studio Sound FX", Quick::Fx, (int)Fx::StudioSound);
    AddMenuItem(fx, L"(none)", Quick::Fx, (int)Fx::None);
    auto amp = AddSubMenu(items, L"Amp selection");
    AddMenuItem(amp, L"Natural", Quick::Amp, 0);
    AddMenuItem(amp, L"Reference", Quick::Amp, 1);
    AddMenuItem(amp, L"Euphonic", Quick::Amp, 2);
    AddMenuItem(amp, L"Dynamic-XSPL", Quick::Amp, 3);
    auto loud = AddSubMenu(items, L"Loudness");
    AddMenuItem(loud, L"1 dB louder than normal playback", Quick::Loudness, 0);
    AddMenuItem(loud, L"2 dB louder", Quick::Loudness, 1);
    AddMenuItem(loud, L"3 dB louder", Quick::Loudness, 2);
    AddMenuItem(loud, L"Same loudness as normal playback", Quick::Loudness, 3);
    AddMenuItem(items, L"HQ processing (4x oversampled)", Quick::Hq);
    items.Append(wuxc::MenuFlyoutSeparator());
    AddMenuItem(items, L"Frequency curve", Quick::Spectrum);
    AddMenuItem(items, L"Crossfader", Quick::Fades);
    AddMenuItem(items, L"Beep sound", Quick::Beep);
    AddMenuItem(items, L"Output limiter", Quick::Limiter);
    g_menuOpening = g_menu.Opening([](wf::IInspectable const&, wf::IInspectable const&) { SyncMenu(); });
    SyncMenu();
    return g_menu;
}

void RemoveMenu() {
    if (!g_menu) {
        return;
    }
    try {
        g_menu.Hide();
    } catch (...) {
    }
    g_menu.Opening(g_menuOpening);
    if (g_menuEntries) {
        for (auto const& e : *g_menuEntries) {
            e.item.Click(e.token);
        }
    }
    g_menuEntries.reset();
    g_menu = nullptr;
}

void RemoveButton() {
    if (auto b = g_button.get()) {
        b.Click(g_clickToken);
        b.ClearValue(wux::UIElement::ContextFlyoutProperty());
        Detach(b);
    }
    RemoveMenu();
    g_button = nullptr;
    g_shownPower = -1;
}

void InsertButton(wux::FrameworkElement const& anchor) {
    auto parent = wuxm::VisualTreeHelper::GetParent(anchor);
    auto panel = parent ? parent.try_as<wuxc::Panel>() : nullptr;
    if (!panel || panel.try_as<wuxc::Grid>()) {
        if (!g_loggedAnchor) {
            g_loggedAnchor = true;
            Wh_Log(L"Power button: the captions button's parent is %s, not a stack of buttons",
                   parent ? winrt::get_class_name(parent).c_str() : L"(none)");
        }
        return;
    }
    uint32_t index = 0;
    if (!panel.Children().IndexOf(anchor, index)) {
        return;
    }

    wuxc::AppBarButton b;
    b.Name(kButtonName);
    try {
        b.Style(anchor.Style());
    } catch (...) {
        // The captions button's style is for its own class: keep the default.
    }
    b.Width(anchor.Width());
    b.Height(anchor.Height());
    b.MinWidth(anchor.MinWidth());
    b.MinHeight(anchor.MinHeight());
    b.Margin(anchor.Margin());
    b.VerticalAlignment(anchor.VerticalAlignment());
    if (auto c = anchor.try_as<wuxc::Control>()) {
        b.Padding(c.Padding());
        b.CornerRadius(c.CornerRadius());
    }
    if (auto a = anchor.try_as<wuxc::AppBarButton>()) {
        b.IsCompact(a.IsCompact());
        b.LabelPosition(a.LabelPosition());
    }
    std::wstring xaml =
        L"<PathIcon xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"HorizontalAlignment='Center' VerticalAlignment='Center' Data='";
    xaml += kLogo;
    xaml += L"'/>";
    b.Icon(wux::Markup::XamlReader::Load(xaml).as<wuxc::PathIcon>());
    g_clickToken = b.Click([](wf::IInspectable const&, wux::RoutedEventArgs const&) {
        DspSetMainPower(!DspMainPower());
        Refresh();
    });
    RemoveMenu();
    b.ContextFlyout(MakeMenu());
    panel.Children().InsertAt(index, b);
    g_button = winrt::make_weak(b);
    g_shownPower = -1;
    Refresh();
    Wh_Log(L"Power button added (%s, slot %u)", winrt::get_class_name(panel).c_str(), index);
}

void Invoke(wux::FrameworkElement const& el) {
    auto peer = wuxa::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(el);
    if (!peer) {
        return;
    }
    if (auto inv = peer.GetPattern(wuxa::Peers::PatternInterface::Invoke)
                       .try_as<wuxa::Provider::IInvokeProvider>()) {
        inv.Invoke();
    }
}

// One step of opening the Play queue: leave the full-window Now playing view
// first, then click Play queue until it shows as selected for 1.5 s (at a cold
// start the app may still restore its last page over it).
void QueueStep(Found const& f) {
    if (!g_queueLeftNowPlaying && f.exitNowPlaying && Shown(f.exitNowPlaying)) {
        g_queueLeftNowPlaying = true;
        Invoke(f.exitNowPlaying);
        Wh_Log(L"Play queue: left Now playing");
        return;
    }
    if (!f.queueItem) {
        return;
    }
    auto peer = wuxa::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(f.queueItem);
    if (!peer) {
        return;
    }
    // Navigation items offer Select (what a click does), not Invoke.
    auto sel = peer.GetPattern(wuxa::Peers::PatternInterface::SelectionItem)
                   .try_as<wuxa::Provider::ISelectionItemProvider>();
    bool selected = sel && sel.IsSelected();
    ULONGLONG now = GetTickCount64();
    if (selected) {
        if (!g_queueSelectedAt) {
            g_queueSelectedAt = now;
        } else if (now - g_queueSelectedAt >= 1500) {
            g_queueUntil = 0;
            Wh_Log(L"Play queue open");
        }
        return;
    }
    g_queueSelectedAt = 0;
    if (sel) {
        sel.Select();
    } else {
        Invoke(f.queueItem);
    }
    if (!g_queueClicked) {
        g_queueClicked = true;
        Wh_Log(L"Play queue: selecting");
    }
}

// The playback bar: the smallest element holding both the seek slider and the
// buttons (else the buttons' first ancestor about as wide as the window).
wux::FrameworkElement FindBar(Found const& f, wux::FrameworkElement const& content) {
    if (!f.anchor) return nullptr;
    std::vector<wux::DependencyObject> up;
    for (wux::DependencyObject o = f.anchor; o; o = wuxm::VisualTreeHelper::GetParent(o)) up.push_back(o);
    if (f.seekSlider) {
        for (wux::DependencyObject o = f.seekSlider; o; o = wuxm::VisualTreeHelper::GetParent(o)) {
            for (auto const& a : up) {
                if (a == o) return o.try_as<wux::FrameworkElement>();
            }
        }
    }
    for (auto const& a : up) {
        auto fe = a.try_as<wux::FrameworkElement>();
        if (fe && fe.ActualWidth() >= 0.8 * content.ActualWidth()) return fe;
    }
    return nullptr;
}

// The presenter of the Now playing view's content: the ContentPresenter
// beside the transport controls' own (TransportControlsPresenter, which
// holds the bar) in the player element's LayoutRoot. It comes with the bar.
wux::FrameworkElement NowPlayingHost(wux::FrameworkElement const& bar) {
    wux::DependencyObject controls{nullptr};
    for (wux::DependencyObject o = bar; o; o = wuxm::VisualTreeHelper::GetParent(o)) {
        if (auto fe = o.try_as<wux::FrameworkElement>(); fe && fe.Name() == L"TransportControlsPresenter") {
            controls = o;
            break;
        }
    }
    wux::DependencyObject root = controls ? wuxm::VisualTreeHelper::GetParent(controls) : nullptr;
    if (!root) return nullptr;
    int n = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < n; i++) {
        wux::DependencyObject c = wuxm::VisualTreeHelper::GetChild(root, i);
        if (c == controls) continue;
        if (auto p = c.try_as<wuxc::ContentPresenter>(); p && p.Name().empty()) return p;
    }
    return nullptr;
}

// The album art's box in the Now playing view: thumbnailContainer, a few
// levels into the presenter's content (its blurred cover isn't in it).
wux::FrameworkElement ArtBox(wux::DependencyObject const& host) {
    std::vector<std::pair<wux::DependencyObject, int>> down{{host, 0}};
    while (!down.empty()) {
        auto [o, d] = down.back();
        down.pop_back();
        if (auto fe = o.try_as<wux::FrameworkElement>(); fe && fe.Name() == L"thumbnailContainer") return fe;
        if (d >= 5) continue;
        int n = wuxm::VisualTreeHelper::GetChildrenCount(o);
        for (int i = n - 1; i >= 0; i--) down.push_back({wuxm::VisualTreeHelper::GetChild(o, i), d + 1});
    }
    return nullptr;
}

// Moves an element's bottom margin from what was added to the new amount
// (by the difference, so another copy's change in between survives).
void SetRoom(wux::FrameworkElement const& el, double& applied, double value) {
    if (value == applied) return;
    wux::Thickness m = el.Margin();
    m.Bottom = std::max(0.0, m.Bottom + value - applied);
    el.Margin(m);
    applied = value;
}

void ApplyRoom() {
    if (g_specNavHeld) {
        if (auto n = g_specNav.get()) SetRoom(n, g_specNavApplied, g_specNavAdded * g_roomShown);
    }
    if (g_specVisHeld) {
        if (auto v = g_specVis.get()) SetRoom(v, g_specVisApplied, g_specVisAdded * g_roomShown);
    }
    if (g_specImage) g_specImage.Opacity(g_roomShown);
}

// All the way out: nothing held.
void DropRoom() {
    g_specNavHeld = false;
    g_specVisHeld = false;
    g_specNavApplied = 0;
    g_specVisApplied = 0;
}

void StopRoomSlide() {
    if (!g_roomSliding) return;
    wuxm::CompositionTarget::Rendering(g_roomToken);
    g_roomSliding = false;
}

void RoomFrame() {
    if (g_stopping) {
        StopRoomSlide();
        return;
    }
    const double t = g_roomMs > 0 ? std::clamp((spectrum::detail::NowSec() - g_roomStart) * 1000 / g_roomMs, 0.0, 1.0) : 1.0;
    const double eased = 1 - (1 - t) * (1 - t) * (1 - t);  // fast, then settling
    g_roomShown = g_roomFrom + (g_roomTo - g_roomFrom) * eased;
    ApplyRoom();
    if (t >= 1) {
        StopRoomSlide();
        if (g_roomTo == 0) DropRoom();
    }
}

// Starts the room towards in (1) or out (0), from where it is.
void SlideRoom(double to) {
    if (g_roomTo == to && (g_roomSliding || g_roomShown == to)) return;
    g_roomFrom = g_roomShown;
    g_roomTo = to;
    g_roomMs = kRoomSlideMs * std::abs(to - g_roomFrom);
    g_roomStart = spectrum::detail::NowSec();
    if (!g_roomSliding) {
        g_roomToken = wuxm::CompositionTarget::Rendering([](wf::IInspectable const&, wf::IInspectable const&) {
            try {
                RoomFrame();
            } catch (...) {
            }
        });
        g_roomSliding = true;
    }
}

// slide: eased out (the strip turned off, the bar hidden); else at once (at
// unload).
void ReleaseRoom(bool slide) {
    if (slide) {
        SlideRoom(0);
        return;
    }
    StopRoomSlide();
    g_roomShown = g_roomFrom = g_roomTo = 0;
    ApplyRoom();
    DropRoom();
}

// The art's box given its part of the room, as far as the room is in.
void HoldArt(double h) {
    auto v = g_specVis.get();
    if (v && !g_specVisHeld) {
        g_specVisAdded = h;
        g_specVisApplied = 0;
        g_specVisHeld = true;
    }
    ApplyRoom();
}

// Makes room for the strip: the pages and the Now playing view end at its
// top, sliding up to it. An element held while the room is already in (the
// Now playing view replaced) gets it at once.
void HoldRoom(double barTop, double h, wux::FrameworkElement const& content) {
    auto n = g_specNav.get();
    if (n && !g_specNavHeld && n.IsLoaded()) {
        const double bottom = n.TransformToVisual(content).TransformPoint(wf::Point{0, 0}).Y + n.ActualHeight();
        g_specNavAdded = std::max(0.0, bottom - barTop) + h;  // also clears any part under the bar
        g_specNavApplied = 0;
        g_specNavHeld = true;
    }
    HoldArt(h);
    SlideRoom(1);
}

void StopArtWait() {
    if (!g_specVisWaiting) return;
    if (auto host = g_specVisHost.get()) host.LayoutUpdated(g_specVisWaitToken);
    g_specVisWaiting = false;
}

// The art's box, from the presenter: taken at once if it's there, else the
// moment a layout pass brings it (and held then, before it's drawn).
void FindArt() {
    if (g_specVis.get() || g_specVisWaiting) return;
    auto host = g_specVisHost.get();
    if (!host) return;
    if (auto box = ArtBox(host)) {
        g_specVis = winrt::make_weak(box);
        return;
    }
    g_specVisWaitToken = host.LayoutUpdated([](wf::IInspectable const&, wf::IInspectable const&) {
        try {
            auto host = g_specVisHost.get();
            auto box = host ? ArtBox(host) : nullptr;
            if (!box) return;
            StopArtWait();
            g_specVis = winrt::make_weak(box);
            if (g_specPopup) HoldArt(spectrum::detail::kStripHeightDip);
        } catch (...) {
        }
    });
    g_specVisWaiting = true;
}

void RemoveStrip(bool slide) {
    StopArtWait();
    ReleaseRoom(slide);
    if (g_specTimer) {
        g_specTimer.Stop();
        g_specTimer.Tick(g_specTickToken);
    }
    if (g_specPopup) {
        g_specPopup.IsOpen(false);
        g_specPopup.Child(nullptr);
    }
    g_specTimer = nullptr;
    g_specPopup = nullptr;
    g_specImage = nullptr;
    g_specBitmap = nullptr;
    g_specSeq = 0;
    spectrum::detail::g_embedW = 0;
    spectrum::detail::g_embedH = 0;
}

// Puts the strip just above the playback bar, as wide as the bar; hides it
// when the bar isn't showing (full-screen video) or the window is too small.
void PlaceStrip() {
    auto bar = g_specBar.get();
    auto window = wux::Window::Current();
    auto content = window ? window.Content().try_as<wux::FrameworkElement>() : nullptr;
    const double h = spectrum::detail::kStripHeightDip;
    bool show = bar && content && bar.IsLoaded() && Shown(bar);
    wf::Point at{};
    double w = 0;
    if (show) {
        at = bar.TransformToVisual(content).TransformPoint(wf::Point{0, 0});
        w = bar.ActualWidth();
        show = w >= 200 && at.Y - h >= 48;
    }
    if (!show) {
        ReleaseRoom(true);
        if (g_specPopup.IsOpen()) g_specPopup.IsOpen(false);
        spectrum::detail::g_embedW = 0;
        spectrum::detail::g_embedH = 0;
        return;
    }
    HoldRoom(at.Y, h, content);
    if (!g_specPopup.IsOpen()) {
        // Coming (back) on: its last picture from before isn't shown again
        // (the analyzer is stopped while it's away, so nothing's writing).
        auto& e = spectrum::detail::g_embed;
        AcquireSRWLockExclusive(&e.lock);
        e.w = 0;
        e.h = 0;
        ReleaseSRWLockExclusive(&e.lock);
        g_specImage.Source(nullptr);
        g_specBitmap = nullptr;
    }
    const double scale = winrt::Windows::Graphics::Display::DisplayInformation::GetForCurrentView()
                             .RawPixelsPerViewPixel();
    g_specPopup.HorizontalOffset(at.X);
    g_specPopup.VerticalOffset(at.Y - h);
    g_specImage.Width(w);
    g_specImage.Height(h);
    spectrum::detail::g_embedDpi = std::max(48, (int)std::lround(96 * scale));
    spectrum::detail::g_embedW = std::max(1, (int)std::lround(w * scale));
    spectrum::detail::g_embedH = std::max(1, (int)std::lround(h * scale));
    if (!g_specPopup.IsOpen()) g_specPopup.IsOpen(true);
}

// Shows the analyzer's newest frame.
void CopyFrame() {
    auto& e = spectrum::detail::g_embed;
    int w = 0, h = 0;
    bool fresh = false;
    AcquireSRWLockShared(&e.lock);
    if (e.seq != g_specSeq && e.w > 0 && e.h > 0) {
        try {
            g_specPixels.assign(e.px.begin(), e.px.end());
            w = e.w;
            h = e.h;
            g_specSeq = e.seq;
            fresh = true;
        } catch (...) {
        }
    }
    ReleaseSRWLockShared(&e.lock);
    if (!fresh) return;
    if (!g_specBitmap || g_specBitmap.PixelWidth() != w || g_specBitmap.PixelHeight() != h) {
        g_specBitmap = wuxm::Imaging::WriteableBitmap(w, h);
        g_specImage.Source(g_specBitmap);
    }
    auto buf = g_specBitmap.PixelBuffer();
    const size_t bytes = g_specPixels.size() * sizeof(uint32_t);
    if (buf.Capacity() < bytes) return;
    std::memcpy(buf.data(), g_specPixels.data(), bytes);
    buf.Length((uint32_t)bytes);
    g_specBitmap.Invalidate();
}

void StripTick() {
    if (g_stopping || !g_specPopup) return;
    try {
        PlaceStrip();
        if (g_specPopup && g_specPopup.IsOpen()) CopyFrame();
    } catch (winrt::hresult_error const& e) {
        static bool logged = false;
        if (!logged) {
            logged = true;
            Wh_Log(L"Spectrum strip error %08X: %s", (unsigned)e.code(), e.message().c_str());
        }
    } catch (...) {
    }
}

void MakeStrip() {
    wuxc::Image img;
    img.Opacity(g_roomShown);  // fades in as the room slides in
    img.Stretch(wuxm::Stretch::Fill);
    img.IsHitTestVisible(false);
    wuxa::AutomationProperties::SetName(img, L"Frequency curve");
    wuxc::Primitives::Popup popup;
    popup.Child(img);
    popup.IsHitTestVisible(false);
    popup.IsLightDismissEnabled(false);
    wux::DispatcherTimer timer;
    timer.Interval(std::chrono::milliseconds(spectrum::detail::kTimerMs));
    g_specTickToken = timer.Tick([](wf::IInspectable const&, wf::IInspectable const&) { StripTick(); });
    g_specImage = img;
    g_specPopup = popup;
    g_specTimer = timer;
    timer.Start();
    Wh_Log(L"Spectrum: strip above the playback controls");
}

// Hands the player's theme and accent colours to the strip's renderer.
void StripTheme(wux::FrameworkElement const& el) {
    const bool dark = el.ActualTheme() != wux::ElementTheme::Light;
    auto res = wux::Application::Current().Resources();
    auto color = [&res](PCWSTR key, uint32_t fallback) -> uint32_t {
        if (auto v = res.TryLookup(winrt::box_value(key))) {
            if (auto c = v.try_as<winrt::Windows::Foundation::IReference<winrt::Windows::UI::Color>>()) {
                auto k = c.Value();
                return (uint32_t)k.R << 16 | (uint32_t)k.G << 8 | k.B;
            }
        }
        return fallback;
    };
    spectrum::detail::g_embedAccent = color(L"SystemAccentColor", 0x0078D7);
    spectrum::detail::g_embedAccentText =
        color(dark ? L"SystemAccentColorLight2" : L"SystemAccentColorDark1", dark ? 0x99EBFF : 0x005A9E);
    spectrum::detail::g_embedTheme = dark ? 1 : 2;
}

// Takes the button, its menu and the strip out (at unload).
void ReleaseUi() {
    RemoveButton();
    RemoveStrip(false);
    g_specBar = nullptr;
    g_specNav = nullptr;
    g_specVis = nullptr;
    g_specVisHost = nullptr;
}

void UiPass() {
    if (g_queueRestart.exchange(false)) {
        g_queueSelectedAt = 0;
        g_queueLeftNowPlaying = false;
        g_queueClicked = false;
    }
    bool want = ShowButtonSetting();
    bool queue = GetTickCount64() < g_queueUntil.load();
    auto b = g_button.get();
    if (!want && b) {
        RemoveButton();
        b = nullptr;
    }
    bool buttonOk = b && b.IsLoaded();
    bool spec = g_spectrumOn.load();
    if (!spec && g_specPopup) {
        RemoveStrip(true);
    }
    auto bar = g_specBar.get();
    bool barOk = bar && bar.IsLoaded();
    if (g_specVisHeld && !g_specVis.get()) {  // replaced: hold the new one
        g_specVisHeld = false;
        g_specVisApplied = 0;
    }
    if ((want && !buttonOk) || queue || (spec && !barOk)) {
        auto window = wux::Window::Current();
        auto content = window ? window.Content() : nullptr;
        if (!content) {
            if (!(g_waitLogged & 1)) {
                g_waitLogged |= 1;
                Wh_Log(L"UI: no window content yet");
            }
            return;
        }
        Found f;
        Walk(content, f);
        if (want && !buttonOk) {
            RemoveButton();
            for (auto const& old : f.mine) {
                Detach(old);  // left behind by an earlier load of the mod
            }
            if (f.anchor) {
                InsertButton(f.anchor);
            } else if (!(g_waitLogged & 2)) {
                g_waitLogged |= 2;
                Wh_Log(L"UI: no captions button yet (%s)", winrt::get_class_name(content).c_str());
            }
        }
        if (queue) {
            QueueStep(f);
        }
        if (spec && !barOk) {
            if (auto fe = content.try_as<wux::FrameworkElement>()) {
                if (auto nb = FindBar(f, fe)) g_specBar = winrt::make_weak(nb);
            }
            if (f.nav && !g_specNavHeld) g_specNav = winrt::make_weak(f.nav);
        }
    }
    // The presenter from the bar, a few steps up and across; the art's box
    // in it (see FindArt).
    if (spec && !g_specVis.get()) {
        if (!g_specVisHost.get()) {
            // A wait for the art's box went away with the presenter it was
            // on, handler and all: the next presenter gets a wait of its own.
            g_specVisWaiting = false;
            if (auto nb = g_specBar.get()) {
                if (auto host = NowPlayingHost(nb)) {
                    g_specVisHost = winrt::make_weak(host);
                } else if (!(g_waitLogged & 4)) {
                    g_waitLogged |= 4;
                    Wh_Log(L"Spectrum: no presenter for the Now playing view; its album art stays put");
                }
            }
        }
        FindArt();
    }
    if (spec && g_specBar.get()) {
        StripTheme(g_specBar.get());
        if (!g_specPopup) MakeStrip();
    }
    Refresh();
}

void Tick() {
    if (g_stopping.load()) {
        return;
    }
    if (!RunOnUi([] { UiPass(); })) {
        static bool logged = false;
        if (!logged) {
            logged = true;
            Wh_Log(L"UI: no player window yet");
        }
    }
}

LRESULT CALLBACK CommandProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case kMsgOpenPlayQueue:
            Wh_Log(L"Play queue requested");
            g_queueRestart = true;
            g_queueUntil = GetTickCount64() + 20000;
            SetTimer(hwnd, 2, 150, nullptr);
            return 0;
        case kMsgReload:
            LoadSettings();
            ConfigureSpectrum();
            Tick();
            return 0;
        case WM_TIMER:
            if (wp == 2 && GetTickCount64() >= g_queueUntil.load()) {
                KillTimer(hwnd, 2);
            }
            Tick();
            return 0;
        case kMsgShutdown:
            // RunOnUi returns once the button, its menu and the strip are out.
            g_stopping = true;
            if (!RunOnUi([] { ReleaseUi(); })) {
                Wh_Log(L"UI: the player's window is gone, nothing to take out");
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI AgentThread(void*) {
    HINSTANCE self = spectrum::detail::ModuleInstance();
    WNDCLASSW wc{};
    wc.lpfnWndProc = CommandProc;
    wc.hInstance = self;
    wc.lpszClassName = kCommandClass;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"No command window class (%u)", GetLastError());
        return 0;
    }
    HWND hwnd = CreateWindowExW(0, kCommandClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, self, nullptr);
    if (!hwnd) {
        Wh_Log(L"No command window (%u)", GetLastError());
        UnregisterClassW(kCommandClass, self);
        return 0;
    }
    g_window = hwnd;
    // Stop() may have run before the window existed: then it couldn't post.
    if (g_stopping.load()) {
        PostMessageW(hwnd, kMsgShutdown, 0, 0);
    }
    SetTimer(hwnd, 1, 1000, nullptr);
    Tick();
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        DispatchMessageW(&m);
    }
    g_window = nullptr;
    DestroyWindow(hwnd);
    UnregisterClassW(kCommandClass, self);
    return 0;
}

void Start() {
    if (spectrum::detail::GetHost() == spectrum::detail::Host::Uwp) {
        g_thread = CreateThread(nullptr, 0, AgentThread, nullptr, 0, nullptr);
    }
}

void Stop() {
    if (!g_thread) {
        return;
    }
    // The thread posts kMsgShutdown to itself if its window comes after this.
    g_stopping = true;
    if (HWND w = g_window.load()) {
        PostMessageW(w, kMsgShutdown, 0, 0);
    }
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

}  // namespace ui

// ---------------------------------------------------------------------------
// Classic Windows Media Player's power button (wmplayer.exe only)
//
// The new Media Player's Windhawk logo, just right of the volume slider: lit
// when Main power is on, faded when off. A click switches Main power, a
// right-click opens the same quick settings as in the new Media Player.
//
// WMP draws its control bar itself (no window per control, and accessibility
// only reports the whole bar), so the button is a small layered window owned
// by the player's main window: always just above it, hidden with it when it
// is minimized. It goes by the bar's layout: the transport controls are
// centered, and their rounded frame ends 200 px (at 100%) right of the
// center, its middle 34 px above the window's bottom edge.
//
// It's made, runs and goes on the player's own UI thread: owned by a window
// of another thread, it would tie the two threads' input together (as
// AttachThreadInput does). It's per-monitor DPI aware whatever the player is
// (DpiScope), so all sizes are physical pixels.
// ---------------------------------------------------------------------------

namespace wmpbutton {

constexpr wchar_t kClass[] = L"MediaPlayerDsp.WmpButton";
constexpr UINT_PTR kTimer = 1;
constexpr int kPillRight = 200;          // the controls' frame: right edge, from the center
constexpr int kPillMidFromBottom = 34;   // and its middle, from the bottom edge
constexpr int kGap = 6, kSize = 28, kLogoBox = 18;
constexpr int kMinWidth = 560;           // narrower: WMP lays its bar out differently
constexpr COLORREF kBlue = RGB(8, 108, 212);  // WMP's own control glyphs

SRWLOCK g_attachLock = SRWLOCK_INIT;  // making the button, against unloading
std::atomic<bool> g_quit{false};      // the mod is unloading
std::atomic<HWND> g_player{nullptr};  // the WMPlayerApp window that has the button
std::atomic<int> g_busy{0};           // the mod's own callbacks now running (Busy)

// The player's UI thread only.
bool g_ready = false;  // libraries loaded and window class registered
HWND g_hwnd = nullptr;
HWND g_tip = nullptr;
HWINEVENTHOOK g_hook = nullptr;
HMODULE g_comctl = nullptr;
HMODULE g_dwm = nullptr;
using DwmGetFn = HRESULT(WINAPI*)(HWND, DWORD, void*, DWORD);
DwmGetFn g_dwmGet = nullptr;
HMODULE g_shcore = nullptr;
using DpiFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
DpiFn g_getDpi = nullptr;  // GetDpiForMonitor
bool g_hover = false, g_pressed = false;
int g_look = -1;   // what the window shows: bit 0 on, bit 1 hover, bit 2 pressed, size << 3
int g_tipOn = -1;  // what the tooltip says
bool g_loggedPlace = false;
RECT g_at{};

// Physical pixels for the calls in its scope, whatever the player's thread
// uses, and for a window created in it.
struct DpiScope {
    DPI_AWARENESS_CONTEXT was = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ~DpiScope() {
        if (was) SetThreadDpiAwarenessContext(was);
    }
};

struct FindCtx {
    DWORD pid;
    HWND found;
};

// Held by the window procedure and the event callback while they run.
struct Busy {
    Busy() { ++g_busy; }
    ~Busy() { --g_busy; }
};

bool IsPlayerWindow(HWND h) {
    wchar_t cls[32];
    return GetClassNameW(h, cls, 32) && wcscmp(cls, L"WMPlayerApp") == 0;
}

// A named function: 32-bit callbacks are stdcall, which lambdas aren't.
BOOL CALLBACK FindWmpProc(HWND h, LPARAM lp) {
    auto* c = reinterpret_cast<FindCtx*>(lp);
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != c->pid || !IsPlayerWindow(h)) return TRUE;
    c->found = h;
    return IsWindowVisible(h) ? FALSE : TRUE;  // a visible one ends the search
}

HWND FindWmp() {
    FindCtx c{GetCurrentProcessId(), nullptr};
    EnumWindows(FindWmpProc, reinterpret_cast<LPARAM>(&c));
    return c.found;
}

bool IsCloaked(HWND h) {
    DWORD cloaked = 0;
    return g_dwmGet && SUCCEEDED(g_dwmGet(h, 14 /* DWMWA_CLOAKED */, &cloaked, sizeof cloaked)) && cloaked;
}

// The visible frame (without the invisible resize borders), physical pixels.
bool FrameRect(HWND h, RECT* r) {
    if (g_dwmGet && SUCCEEDED(g_dwmGet(h, 9 /* DWMWA_EXTENDED_FRAME_BOUNDS */, r, sizeof *r)) &&
        r->right > r->left && r->bottom > r->top)
        return true;
    return GetWindowRect(h, r) != FALSE;
}

// WMP is scaled to its monitor's DPI whatever its own DPI awareness.
UINT MonitorDpi(const RECT& r) {
    UINT x = 96, y = 96;
    if (g_getDpi && SUCCEEDED(g_getDpi(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), 0 /* effective */, &x, &y)) &&
        x)
        return x;
    return 96;
}

// Where the button goes (see above); false when it shouldn't show.
bool Place(RECT* at) {
    HWND p = g_player;
    if (!p || !IsWindow(p) || !IsWindowVisible(p) || IsIconic(p) || IsCloaked(p)) return false;
    RECT fr{};
    if (!FrameRect(p, &fr)) return false;
    const UINT dpi = MonitorDpi(fr);
    auto S = [dpi](int v) { return MulDiv(v, static_cast<int>(dpi), 96); };
    if (fr.right - fr.left < S(kMinWidth)) return false;
    const int size = S(kSize);
    const int left = (fr.left + fr.right) / 2 + S(kPillRight) + S(kGap);
    const int top = fr.bottom - 1 - S(kPillMidFromBottom) - size / 2;
    *at = RECT{left, top, left + size, top + size};
    return true;
}

// ui::kLogo (a XAML path: F, M, L, C and Z) as a GDI path, k pixels a unit.
void LogoPath(HDC dc, double k, double ox, double oy) {
    const wchar_t* p = ui::kLogo;
    auto skip = [&p] {
        while (*p == L' ' || *p == L',') ++p;
    };
    auto num = [&](double& out) {
        skip();
        wchar_t* end = nullptr;
        out = wcstod(p, &end);
        if (end == p) return false;
        p = end;
        return true;
    };
    auto pt = [&](double x, double y) {
        return POINT{static_cast<LONG>(std::lround(x * k + ox)), static_cast<LONG>(std::lround(y * k + oy))};
    };
    BeginPath(dc);
    wchar_t cmd = 0;
    for (;;) {
        skip();
        if (!*p) break;
        if ((*p >= L'A' && *p <= L'Z') || (*p >= L'a' && *p <= L'z')) {
            cmd = *p++;
            if (cmd == L'F') {
                double rule;
                num(rule);  // F1: nonzero, the fill mode set below
                continue;
            }
            if (cmd == L'Z') {
                CloseFigure(dc);
                continue;
            }
        }
        double v[6];
        if (cmd == L'M' || cmd == L'L') {
            if (!num(v[0]) || !num(v[1])) break;
            POINT q = pt(v[0], v[1]);
            if (cmd == L'M') {
                MoveToEx(dc, q.x, q.y, nullptr);
                cmd = L'L';  // more points after M are lines
            } else {
                LineTo(dc, q.x, q.y);
            }
        } else if (cmd == L'C') {
            bool ok = true;
            for (double& d : v) ok = ok && num(d);
            if (!ok) break;
            const POINT q[3] = {pt(v[0], v[1]), pt(v[2], v[3]), pt(v[4], v[5])};
            PolyBezierTo(dc, q, 3);
        } else {
            break;
        }
    }
    EndPath(dc);
}

// The button's pixels, premultiplied BGRA: the logo (lit or faded) over a
// see-through square, a soft circle behind it under the pointer. Alpha is at
// least 1 everywhere, so the whole square takes the mouse.
std::vector<uint32_t> Draw(int size, bool on, bool hover, bool pressed) {
    constexpr int ss = 4;  // supersampling: GDI paths have no anti-aliasing
    const int big = size * ss;
    std::vector<uint32_t> out(static_cast<size_t>(size) * size, 0x01000000u);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = big;
    bi.bmiHeader.biHeight = -big;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bmp = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (!bmp || !bits) {
        if (bmp) DeleteObject(bmp);
        if (dc) DeleteDC(dc);
        return out;
    }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    memset(bits, 0, static_cast<size_t>(big) * big * 4);
    const double box = static_cast<double>(kLogoBox) * size / kSize * ss;
    const double o = (big - box) / 2;
    LogoPath(dc, box / 16, o, o);
    SetPolyFillMode(dc, WINDING);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(WHITE_BRUSH));
    FillPath(dc);
    SelectObject(dc, oldBrush);
    GdiFlush();
    const auto* px = static_cast<const uint32_t*>(bits);
    const double half = size / 2.0;
    const double bgLevel = pressed ? 0.16 : hover ? 0.09 : 0.0;
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            int cover = 0, inCircle = 0;
            for (int sy = 0; sy < ss; ++sy)
                for (int sx = 0; sx < ss; ++sx) {
                    if (px[static_cast<size_t>(y * ss + sy) * big + x * ss + sx] & 0xFF) ++cover;
                    const double dx = x + (sx + 0.5) / ss - half, dy = y + (sy + 0.5) / ss - half;
                    if (dx * dx + dy * dy <= half * half) ++inCircle;
                }
            const double logo = cover / double(ss * ss) * (on ? 1.0 : 0.35);
            const double bg = inCircle / double(ss * ss) * bgLevel;  // black: adds no colour
            const double a = std::max(logo + bg * (1 - logo), 1 / 255.0);
            auto ch = [](double v) { return static_cast<uint32_t>(std::lround(std::clamp(v, 0.0, 1.0) * 255)); };
            out[static_cast<size_t>(y) * size + x] = ch(a) << 24 | ch(GetRValue(kBlue) / 255.0 * logo) << 16 |
                                                     ch(GetGValue(kBlue) / 255.0 * logo) << 8 |
                                                     ch(GetBValue(kBlue) / 255.0 * logo);
        }
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
    return out;
}

void Paint(const RECT& at, int look) {
    const int size = at.right - at.left;
    const std::vector<uint32_t> px = Draw(size, look & 1, look & 2, look & 4);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP bmp = mem ? CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (bmp && bits) {
        memcpy(bits, px.data(), px.size() * 4);
        HGDIOBJ old = SelectObject(mem, bmp);
        POINT pos{at.left, at.top}, src{0, 0};
        SIZE sz{size, size};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_hwnd, screen, &pos, &sz, mem, &src, 0, &bf, ULW_ALPHA);
        SelectObject(mem, old);
    }
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

void SetTip(bool on) {
    if (!g_tip || g_tipOn == static_cast<int>(on)) return;
    g_tipOn = on;
    TOOLINFOW ti{};
    ti.cbSize = TTTOOLINFOW_V2_SIZE;
    ti.hwnd = g_hwnd;
    ti.uId = reinterpret_cast<UINT_PTR>(g_hwnd);
    ti.lpszText = const_cast<LPWSTR>(on ? L"Media Player DSP: on\nRight-click for quick settings"
                                        : L"Media Player DSP: off\nRight-click for quick settings");
    SendMessageW(g_tip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
}

void Refresh() {
    if (!g_hwnd) return;
    DpiScope dpi;
    RECT at{};
    if (!ui::ShowButtonSetting() || !Place(&at)) {
        if (IsWindowVisible(g_hwnd)) ShowWindow(g_hwnd, SW_HIDE);
        g_hover = g_pressed = false;
        return;
    }
    const bool on = DspMainPower();
    SetTip(on);
    const int look = (on ? 1 : 0) | (g_hover ? 2 : 0) | (g_pressed ? 4 : 0) | (at.right - at.left) << 3;
    if (look != g_look) {
        Paint(at, look);  // also moves it
        g_look = look;
    } else if (!EqualRect(&at, &g_at)) {
        SetWindowPos(g_hwnd, nullptr, at.left, at.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    g_at = at;
    if (!IsWindowVisible(g_hwnd)) ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
    if (!g_loggedPlace) {
        g_loggedPlace = true;
        Wh_Log(L"WMP button at %ld,%ld (%ld px)", at.left, at.top, at.right - at.left);
    }
}

// A quick setting from the menu, applied here as a settings change would be.
void Apply(Quick q, int value) {
    const int now = ui::QuickNow(q);
    const int next = value < 0 ? !now : value;
    if (q == Quick::Power) {
        DspSetMainPower(next != 0);
        return;
    }
    if (next == now) return;  // the choice already in use
    SaveQuick(q, next);
    Wh_Log(L"Quick setting %s = %d (WMP menu)", kQuickNames[static_cast<int>(q)], next);
    LoadSettings();
    ConfigureSpectrum();
}

void ShowMenu() {
    if (g_quit.load()) return;  // the mod is unloading
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    // Command ids: 1 + quick * 16 + (value + 1); value -1 is an on/off item.
    auto add = [](HMENU m, PCWSTR text, Quick q, int value = -1) {
        const int now = ui::QuickNow(q);
        MENUITEMINFOW mi{};
        mi.cbSize = sizeof mi;
        mi.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_STRING;
        mi.fType = value < 0 ? MFT_STRING : MFT_RADIOCHECK;
        mi.fState = (value < 0 ? now != 0 : now == value) ? MFS_CHECKED : 0;
        mi.wID = 1 + static_cast<UINT>(q) * 16 + static_cast<UINT>(value + 1);
        mi.dwTypeData = const_cast<LPWSTR>(text);
        InsertMenuItemW(m, GetMenuItemCount(m), TRUE, &mi);
    };
    auto sub = [menu](PCWSTR text) {
        HMENU m = CreatePopupMenu();
        AppendMenuW(menu, MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(m), text);
        return m;
    };
    add(menu, L"Main power", Quick::Power);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    HMENU fx = sub(L"Active FX");
    add(fx, L"AudiophileX", Quick::Fx, static_cast<int>(Fx::Apx));
    add(fx, L"PowerFX", Quick::Fx, static_cast<int>(Fx::PowerFx));
    add(fx, L"Studio Sound FX", Quick::Fx, static_cast<int>(Fx::StudioSound));
    add(fx, L"(none)", Quick::Fx, static_cast<int>(Fx::None));
    HMENU amp = sub(L"Amp selection");
    add(amp, L"Natural", Quick::Amp, 0);
    add(amp, L"Reference", Quick::Amp, 1);
    add(amp, L"Euphonic", Quick::Amp, 2);
    add(amp, L"Dynamic-XSPL", Quick::Amp, 3);
    HMENU loud = sub(L"Loudness");
    add(loud, L"1 dB louder than normal playback", Quick::Loudness, 0);
    add(loud, L"2 dB louder", Quick::Loudness, 1);
    add(loud, L"3 dB louder", Quick::Loudness, 2);
    add(loud, L"Same loudness as normal playback", Quick::Loudness, 3);
    add(menu, L"HQ processing (4x oversampled)", Quick::Hq);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    // No Frequency curve: it is the new Media Player's only.
    add(menu, L"Crossfader", Quick::Fades);
    add(menu, L"Beep sound", Quick::Beep);
    add(menu, L"Output limiter", Quick::Limiter);
    // A menu closes on an outside click only while its window is in front.
    // Unloading while it's open closes it (Stop).
    SetForegroundWindow(g_hwnd);
    const UINT cmd = static_cast<UINT>(TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_LEFTALIGN | TPM_NONOTIFY, g_at.left,
        g_at.top, g_hwnd, nullptr));
    PostMessageW(g_hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);  // and its submenus
    if (HWND player = g_player.load()) SetForegroundWindow(player);
    if (cmd) Apply(static_cast<Quick>((cmd - 1) / 16), static_cast<int>((cmd - 1) % 16) - 1);
    Refresh();
}

LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    Busy busy;
    switch (msg) {
        case WM_TIMER:
            if (wp != kTimer) break;
            Refresh();
            return 0;
        case WM_NCDESTROY:
            // Removed by the mod, or gone with the player's window, which owns
            // it (and it owns the tooltip).
            if (g_hook) UnhookWinEvent(g_hook);
            g_hook = nullptr;
            g_tip = g_hwnd = nullptr;
            g_look = g_tipOn = -1;
            g_hover = g_pressed = false;
            g_player = nullptr;
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (!g_hover) {
                g_hover = true;
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                Refresh();
            }
            return 0;
        case WM_MOUSELEAVE:
            g_hover = false;
            Refresh();
            return 0;
        case WM_LBUTTONDOWN:
            g_pressed = true;
            SetCapture(h);
            Refresh();
            return 0;
        case WM_LBUTTONUP: {
            const bool was = g_pressed;
            g_pressed = false;
            ReleaseCapture();
            RECT rc{};
            GetClientRect(h, &rc);
            const POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
            if (was && PtInRect(&rc, pt)) DspSetMainPower(!DspMainPower());
            Refresh();
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (g_pressed) {
                g_pressed = false;
                Refresh();
            }
            return 0;
        case WM_RBUTTONUP:
            ShowMenu();
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void CALLBACK OnPlayerMoved(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    Busy busy;
    if (hwnd == g_player && idObject == OBJID_WINDOW && idChild == CHILDID_SELF) Refresh();
}

void LoadLibraries() {
    g_dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_dwm)
        g_dwmGet = reinterpret_cast<DwmGetFn>(reinterpret_cast<void*>(GetProcAddress(g_dwm, "DwmGetWindowAttribute")));
    g_shcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_shcore)
        g_getDpi = reinterpret_cast<DpiFn>(reinterpret_cast<void*>(GetProcAddress(g_shcore, "GetDpiForMonitor")));
    // The tooltip class (comctl32 is already in WMP's process).
    g_comctl = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_comctl) {
        using InitFn = BOOL(WINAPI*)(const INITCOMMONCONTROLSEX*);
        auto init = reinterpret_cast<InitFn>(reinterpret_cast<void*>(GetProcAddress(g_comctl, "InitCommonControlsEx")));
        INITCOMMONCONTROLSEX icc{sizeof icc, ICC_WIN95_CLASSES};
        if (init) init(&icc);
    }
}

void FreeLibraries() {
    if (g_comctl) FreeLibrary(g_comctl);
    g_dwmGet = nullptr;
    if (g_dwm) FreeLibrary(g_dwm);
    g_getDpi = nullptr;
    if (g_shcore) FreeLibrary(g_shcore);
    g_comctl = g_dwm = g_shcore = nullptr;
}

bool Prepare() {
    if (g_ready) return true;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof wc;
    wc.lpfnWndProc = Proc;
    wc.hInstance = spectrum::detail::ModuleInstance();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);  // as WMP's own buttons
    wc.lpszClassName = kClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"WMP button: RegisterClassEx failed (%lu)", GetLastError());
        return false;
    }
    LoadLibraries();
    return g_ready = true;
}

void CreateButton(HWND player) {
    DpiScope dpi;
    HINSTANCE self = spectrum::detail::ModuleInstance();
    // Owned by the player: always above it, hidden while it's minimized.
    g_hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass, L"Media Player DSP",
                             WS_POPUP, 0, 0, 1, 1, player, nullptr, self, nullptr);
    if (!g_hwnd) {
        Wh_Log(L"WMP button: CreateWindowEx failed (%lu)", GetLastError());
        return;
    }
    g_player = player;
    g_tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
                            CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, g_hwnd, nullptr, self,
                            nullptr);
    if (g_tip) {
        TOOLINFOW ti{};
        ti.cbSize = TTTOOLINFOW_V2_SIZE;
        ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
        ti.hwnd = g_hwnd;
        ti.uId = reinterpret_cast<UINT_PTR>(g_hwnd);
        ti.lpszText = const_cast<LPWSTR>(L"Media Player DSP");
        SendMessageW(g_tip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
        SendMessageW(g_tip, TTM_SETMAXTIPWIDTH, 0, 600);  // lets the text break at \n
    }
    // Follows the player's moves. Out of context, so its calls come from this
    // thread's message loop. Not a subclass of the player's window: that would
    // leave the mod's code under WMP's own nested message loops (a window
    // drag, its menus), where it can't unload. The timer covers the rest: the
    // window shown, minimized or cloaked, a DPI change, Main power switched in
    // Windhawk.
    g_hook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, OnPlayerMoved,
                             GetCurrentProcessId(), GetCurrentThreadId(), WINEVENT_OUTOFCONTEXT);
    SetTimer(g_hwnd, kTimer, 250, nullptr);
    Refresh();
}

// On the player window's thread. The lock is only taken when it's free: held,
// the mod is unloading, or this thread is making the button already.
void Attach(HWND player) {
    if (!TryAcquireSRWLockExclusive(&g_attachLock)) return;
    if (!g_quit.load() && !g_player.load() && Prepare()) CreateButton(player);
    ReleaseSRWLockExclusive(&g_attachLock);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND h = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                      instance, param);
    if (h && !(style & WS_CHILD) && IsPlayerWindow(h)) Attach(h);
    return h;
}

// Wh_ModInit: a player that's still to open its window.
void Start() {
    if (spectrum::detail::GetHost() != spectrum::detail::Host::Wmp) return;
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original))
        Wh_Log(L"WMP button: can't hook CreateWindowExW");
}

// Wh_ModAfterInit, with the hook in place: a player that's already open.
void AttachToOpenPlayer() {
    if (spectrum::detail::GetHost() != spectrum::detail::Host::Wmp) return;
    if (HWND player = FindWmp()) ui::RunOnWindowThread(player, [player] { Attach(player); });
}

void Stop() {
    if (spectrum::detail::GetHost() != spectrum::detail::Host::Wmp) return;
    AcquireSRWLockExclusive(&g_attachLock);
    g_quit = true;  // no button is made from here on
    ReleaseSRWLockExclusive(&g_attachLock);
    // Removed on its own thread, and not while one of its callbacks runs
    // further up that thread's stack: with the quick settings open, the menu
    // is closed first, and ShowMenu returns before the next try.
    for (HWND player; (player = g_player.load()) && IsWindow(player);) {
        bool gone = false;
        ui::RunOnWindowThread(player, [&gone] {
            if (g_busy.load()) {
                EndMenu();
                return;
            }
            if (g_tip) DestroyWindow(g_tip);
            g_tip = nullptr;
            if (g_hwnd) DestroyWindow(g_hwnd);  // WM_NCDESTROY clears the rest
            gone = true;
        });
        if (gone) break;
        Sleep(10);
    }
    while (g_busy.load()) Sleep(1);  // the player closing just now
    if (g_ready) UnregisterClassW(kClass, spectrum::detail::ModuleInstance());
    g_ready = false;
    FreeLibraries();
}

}  // namespace wmpbutton

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    LoadSettings();
    if (!HookWasapi()) {
        return FALSE;
    }
    events::Start();
    ConfigureSpectrum();
    ui::Start();
    wmpbutton::Start();
    return TRUE;
}

void Wh_ModAfterInit() {
    wmpbutton::AttachToOpenPlayer();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    wmpbutton::Stop();
    ui::Stop();
    events::Stop();
    spectrum::Shutdown();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ConfigureSpectrum();
}

#endif  // MPDSP_OFFLINE
