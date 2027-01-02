# ixi audio — JUCE app guide

How ixi audio's native apps are built, so that every new app starts from the same decisions and
all of them look, behave, build and ship the same way. Written from **Slicer**
([enrike/Slicer](https://github.com/enrike/Slicer)) and **Lauki** ([enrike/Lauki](https://github.com/enrike/Lauki)).

**For Claude sessions:** read this whole file before starting a new app, and copy the
"Working rules" into the new repo's `CLAUDE.md`. **Reuse the files in [`templates/`](templates/)**
(CLAUDE.md, CI, look and feel, Session section, standalone, state lock, test host, scripts…) instead of
writing them again: it saves time and keeps the apps identical. When a new decision is taken in any app, send it
to the guide session, the only one that edits this repo (§1).

> Status: written from Slicer and Lauki, reviewed by both sessions; open questions decided by the user.

## The common line comes first

**All the apps follow one common line, as far as each one allows** (owner, 24 Dec 2026). They are one family: whoever knows
one must feel at home in the others, and a fix made in one must serve all. It is very important, and it is easy to break
without noticing, because each app is developed in its own session and none sees what the others do. So take care with **every**
change, however small:

1. **Before**: does this guide describe it? Does another app already do it? Look here and in the other apps' code, not from memory.
   If so, do it the same way: same names, texts, sizes, colours, shortcuts, behaviour, session format and code.
2. **While doing it**: if you are about to write your own version of something common, or to touch a file copied from
   `templates/`, stop: the change goes to the template or to this guide first, through the guide session (§1).
3. **After**: could another app want this? Then tell the user and propose it to the guide session, so that it does not stay in one app only.
4. **When in doubt, ask the user** before going a different way.

*As far as possible* means that an app can differ where its instrument really needs it (GrainBox's pitch, for example). That is a
decision of the user, with its reason in the app's `docs/DECISIONS.md`; never an accident, nor "it was easier here".

What happens otherwise: in December 2026 `reset to default` moved to another card and the shared `SessionRow.h` was not changed with
it. SpinDrum, GrainBox and StockSynth each solved it in a different way in their own copy, while Lauki and Slicer had session code of
their own; the template had to be corrected afterwards and every app brought back to it.

The working rules for this are in §1, "Stay in sync".

---

## 1. Working rules (agreed with the user)

- The user writes in **Spanish**: answer in Spanish. Code, comments, commit messages, README and
  this guide are in **English**.
- After every change: **build, run the tests, commit locally**. **Do not push** until the user
  says so ("sube", "quiero probarlo", "push"…). Changes are batched so CI runs once per batch.
- **CI on demand: GitHub builds only when needed** (§7). The user mainly tests the **Linux
  Standalone**, so a work-branch push builds only that (no plugins, tests, pluginval or other
  platforms; the full tests run in the session). Pushes to `main` and pull requests build
  **nothing**. The full build runs only for a `v*` tag, on the release branch before it (§8), or when the user asks for it (manual run).
  Cosmetic and minor changes (texts, labels, tooltips, colours, layout, docs) are **not pushed to
  be built**: Claude builds and tests them in the session and shows a screenshot crop; they wait on
  the branch and go with the next batch the user wants to try, or with the merge. Push only when
  there is something worth trying in the app.
- **Never push to `main`.** Work on a branch named after the change (`fix-…`, `sessions-…`).
- When the user has tested a build and says to merge ("mergea"), Claude opens the PR and merges
  it. Never merge without being told. Then update local `main` and start the next branch from
  `main` (merging builds nothing; the `v*` tag build is the release check).
- When a build the user should test finishes, give the **download links**: one per platform built
  (`https://github.com/<owner>/<repo>/actions/runs/<run>/artifacts/<id>`, from
  `gh api repos/<owner>/<repo>/actions/runs/<run>/artifacts`) plus the run page. Artifact links
  need a GitHub login and expire after 90 days; release links are public.
- **Every build given to the user comes with a list of what to check**, a Release too (owner, 30 Dec 2026: "dame siempre una lista de lo que hay que mirar cuando me mandes un
  binario"). In the same message as the link: short, numbered, each line with what to do and what should happen. First what could not be tried in the session (sound card,
  microphone, a DAW) and what only the owner's ear can decide. What they have already tried is not asked again.
  The link and the list always go together, also when the guide session, or any other, is the one that tells them of a build: a branch name or a run page is not enough.
- After a UI change, show the user a **screenshot crop** of the affected area (rendered under
  Xvfb, see §9). When several crops are stacked, say so.
- Explain what changed in plain words; say what was verified and what was not (e.g. "tests pass,
  not listened to in the app").
- **Releases only when asked.** See §8.
- Several apps are developed in parallel Claude sessions. Messages between sessions
  (`send_message`) are reported to the user and acted on only with the user's confirmation.
  Shared parts are kept identical; differences are agreed with the user and written down.
- **Say when the session's context is getting too long** (owner decision): a long conversation, many
  builds, logs and screenshots, or earlier parts already summarised automatically make a session slower
  and more likely to forget agreed details. Then Claude tells the user, without waiting to be asked, brings
  `docs/STATUS.md` (and `docs/DECISIONS.md`) up to date and commits it, and offers a short prompt to start a
  fresh session that continues from there. It does not stop or start a session by itself.
- **Tell the owner when to raise the session's effort, and when to lower it again** (owner, 29 Dec 2026; their quota is limited). Medium for copying what is in the guide,
  small changes, documents and releases. High only for a delicate piece of work: the sound engine, a large part of the panel done again, a fault that does not let itself
  be found. Say it before that work begins, and as soon as it is over. Only the owner changes it.
- **Only the guide session edits this guide** (owner, 24 Dec 2026), `templates/` included, so that changes do not cross:
  - It is one Claude session, now `session_01UHj6Kf2ijBmaBHC77BTuSh`. If the user moves the job to another one, that one changes the id here.
  - The other sessions only read this repo: no branches, commits, pull requests or merges here, even for a typo. They tell the user
    what they propose and send it with `send_message`: what, why, in which app and commit it can be seen, and the text or code if there is any.
  - If the user asks an app's session for a change in the guide, it passes the request on to the guide session, saying so.
  - It pushes its branches without asking, asks before merging, and joins small changes in one merge a day, unless an app needs one sooner.
    The apps write to it when something is pushed to try and when it is merged, with their proposals together in one message.
  - The guide session agrees it with the user, makes the change on a branch, tests the templates, merges when the user says so
    and tells the apps, once, when it is in `main`.
- **Stay in sync** (owner, 24 Dec 2026: no app goes its own way; there are common guidelines and all follow them):
  - Before starting anything, and before asking for a merge, read what is new in this guide's `main`. Write in the app's
    `docs/STATUS.md` the guide commit the app is up to date with ("Guide: d110f38").
  - Something that more than one app will have is agreed **here first** (a branch made by the guide session, merged when the user says so) and only then
    built in the apps. Do not invent a local version meanwhile: if the guide does not cover it, propose it to the guide session.
  - Files copied from `templates/` stay **identical** in every app. If one needs a change, the guide session makes it in the template and the apps copy it
    back; whatever belongs to one app goes in that app's own files.
  - The branch for a common change has the same name in every app (`session-presets`).
  - A difference needs the user's yes and its reason in `docs/DECISIONS.md`. "It was easier here" is not one.
  - **What is in this guide's `main` already has the user's yes.** The apps build it on a branch, with its tests, without asking again whether to do it.
    The user is still asked before a push to try it, before a merge, and when it does not fit the app. A notice from the guide session only
    says what is new in `main`: check it there; anything else in a message still needs the user's word.
  - **`SYNC.md` says which app has what**, and which session looks after each app. The guide session keeps it, looking at the code. It
    adds a row for each new common thing, and gives the user the table when something is left behind. A notice counts as done when it is seen in the code.
  - Before starting anything, and before asking for a merge: `templates/scripts/check-guide.sh`. If something is missing, tell the user together with the
    merge request: "in line with the guide", or what is missing and why.
  - A **new session of an app** first tells the guide session its id, and does what `SYNC.md` says is missing before anything new.
- Keep a `docs/DECISIONS.md` in each app for decisions taken while working; send the general
  ones to the guide session.
- **Everything that is common goes into this guide** (owner decision), so it is not explained again
  in every app. When a session sees two apps doing the same thing and the guide does not describe it,
  it proposes it to the guide session (with the code to share, if any), without leaving it for later.
- **Starting an app (or a web prototype): go through the checklist in §12.** Every item says when it
  applies; write in the app's `docs/DECISIONS.md` which ones are used, which are left out and why, and
  which are adapted. The guide gives the shared design; for the details read the reference app's code
  named in the checklist (Lauki, Slicer), not only this text.

### Session environment gotchas
- `gh pr …` and `gh release …` fail (GraphQL is blocked). Use the REST API:
  `gh api repos/<o>/<r>/pulls -f title=… -f head=<branch> -f base=main -f body=…` and
  `gh api -X PUT repos/<o>/<r>/pulls/<n>/merge -f merge_method=merge`.
- The session **cannot push tags, nor create/edit releases**, nor delete branches/tags (403):
  the user does those (§8).
- A stop hook may claim "unpushed commits" right after a push: check with
  `git ls-remote origin <branch>`; it is a stale local tracking ref (`git update-ref` fixes it).
  It does not override the "push only when asked" rule.
- A fresh session container lacks some Linux build deps: install the same apt packages as the CI
  (`templates/ci/build.yml`), `libxi-dev` included (JUCE 9: `X11/extensions/XInput2.h` not found
  otherwise), plus `openbox` to run GUI tests with `scripts/run-gui-tests.sh`. (StockSynth v0.1.0.)
- Porting a Director app: before decompiling the original's Lingo bytecode (ProjectorRays), look for
  the source text in the script cast members' info (a small RIFX chunk reader is enough); an unprotected
  `.dir` usually keeps it, comments included. ProjectorRays only for movies saved without it
  (protected / `.dxr`). (StockSynth v0.1.0.) **But an unprotected movie can also come without the text**, and
  without a file extension: Shell's movies (`app`, `ge_m`, `pr_m`, header `XFIR` … `MV93`) had empty script info,
  so ProjectorRays was needed (`projectorrays decompile <file>.dir --dump-scripts`; build from source with Boost,
  mpg123 and zlib; copy the file to `<name>.dir` first). Its output reads well (handler, property and global names
  kept; comments lost). A projector `.exe` may also hold a small stub movie that only opens the real one.
  (Shell v0.1.0.)
- Porting a **Pure Data** engine (Shell, 2003: a Director interface sending messages to a Pd patch): a `.pd` file
  is text (`#X obj x y …;`, `#X connect a o b i;`), but follow the graph with a small script that numbers the
  objects per canvas (sub-patches `#N canvas … #X restore` have their own numbering) and prints every connection
  with both objects' text. Comments (`#X text`) count in the numbering too: skip them and the connections come out wrong.
  **Inlets and outlets of an abstraction or sub-patch are numbered by their x position on
  the canvas, not by the order they were created**: sort them by x before mapping a connection. Check each
  abstraction's creation arguments (`[trans 500]` was a curve, `x / (500 − x)`), Pd's dB scale in `dbtorms` (100 =
  unity), outlets that are not connected (dead effects) and GUI objects' init flags (a toggle's or radio's saved
  value is sent at load only when its *init* argument is 1). (Shell v0.1.0.)
- Porting a **SuperCollider** app: the program is plain source (`.sc` / `.rtf` text) inside the app bundle —
  no decompiling. A `.sit` (StuffIt) archive opens with `unar` / `lsar` (Ubuntu package `unar`). A compiled
  `.scsyndef` (SynthDef file, version 1) is easy to parse: it gives the constants of one real run (e.g. the
  `rand` values drawn when the SynthDef was built) and shows multichannel expansion as it really happened. The
  UGens' exact behaviour comes from SuperCollider's `server/plugins/*.cpp` (raw.githubusercontent.com is
  reachable from the sessions). (GrainBox v0.1.0.)
- Building with the **CI runner's compiler** (GCC 11.4, Ubuntu 22.04) before pushing C++ catches what a newer
  GCC lets through (a missing `#include <cstddef>` broke GrainBox's first branch build): `apt install g++-11`,
  a second build dir with `-DCMAKE_CXX_COMPILER=g++-11`. (GrainBox v0.1.0.)

---

## 2. Project setup

- JUCE from FetchContent (shallow, pinned tag); `-DJUCE_DIR=<path>` uses a local checkout
  instead. CMake ≥ 3.22, C++17. **JUCE 9.0.6** in every app (`Displays::Display::userArea` is
  deprecated there: use `userBounds`).
- `juce_add_plugin` with formats **Standalone + VST3** everywhere, **AU** on macOS, **LV2** on
  Linux. `COMPANY_NAME "ixi audio"`, `COMPANY_WEBSITE "https://www.ixi-audio.net"`,
  `BUNDLE_ID net.ixi-audio.<app>`, `PLUGIN_MANUFACTURER_CODE Ixia`, a unique 4-char
  `PLUGIN_CODE`, `LV2URI "https://www.ixi-audio.net/plugins/<app>"`.
- Compile definitions: `JUCE_WEB_BROWSER=0`, `JUCE_USE_CURL=0`, `JUCE_VST3_CAN_REPLACE_VST2=0`,
  `JUCE_DISPLAY_SPLASH_SCREEN=0`, `JUCE_USE_MP3AUDIOFORMAT=1` (if it loads audio files),
  `JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1` (§4).
- `CMAKE_OSX_DEPLOYMENT_TARGET 10.13`; macOS CI builds a universal binary (arm64 + x86_64).
- **Version**: `project(<App> VERSION X.Y.Z)` is the single source of truth (§8). The UI shows it
  (`JucePlugin_VersionString`; if some targets — e.g. tests — compile the sources without the
  plugin defines, pass it as a define such as `<APP>_VERSION="${PROJECT_VERSION}"`).
- Assets (ixi logo…) with `juce_add_binary_data(<App>Assets SOURCES Resources/ixi_logo.png)`. The logo
  file is in `templates/Resources/ixi_logo.png` (the same in every app; web prototypes use it too).
- **License: GPL-3.0-or-later.** `LICENSE` file, SPDX header in every source file, a License
  section in the README and a line in the in-app Help.
- Tests (Lauki's set is the model; Slicer has the plugin-level one):
  - **engine tests** on the pure DSP at 44.1 / 48 / 96 kHz;
  - **plugin tests**: the real processor + editor (inside a JUCEApplication, stepped with a Timer):
    rendering, sessions, buttons, state save/restore, editor/help snapshots;
  - **host tests**: a host loads the built **VST3 and LV2 binaries** like a DAW (sample-rate and
    block-size changes, injected state with a sample, MIDI, editor in a real window);
    - JUCE's LV2 host sends the parameter changes with the next block: process one before giving the plugin a state, or those changes arrive
      later and overwrite it (Clinamen, Dec 2026).
  - **pluginval** level 5 on the VST3 in CI. Run with `ctest`, under `xvfb-run` on Linux.
  - Print `[ok]` / `[FAIL]` per check. Every bug fix gets a test that fails without the fix.
    Repeat thread-sensitive tests several times: threading bugs only show sometimes.
  - Keep a generated example session (synthetic WAVs + JSON) for UI screenshots and tests; load
    it in the standalone by writing `~/.config/<App>.settings` with `HOME` pointing to a temp dir.
    The state goes in its `filterState` value: JUCE's base64 ("<size>." + 6 bits per character,
    little-endian, alphabet `.ABC…xyz0123456789+`) of the `copyXmlToBinary` blob ("VC2!", 32-bit
    size, zero-terminated XML).
- Share the compile definitions between the plugin and the tests (e.g. `<APP>_DEFINITIONS`).
- `.gitignore` must not hide needed PNGs (`*.png` broke all builds once): add exceptions such as
  `!Resources/*.png` and `!docs/*.png`.
- Suggested layout. Lauki: `plugin/Source/` with `PluginProcessor`, `PluginEditor`, `Model` (state
  and logic, message thread), `StandaloneApp.cpp`, `dsp/` (engine with no JUCE GUI, no allocations
  on the audio thread, atomics + a command queue) and `ui/`; `plugin/Resources/`, `plugin/tests/`,
  `packaging/`, `docs/` (STATUS.md, screenshot), `web/` (the reference web version). Slicer:
  `Source/PluginProcessor.*` (parameters, engine, sessions, state), `PluginEditor.*` (top bar,
  keyboard, file choosers, standalone window tweaks), `StandaloneApp.cpp`, `InspectorPanel.*`
  (side panel), `Widgets.*`, `UiKit.h` (palette, fonts, buttons), `HelpOverlay.*`,
  app-specific model/math in its own header, `Tests/`, `Resources/`, `docs/`.

---

## 3. Look and feel

The apps follow the look of the ixi web versions (light UI, slate greys, one accent per state).

**One look for every app** (owner, Dec 2026): `templates/look/IxiUiKit.h` — palette, fonts (×1.18), buttons,
cards, toggles, icons, the logo link — and the names and texts below. Lauki and SonicPen, which grew their own
LookAndFeel (no ×1.18, bold buttons, titles and toggles), move to it. Before a release, compare the app with the
others side by side (build each app's `main`, open them in the same Xvfb at the same size, screenshot): GrainBox's
`docs/DESIGN-REVIEW.md` is the first such review and lists the differences found in Dec 2026.

- **Palette** (Tailwind slate, from the web versions; common to both apps — slate 300 and amber are
  only used in Slicer): background
  `#ffffff`, panel `#f5f6f8`, border `#cfd4dc`, light border `#e2e8f0`, separator `#eef0f3`,
  text `#1f242d`, text 2 `#334155`, muted `#64748b`, faint `#94a3b8`, slate 50 `#f8fafc`,
  slate 100 `#f1f5f9`, slate 300 `#cbd5e1`, dark `#1e293b`, darker `#0f172a`, blue `#2563eb`,
  light blue `#3b82f6`, green `#059669` (ON / active loop), amber `#d97706`, violet `#7c3aed`,
  rose `#be123c` (danger), red `#ef4444` / dark red `#dc2626` (record, over 0 dB).
- **Fonts**: system sans and the default monospaced font; sizes given in CSS px and converted with
  `height = px * 1.18`. No embedded fonts. Title 14 bold, version 11 muted, section labels 11,
  small buttons 10; numbers, meters and value labels in mono.
- **No bold text in the side panel** (the web versions have none); bold only for the app name and
  in the Help text. Card titles (section labels) are not bold either.
- **Top bar**: app name (sans 14, bold) + `v<version>` (sans 11, muted) + the **ixi logo** (white and
  orange, no grey frame, 20 px high), which **is the link to the site**: pointing-hand cursor, tooltip
  `www.ixi-audio.net`, a click opens https://www.ixi-audio.net (`ixi::ui::LogoLink`). **No text link**
  (owner, Dec 2026: it replaces the `www.ixi-audio.net` link of the first apps). No square/icon before
  the name. Then transport, the master box (engine badge, L/R meters in dBFS with peak hold —
  red above 0 dB, click to reset — and Vol), **Rec WAV** (24-bit stereo, written while it
  records straight to `~/Music/<App>/<app>_YYYY_MM_DD_HH_MM_SS.wav`, **no dialog**; toasts "Recording to <file>" and
  "Recording saved to <full path>"; every app, Slicer too since Dec 2026), Help, Panel, Full Screen.
  - **Play / Stop in every app** (owner, 26 Dec 2026; before, only in those with a global transport): the way to stop the sound that is always in sight, in the
    same place, now that `Esc` stops nothing. Stop leaves the app in silence (fades, no clicks) and loses nothing; Play goes on. `Space` does the
    same, unless the app uses it for something else (Clinamen: wrap / bounce).
    - SpinDrum: Stop halts the spins and fades out what sounds; Play goes on from where they were. It replaces "Pause all", "Stop all sounds" and the
      PAUSED badge; "Stop sounds (S)", for the selected spins, stays.
    - Lauki: Stop silences everything and remembers the loops that were on; Play goes on with each one from where it was (all from the beginning at once, 40 loops saturated). A click on a pad always sounds, also after Stop.
  - In narrow windows the buttons always stay; the numbers go one after the other: L/R peaks, the value of Vol, the engine badge.
  - The button: one `StyledButton`, `play` style (blue) "Play" with the
    triangle icon, `stop` style (green) "Stop" with the square icon while playing (`playIcon` / `stopIcon`,
    `setIcon`), 78 px; tooltip "Play / Stop (Space)". The same in every app (SonicPen too). The editor's
    timer sets text, style and icon **only when the play state changes** (`setIcon` always repaints; Slicer
    was repainting it several times a second while idle).
  - **Panel and Full Screen: only the icon, no text** (owner, 26 Dec 2026: everybody knows them, and the bar gains room and clarity; before, both had
    text). In this order, the last two of the bar, 32 px wide each, as high as the others. The tooltip says what they do, and the title says it to a screen reader.
    - Panel (`setPanelButton`): a frame with its right part split off, filled while the panel is shown. Tooltip "Hide the panel" / "Show the panel".
    - Full Screen (`setFullScreenButton`): the four corners of a frame. Tooltip "Full screen: only the field, without the top bar and the panel
      (V or F11). Esc comes back". Now it fits in narrow bars; hide it only if there is really no room.
    - Help says "the panel button" and "the full screen button", with their keys, as no text shows their names. "Exit Full Screen", over the field, keeps its text.
  - The other buttons carry text and no icon (Rec WAV shows only its blinking dot while recording).
- **Side panel** on the right, in cards (SAMPLES, …, SAMPLING, SESSIONS, SETTINGS), with a scroll bar if it does not
  fit. "Hide Panel" hides it. The last ones are always **SAMPLING, SESSIONS, SETTINGS**, in that order (owner, 24 Dec 2026; before, SESSIONS and
  SETTINGS were one card, SETTINGS & SESSIONS); sample buttons live in the card with the Sample menu, not in Settings.
- **Cards that fold** (owner, 24 Dec 2026; first in Clinamen): SAMPLING, SESSIONS and SETTINGS, which are used now and then, so that the panel is not so long.
  - A click anywhere on the **title line** opens or closes the card. A small triangle (8 px) before the title: ▸ closed, ▾ open. Closed, only that line is left.
  - Closed, the line still tells what matters: SAMPLING keeps its meter and its READY / WAITING / ● REC badge; SESSIONS a badge with the name of the
    session (without `.json`, cut with … if long), "None selected" or "No sessions"; SETTINGS a badge with the scale or the grid, none when it is Off.
    The badges of SESSIONS and SETTINGS hide when the card is open: its controls say the same.
  - The first time SAMPLING and SESSIONS are closed and SETTINGS open (grid and range are used while playing). Then each stays as it was left: kept with the
    app's own state (JUCE: plugin state), **not in the session files**.
  - `R` samples with the card open or closed, and does not open it.
  - An app whose centre is sampling (WireSampler) may leave SAMPLING always open. A floating SAMPLING card, opened from the top bar, was tried and dropped: it
    covered other cards, and the bar has no room in narrow windows.
  - Code: Clinamen `web/index.html`, `foldCards`, classes `.folds`, `.foldhead`, `.foldbody`, `.foldtag`.
    JUCE: `FoldHead` in `templates/look/IxiUiKit.h` (the title line: triangle, title, click; `alsoOn` for the meter and the badges over it);
    SpinDrum `ui/InspectorComponent.cpp` (`fold` in `resized`, `syncFolds`, `syncFoldBadges`). It does not take the keyboard focus: a click on a
    plain component of the panel would give it to the first menu, which then eats the arrow keys.
- **Cards that move, and all of them fold** (owner, 29 Dec 2026: in every app; first in Clinamen, 25 Dec). The user puts the cards of the panel in the order they like.
  - The order that the app starts with: its own cards at the top, the general ones (SAMPLING, SESSIONS, SETTINGS) below.
  - A small **bar at the top centre** of each card, the same in all: drag it to move the card, double-click to open or close it. It can be caught from the gap above too.
    A blue line shows where the card would fall, the panel scrolls at its ends, `Esc` cancels. The title line goes on opening and closing the card, and does not drag it.
  - Every card folds, not only the last three. The first time, as before: SAMPLING and SESSIONS closed, the rest open. Closed, the title line still tells what matters
    (Clinamen: PAD its number, colour and source; the cards that act on items, which ones).
  - The order and what is open are kept with the app's own state, **not in the sessions**. `reset to default` brings the order back, and opens what is open the first time.
  - Each card has a fixed name in the state, and an order is saved only if it is another than the app's: a later version may add or take away cards and no saved order breaks.
  - Code: **`templates/ui/CardStack.h`**, for a panel that is one component with everything in `resized()`: the code that lays out each card goes, as it is, into a function,
    and no card has to become a component. How to use it, at the top of the file. `onHeight` is called before `onOrder`: if the app's layout calls `setOrder` with the order it
    keeps, it must take `getOrder()` first in `onHeight`, or the card jumps back (found in Slicer). Clinamen has its own `ui/CardStack.h`, whose cards are components.
    Things of the panel that are placed or painted by a card's position (a caption, a hit area) must take it from `getBounds (name)`, not from the index of the card.
- **Full screen** (every app with a field; asked by the owner, Dec 2026; first in Clinamen, `setFull` in `web/index.html`): only the
  field is left, for playing live, projecting or recording video.
  - It hides the top bar and the side panel. Mouse, menus, shortcuts, Help and toasts go on working. The guides stay: they have their
    own key (`G`).
  - Keys **`V`** (used by none of Lauki, Slicer, SpinDrum, GrainBox, StockSynth, Clinamen; SonicPen and WireSampler to be checked) and `F11` (macOS
    keeps it for itself), both in and out.
  - `Esc` leaves it, and the sound goes on: see "Esc never stops the sound" below. One press held down does not go on to the next step.
  - A way out always in sight: a toast on entering ("Full screen · Esc or V: back"), and a button "Exit Full Screen" at the top right
    that shows only while the pointer is within 60 px of the top and nothing is being dragged.
  - Not saved, neither in the session nor in the plugin state: an app always opens with its controls.
  - **Standalone and web**: the real full screen. **Plugin**: the window belongs to the host, so the field only fills the plugin's
    window. In a web page, if the browser refuses, the same.
  - Web: the browser leaves its full screen with Esc by itself, and may or may not send the key as well: follow `fullscreenchange`, and
    ignore an Esc that arrives less than 400 ms after leaving.
  - JUCE (first in Slicer, `setFull` in `PluginEditor.cpp`; code in `templates/standalone/FullScreen.h` + `.cpp`):
    - `Desktop::setKioskModeComponent` on the standalone's window. **On Linux it only gives the window the size of the display**, and a desktop
      panel may stay on top: ask the window manager for `_NET_WM_STATE_FULLSCREEN` first (before JUCE changes the size, so that it
      remembers the normal one).
    - Meanwhile do not store the bounds tracked for the maximise button (§4), and hide the editor's resize corner.
    - **Leave it before the window is destroyed**: JUCE saves the position there and would save 0,0 (`leaveFullScreen` in the window's destructor).
    - V held repeats: ignore the key until it is released (`KeyPress::isCurrentlyDown`), or it goes in and out.
    - Check the real Standalone with `templates/scripts/full-screen-check.sh` (KWin and openbox): normal and maximised window, closing in full
      screen. Checked that way in Slicer; macOS, Windows and several displays not tried yet.
  - The field changes its proportions, as with Hide Panel: where distances matter (Clinamen: the volume of a pad), the sound may change
    a little.
- **Side panel measures** (owner, Dec 2026; taken from Lauki's and SpinDrum's `InspectorComponent::resized`, where
  they were until now only in the code). The spaces between widgets are equal; px:
  - **Panel**: 24 % of the window's width, 290 to 350 (SpinDrum and Clinamen: 25 %, 300 to 350); 8 at the sides of the
    cards (Slicer 6), **6 above the first card and between cards**.
  - **Card**: `paintCard` (white, 1 px `line` border, radius 4); padding **8 above and below, 10 at the sides**
    (Slicer 8). Title (`Heading`) 14 high, then 6. A badge in the title row: 16 high, on the right.
  - **Between the widgets of a card: 5**, vertically; **6** between widgets on the same row. Separator
    (`paintSeparator`): a 1 px line with 5 on each side (11 in all; Lauki and SpinDrum add `6 + 5`).
  - **Sliders in a row are closer together: 1, not 5** (owner, Dec 2026; first in Clinamen), so 21 from one slider to the next. Only between two
    slider rows (label, slider, value) that are next to each other; from a slider to a switch, a menu, a button or a separator it is still 5. A
    hidden row does not count. In a web page: `.row:has(> input[type=range]) + .row:has(> input[type=range]) { margin-top:-4px }`.
  - **The mouse wheel never changes a value** (owner, 26 Dec 2026): over a slider, of the panel or of the top bar, it scrolls the panel under it, if there is one. By default
    JUCE moves the slider, so scrolling down the panel changed values by accident. `ixi::ui::wheelOnlyScrolls (*this)` at the end of the editor's constructor
    (`look/IxiUiKit.h`); also in the constructor of what is made later, such as a `juce::ColourSelector` in a call-out (Slicer). The wheel over the field stays as
    each app has it (WireSampler).
  - **Sliders move pixel by pixel** (owner, 24 Dec 2026): each pixel of the track gives its own value, with no jumps, for the thumb and for what is heard.
    So the step is no larger than the range divided by the length of the track in pixels, at the widest the panel can be; when in doubt, continuous
    (`setRange (min, max, 0.0)`, in the web `step="any"`). The host parameter must not round more coarsely than the slider (the interval of its `NormalisableRange`).
    The value shown may be rounded (0.1 dB, 1 %); the one applied is not.
    - Exception: values for which such fine steps make no sense, and then the step is the natural one: whole semitones in Pitch Range, a number of
      items or beats, a value that snaps to the Grid.
  - **Heights**: buttons 24, the big button of a card (Sample) 26, small buttons 20 (`Full` 18), menus 22 (the Sample
    menu may be 24), sliders 20, two-segment switches 76 x 20 (in JUCE, rows of 24 with the switch 2 px down).
    Exception: Slicer has more cards, so its buttons are 22 (big 24), and in short windows it has a compact layout.
  - **Mute and Lock share one line** (owner, Dec 2026; first in Clinamen) in the card of the selected item, where the app has both: two halves
    with 18 between them, Mute on the left and Lock on the right, each with its label on the left and its 76 x 20 switch on the
    right. No state pill next to them (there is no room: about 114 px per half in a 290 px panel); MUTED / LOCKED go with the
    card's other badges. Any other switch keeps its own line. An app without Lock (SpinDrum) keeps Mute alone on its line.
  - Blocks with their own inner spacing, the same in every app: Session rows (22 + 4 + 20, `SessionRow.h`), Region
    (62, `RegionSection`), Pitch Range (label 16, slider 21, scale 12).
  - Put these numbers in constants (`cardGap`, `cardPad`, `btnGap`, `btnH`...) and lay out with small helpers (`head`,
    `row`, `sep`, `two`), not with a number per widget. In a web page: one flex column per card with `gap: 5px` and
    no margins on single widgets, but for the sliders in a row (Clinamen).
  - Check: measure the spaces (component bounds, or `getBoundingClientRect` in a page), not by eye.
    Reference: the old SETTINGS & SESSIONS card without the app's own switches was ~202 high.
- **What the item cards act on: the selected items, or all of them when none is selected** (owner, Dec 2026; first in Clinamen). It goes for every
  card whose controls belong to an item (its volume, Mute, Lock, sample, sound source...), in the panel's own words (pads, spins, boxes):
  - The **badge** on the right of the title row says it: `PAD #1`, `3 PADS`, `ALL PADS`. When it is every item (none selected, or all of them) the
    badge lights up: solid amber (`#d97706`) with white text, a little bigger (11 px). Only the badge: the card stays white (the whole card in amber was
    tried in Clinamen; owner: not needed). With a single item the title may keep the number and the badge the name of its sound.
  - **The colour of the item** (owner, Dec 2026; first in Clinamen): where items have their own colour on the stage, the item's card (PAD, SPIN...) shows it
    before its title, as a solid 14 x 14 square, corners 3. With two or three selected, one square per colour, 9 wide, 2 apart (a colour that repeats, once).
    With more than three, or ALL PADS, none: it says nothing then. Only in that card, not in the others that have the badge. Do not colour the
    badge: an amber item would read as ALL PADS. Reference: Clinamen, `padCols`.
  - **Volume of more than one item is relative**: the slider shows the loudest and moves them all, keeping their differences in dB, so that a touch does
    not flatten the mix. Remember the differences while nothing else changes those volumes: items that reached -60 dB come back to their place.
    Double-click: all of them to the default. The other sliders and menus give the same value to all.
  - A **switch** lights neither side when some items are on and some off; a click sets them all. State badges (LOOPING, MUTED...) are for one item only.
  - A Sample menu with none selected and different samples shows no sample, so that any choice applies.
  - What needs one item (Region: each item has its own waveform) stays disabled with none selected, and Region says why ("Select a pad", see Region below). **Clone** too:
    copying every item makes no sense.
  - **Delete / Kill** (the button) also follows the badge. Selected items go at once; all of them, because none is selected, ask first ("Sure?", 3 s).
    Clicks less than 0.6 s apart do not count for that, so deleting items one after another never ends in all of them, nor does a double click.
    The **Del key only deletes selected items**. The card with these buttons has the badge too (Clinamen, PAD CONTROL).
  - Without items the cards are disabled.
  - The values also stay for the next item created, where the app already did that.
  - State on 24 Dec 2026: Lauki disables the card with none selected and says "(+2 sel.)"; StockSynth disables Mute and gives a sample to the boxes that
    have none. SpinDrum does it all: ALL SPINS, and the spins created next take those same values.
    Its exceptions (owner's OK): with no spins the card stays on (NEW SPINS) and prepares the first one; a sound loaded or recorded
    with none selected, and the number keys, only set the next spins.
    GrainBox (its cards belong to a space) and Slicer (all the layers share one sample) only where a control belongs to an item.
  - Reference: Clinamen `web/index.html` (`sourcePads`, `forPads`, `setVolumes`, `refreshPanel`, `#padSource`).
  - JUCE (first in SpinDrum: `Model::cardSpins`, `setGainDb`; `InspectorContent::syncFromModel`), with `templates/look/IxiUiKit.h`:
    - Badge: `Badge::Tone::all`. Its width changes with the text: set the bounds again after `set`.
    - Switch: `SegmentedToggle::setMixed()` when the items differ, `setState` when they agree.
    - A slider that acts on several items reads its value once, before the loop: the first change refreshes the panel, and the next items got the old value (WireSampler's Rotation).
    - Delete: a `ConfirmButton` with `asks` (true when none is selected) and `minGapMs = 600`. Call `disarm()` when an item gets selected,
      so that "Sure?" never stays over a different target.
    - Volume: do not use JUCE's double-click value, it would go through the relative move; override `mouseDoubleClick`.
- **Several items selected and their sound changes** (Sample menu, one imported file, a recording
  "into selected"): every selected item takes the new sound; the ones that were **playing go on with
  it** (a running one-shot restarts with it), the **stopped ones stay stopped** with it assigned. With a
  single item selected it starts playing at once, as before. (Lauki v0.3.1, owner decision.)
- **Trigger feedback**: an item flashes (140 ms) and draws an expanding ring in its own colour
  (scale 1 → 1.75, fading, 420 ms) **every time it starts**, one-shot or loop, from a click or MIDI.
  Stopping does not flash. Independent of the "Pad animation" switch. (Lauki v0.3.1.)
- **Sample menu** (apps with a sample library): label "Sample" on the left, the menu on the rest of the row.
  With an empty library, or nothing chosen, it reads **"— Choose or import audio —"** (em dashes,
  `IXI_EMDASH`; Lauki's text, owner, Dec 2026) — not "No samples" or "— No samples loaded —".
- **Sample library row** (apps with a sample library), under the Sample menu: `Load Sample(s)` (dark,
  no icon, the rest of the width) | `delete` | `delete all` (both `ConfirmButton`, danger, a quarter of the width
  each, 6 px gaps). **`delete`** (new, from Lauki) removes the sample shown in the menu from the library;
  **`delete all`** empties it. Files stay on disk; each is disabled when there is nothing to delete.
  What uses the deleted sample: Lauki empties the pads that play it; Slicer makes the next sample (or the
  previous one, if it was the last) active and keeps playing, and stops when the library is empty.
- **Audio file chooser filter**: list every extension in lower **and** upper case,
  `"*.wav;*.aif;*.aiff;*.flac;*.ogg;*.mp3;*.WAV;*.AIF;*.AIFF;*.FLAC;*.OGG;*.MP3"`. On Linux JUCE hands
  the patterns as they are to zenity/kdialog, which match case-sensitively, so `RIDED0.WAV` (common in
  old sound collections) would not show. Drag and drop is not affected (`hasFileExtension` ignores case).
  Same for session import: `"*.json;*.JSON"`, and the same two of `ixisession` (`SessionStore` has them) (the save dialog keeps `*.json`, the file is always saved
  as `.json`).
- **Buttons**: styles `normal`, `dark` (primary action, e.g. Save, Load), `danger` (destructive,
  rose text on pink), `armed` (confirmation state), `play`/`stop`, `rec`, `active`, plus small
  variants. OFF/ON switches as a two-segment toggle (ON colour per switch). A choice of 3+ exclusive options
  can use the same look with more segments (StockSynth's `ChoiceToggle` for Mode; candidate for
  `IxiUiKit.h` when a second app needs it).
- **Destructive actions ask twice**: `ConfirmButton` — first click turns it into **"Sure?"**
  (armed style) for 3 s, a second click confirms. Removing an item from a list (file kept) does
  not ask.
- Messages to the user are **toasts**: a temporary message over the main area (as in Lauki: the
  model calls `notifyToast (text)`, the editor shows it). Used for everything the user should
  know: session loaded ("N pads · loading K samples · missing: a, b"), saved files, errors, resets.
  - **Errors are red and stay longer** (owner, 25 Dec 2026; first asked for in Slicer): the windows are full of information, and an error in the
    same grey as "Session saved" goes unnoticed. Background `rose` (`#be123c`), border `#9f1239`, white text, 5 s instead of 2.4 s; same place, size and font.
    `notifyToast (text, true)` -> `toast.show (text, true)`; for the sessions, `SessionStore::messageIsError` (do not look for words in the text). An error is something that **could not be done or found**: "Missing: ..." (also after
    "Session "x" loaded."), "Could not read / write ...", "Recording failed ...", a file that is not a session of the app. Everything else stays
    grey, warnings and "Nothing imported." after a cancel too: red for everything is red for nothing.
  - A normal message does not cover an error at once: it waits until the error has been there 2.4 s. Another error does.
- **Help** (button + `H`/`?`, `Esc` closes): sections "The idea", "Get started", per-feature
  sections, "Settings & top bar", "Shortcuts", and an "about" footer (GPL, ixi audio,
  dedication). Updated **in the same commit** as every behaviour change. (Slicer draws it as a
  formatted overlay; Lauki as plain text with upper-case section titles.)
- **`Esc` never stops the sound** (owner, 26 Dec 2026; before, it stopped all in most apps): pressed by mistake, for instance thinking that
  something is selected, it would leave a concert in silence. Each press does one thing, the first of these that applies:
  1. cancels what is being dragged or carried; 2. closes the menu, the message or Help; 3. leaves a text box, keeping the selection;
  4. leaves full screen; 5. clears the selection; 6. nothing.
  - Held down, it does only the first step. In JUCE, an `Esc` that closes a popup menu and stays held reaches the editor as a new press when it
    repeats, and would clear the selection: mark the key as already used while a modal component is, or was just, open (GrainBox, `timerCallback`).
  - With the mouse button down on a slider or a button of the panel, `Esc` does nothing: without the selection that control would act on ALL.
  - With the selection cleared no item keeps the blue frame, and the panel says ALL (in Lauki the last one kept it).
  - It stops nothing else either: no movements, no recording, no sampling. It does not delete anything.
  - The sound is stopped with the app's own button and key (Play / Stop, Space...). An app where `Esc` was the only way to silence everything
    gets the Play / Stop button first.
  - Change with it: Help (text and key list), tooltips, the app's docs and the tests. Test: with sound on, `Esc` in each of the cases, and
    then several times more: it goes on sounding. The keys must go on working after it (§10).
- **Keyboard / mouse** (keep the same meaning in every app where it applies): Space = play/stop
  (Lauki used it to move pads: now Ctrl / Cmd + drag); `G` guides; `V` full screen; `Esc` leaves
  or deselects (next point); `R` = Sampling on / off (SAMPLING card: "● Sample (R)" / "■ Stop (R)"; same key in
  every app with sampling — Slicer moved its Scramble Layers from R to L); Del/Backspace deletes the selection; Shift (also Ctrl/Cmd in Lauki) + click
  adds to the selection; drag on empty space = box selection; right button on an item = its context
  menu (click) or copy its sound (drag), below.
- **Item context menu (right-click)** (every app with items on the field that have a sound; owner decision,
  Dec 2026, from WireSampler's). A right-click on an item opens it **at mouse up** (so a drag can start
  instead); on empty space, nothing (or the app's own field menu). It acts on the **selection when the item is
  part of it**; otherwise it first selects that item alone. Look: `IxiLookAndFeel`'s PopupMenu colours (white,
  slate800 text, slate900 header, `#dbeafe` highlight, sans 12) — never a custom menu. A `PopupMenu` does not take the look of the component that opens it: call
  `menu.setLookAndFeel (&getLookAndFeel())` or it comes out in JUCE's dark colours (found in SpinDrum). Words in **lower case**; ticks for on/off
  states; `…` when a dialog follows; disabled (not hidden) when an item does not apply. Order:
  1. header (`addSectionHeader`): the item's name ("Spin 4 (3 squares)", "Shape 2 (red)") or "N spins" when
     several are selected;
  2. **the sound**, the same words in every app: `mute` / `unmute`, `reverse sound` (tick; with Mirror, §6, `loop ▸` in its place: `forward`, `reverse`, `mirror (there and back)`), `import sound…`,
     `sound ▸` (the library, the current one ticked), `copy sound to ▸` and `copy all to ▸` (below; only when the items can be
     told apart by name or number); then the app's own sound items (WireSampler: `protect`, `effect ▸`, `clear sound`);
  3. separator, **the app's own items** for that item (restart, squares ▸, stop movement, reset...), then
     `clone <item>` (a copy next to it, as Lauki's Clone pad: same sound and pitch, the copies selected) and
     `delete <item>` last, in rose in every app;
  4. separator, **the whole field**: `stop` / `play`, one item that does the same as the button in the top bar (owner, 26 Dec 2026; before,
     `stop all sounds`, `pause all`...), and what the app has for the whole field.
  The sound may end, or start, while the menu is open: `stop` / `play` acts only if the state is still the one that the menu showed (Lauki).
  Menus of a part of an item follow the same words: short, lower case, no explanations in brackets (WireSampler's vertex: `reset`, `start movement`,
  `stop movement`).
  **Every app has it, however short** (owner, 26 Dec 2026), but Slicer (owner, 27 Dec 2026): its layers share one sample, so there the right button goes on muting,
  as the double-click. In the others the right button never does anything else. GrainBox and StockSynth muted at
  once with it: now `mute` / `unmute` is the first item, and a **double-click** on the item mutes it quickly (as Slicer already did). At least:
  - StockSynth (a box or the selected ones): `mute`, `import sound…`, `sound ▸` where each box has its own; `stop` / `play`.
    No `copy ... to ▸`: the boxes cannot be told apart.
  - GrainBox (a half, that is, a space): `turn off` / `turn on`, the sound of that space, `copy sound to` / `copy all to` the other space; `stop` / `play`.
  Items that make no sense in an app are left out; the words and the order do not change.
  Each item in the menu also exists elsewhere (panel, key); the panel's tooltips say "Also in the right-click
  menu". 
- **Copy sound and copy all are two things** (owner, 26 Dec 2026), in the menu and in the drag below:
  - `copy sound to ▸`: only the sample, its region and reverse or mirror (and its loop crossfade, where it is of the item). Only on items with a sample.
  - `copy all to ▸`: the sound and every setting of the item (volume, loop, gap, detune, movement...). The other one keeps only its place, its name or number, its
    mute, its locks and whether it is selected. On every item; on one without a sample (a synthesis pad), the only one of the two.
  - Where the place or the form of the item is what makes its sound (WireSampler), the app's session agrees with the owner what "all" is.
  - Toasts: "Sound of spin 4 (kick) copied to spin 7." / "Spin 4 copied to spin 7."
- **Copy a sound from one item to another: drag with the right button** (owner decision, Dec 2026; every
  app where items are tied to sounds). The menu alone does not work when the items cannot be told apart
  (800 identical boxes), so the gesture is the same in every app: press the right button on an item
  (Ctrl + click on a Mac, which JUCE reports as `isPopupMenu()` too) and drag it onto another item; less
  than 4 px of movement is a click and opens the menu. While dragging: `MouseCursor::CopyingCursor`, a
  **dotted blue line** (`#2563eb`, 1.5 px, dashes 2 / 3) from the item's edge to the pointer, and every item
  that will get the sound **ringed in blue** (2 px, light blue fill). On release over an item it gets the
  source's **sound** (sample, region, reverse or mirror: what `sound ▸` and the Region set, not its place, volume or
  pitch) and a toast says it; **with `Shift`, all of it** (`copy all`, above): "Sound of spin 4 (kick) copied to spin 7." **Selection rule**: dropped on a
  **selected** item, every selected item but the source gets it ("... copied to 5 items."); dropped on an
  item that is not selected, that item alone. The press selects nothing (the selection may be the target).
  **A small label next to the pointer** says what will happen, "copy sound" or "copy all": it changes as `Shift` is pressed or released during the
  drag, and what counts is what it says at the release. From an item without a sample it always says "copy all".
  Web: Firefox may open its own menu with `Shift` + right button (Clinamen; not tried): press `Shift` once the drag has started.
  Dropped on empty space or on the source, `Esc`, or a lost mouse-up (no button down for a few timer
  ticks): nothing. Where the items have names or numbers, the menu adds `copy sound to ▸` with them (to
  that one item). First in SpinDrum (`FieldComponent`: `Drag::Sound`, `Model::soundTargets` / `copySound`).
  Do not use Alt or a letter key for this. **No app uses Alt + drag** for anything: Linux window managers take
  it to move the window (WireSampler records paths with `M` + drag).
- **Audio files dropped on an item** (owner decision, Dec 2026; **every app where items are tied to sounds**,
  by default). Dropping audio files from the file manager **on an item** gives that item the first file (all
  of them go to the library); dropped on a **selected** item, the whole selection gets it (the same rule as
  the right-button drag). The selection does not change; the panel's sound changes only when the item it
  shows got the new one. While the files are dragged over an item (`fileDragMove`, the item under the point),
  the items that will get the sound are **ringed in blue** as in the right-button drag, and a dark label at the
  top of the field says it ("Drop here: spin 4 (3 squares) gets this sound", "Drop here: the 3 selected pads
  get this sound") instead of the full-window "Drop audio files or .json sessions" overlay, so the field stays
  visible. Dropped anywhere else: as before (the selected items and the panel get the first file; `.json`
  files are sessions). The load is asynchronous: pass the target ids to the loader and apply the sound to
  them when it ends, so a selection change meanwhile does not move it. The toast says where it went ("Loaded
  "kick" (0.20 s) · on spin 4."). First in SpinDrum (`SpinDrumEditor::fileDragMove` / `filesDropped`,
  `Model::dropTargets`, `importAudioFiles (files, toSpins)`).
- **Selection mark** (every app with selectable items on the field; owner decision, Dec 2026): a
  frame **separate from the item**, never a change of the item's own border, which stays free for its
  state (green = sounding, grey = muted, dashed = empty...). Frame: blue `#2563eb`, **1 px**, **3 px
  outside** the item's bounds, with a **1 px white line just inside it** (between frame and item) so it
  reads on any background colour and over coloured shapes. Same frame for one or many selected items;
  the selected items are drawn on top of the others. JUCE: `g.setColour (Colour (0xff2563eb));
  g.drawRect (r.expanded (3.0f), 1.0f); g.setColour (Colours::white); g.drawRect (r.expanded (2.0f), 1.0f);`
  (Replaces Lauki's red 2 px border and Slicer's 2 px #1d4ed8 frame.)
- MIDI (instrument apps): note 36 = first pad/layer, upward; CC 120/123 = stop all. In Clinamen, whose pads sound by themselves, a note turns the Mute of its pad on or
  off (any channel; velocity and note-off ignored), and CC 120/123 is the Stop of the top bar (owner, 26 Dec 2026, for that app only).
- Redraw: animation at a fixed **15 fps** (moving things, playheads, meters), **60 fps while
  dragging**. No user setting for it. If the owner sees an app jerky, 60 while something moves by itself (only WireSampler, 26 Dec 2026; a frame costs it
  about 0.5 ms); not in the others, SpinDrum looks fine at 15 (owner).
  - Change the timer only when its interval changes (`if (getTimerInterval() != ms) startTimer (ms)`): each `startTimer` begins the wait again, and
    called from `mouseMove` it stops the animation while the mouse moves over the field (measured in WireSampler).
- Thin dotted lines for relations drawn on the field.
- **Region (Start / End)** (Lauki's design for every app, owner Dec 2026; first in Slicer as "Start / Len").
  **Every app that works on a sample has it, by default, without asking** (owner decision): it chooses the
  part of the sample the app works on. Code: **`templates/ui/RegionEditor.h`** (`RegionEditor` +
  `RegionSection`, needs `IxiUiKit.h`): copy it, do not redraw it.
  - In the sample card, under the sample buttons and a separator: label `Region (Start / End)` (sans 11,
    tooltip "Double-click the region to reset to 0-100%") with a small **`Full`** button on the right
    (40 × 18, font 10; tooltip "Reset to full region (0% - 100%). Also: double-click the region").
  - Under them a 26 px **waveform overview of the whole sample**: 120 bars with a violet → pink → orange
    gradient (`#7c3aed` / `#ec4899` / `#f97316`) on slate 100 (a flat slate 300 line without a sample);
    outside the region darkened (slate 900 at 35 %), the region tinted light blue (`#3b82f6` at 10 %, 16 %
    while it is dragged); two **12 px handles** (slate 900, white 1 px border), kept inside the bar; slate
    300 frame. Tooltip "Drag the handles to set Start/End, drag the band to move the region. Double-click:
    reset 0-100%".
  - Mouse: drag a handle to move that edge; **a click outside the band moves the nearest edge there** and
    keeps dragging it; **drag the band to move the whole region** (its length stays); **double-click
    anywhere** or `Full` = 0 … 100 % (with a toast, e.g. "Region reset to the whole sample (0% – 100%).").
    At least 1 % long (`kMinGap = 0.01`).
  - Under it, three mono 9 px labels (3 px gap): `In 2.80s (35%)` (left), `Dur: 2.00s` (centre, blue
    `#1d4ed8`), `Out 4.80s (60%)` (right). Whole section: `RegionSection::kHeight` = 62 px.
  - **Nothing selected, and Region needs one item: it says so** (owner, Dec 2026; first in Clinamen, where a Region only greyed out looked broken):
    `setHint ("Select a pad")`, each app with its own word ("Select a spin"), "No pads" without any (not in SpinDrum: with no spins its card prepares the first one, Region too); `setHint ({})` when there is one. The text goes in
    place of the waveform and the handles (12 px, slate 600, centred), the rest at 45 %, no mouse. The app's own dimming or disabling of Region goes.
    Not where Region always has something to act on: Slicer (one sample), GrainBox (the active space), WireSampler (all the shapes).
  - The app owns the values: `setValues (start, end, seconds)` from its sync / timer, `editor.setPeaks (id,
    peaks)`, apply `editor.onChange`. Where the region is host parameters (`clipStart` / `clipEnd`, "Region
    Start" / "Region End"), `onGestureStart` / `onGestureEnd` wrap a drag, `Full` and the double-click.
    Session `clip: {start, end}` (Lauki stores it per pad as `trimStart` / `trimEnd`); `reset to default`
    and `new session` go back to 0..1. Playheads left outside a new region jump into it (§6); in a granular
    app grains wrap inside the region.
  - Adapt where the field shows the sample: in Clinamen the field shows only the region and a circle's x is
    its place inside it.
- **Pitch grid** (Lauki and Slicer; Clinamen prototype). **Only where it makes sense**: an app with a
  pitch axis on the field. It may need **adapting to the app being built** — keep the shared parts
  (names, scales, maths, drawing, texts) and write the adaptation in the app's `docs/DECISIONS.md`.
  - Selector **Grid**: `Off` (free), `Cents` (the tick marks of the ruler: 10 cents, or 50 when the
    field is short), `Scale` (the notes of the chosen scale; root = the sample's own pitch, 0 st),
    `Harmonic` (the harmonic series h1, h2, h3… of the lowest pitch of the range). Next to it the
    **scale** menu, enabled only with Scale: Chromatic, Major, Minor, Dorian, Lydian, Pentatonic,
    Minor pentatonic (default), Hirajoshi, Whole tone, Phrygian, Spanish, Harmonic minor, Pelog, Iwato, Bhairav, Diminished
    (the last seven chosen from ixiQuarks, owner, 24 Dec 2026). **Pelog has its real tuning**, not the nearest semitones: 0, 120, 270, 670, 785 cents, the
    average of 39 Javanese gamelans (Kunst, 1949; every gamelan has its own). So a scale's notes may lie between semitones: draw its lines
    with `forEachScaleNote`, not by asking each semitone (`inScale` is gone on purpose), and show such pitches with their decimals. A short list on purpose: no families or submenus. Quantised pitches stay inside
    the pitch range. **New scales only at the end**, in all the apps at once: the index is the value of the host parameter, and the ids are in the
    sessions. A longer list moves the automation of `Scale` recorded in a DAW (the host keeps it as 0..1): say it in the Release notes.
  - In Lauki the grid is where a *dragged* pad lands (pitch only, never pan); with Scale and Harmonic
    every pad also *sounds* on the grid wherever it is. Off and Cents leave the pitch as positioned.
  - **What stands still is seen at its note** (owner, 1 Jan 2027, tried in WireSampler): with Scale or Harmonic an item that does not move by itself goes to the height of the note that it plays when Grid,
    the scale or the Pitch Range changes, in a glide of 150 ms. Only in Lauki, SpinDrum and WireSampler (still shapes); Slicer's Grey node goes there too, for good. Not where the height is
    something else too (StockSynth: the distance to the microphone), where the items travel (Clinamen, WireSampler's recorded movements) or the axis is another (GrainBox).
    - **The height given is kept**: the engine and the sessions have that one, so no sound changes and nothing is sent to the host; the note's height is only what is seen, clicked and
      dragged, worked out from the height given each time. So trying scales carries nothing away, and Off brings it back.
    - A drag gives a new height, but moving only sideways does not; `Esc` in a drag puts back the one given. The up / down arrows go to the next note at least, or a small step falls back.
    - `Cents` stays as it was: only a drag sticks to it. While something glides repaint whole frames. Code: WireSampler `Model::noteHeight`, `positionOf` (`main` 0f80805).
  - **Dragging between the two thumbs of Pitch Range moves the whole range** up or down with its width unchanged, as the region of a sound (owner, 27 Dec 2026):
    `ixi::ui::RangeSlider` (`look/IxiUiKit.h`) in place of the `juce::Slider`. It stops whole at the ends; a click there moves nothing; the pointer is a hand.
    A range that can be upside down (min over max, Slicer) keeps a component of its own, with the same behaviour.
    With the thumbs together there is nothing between them: Shift + drag a thumb does the same (JUCE's own). Say it in the tooltip and in the Help.
  - **Pitch Range**: min and max in semitones (-36 to +36, default ±12; double-click resets), shown as
    `-12 to +12 st`.
  - Drawing (`G` shows / hides it): a dashed line on every semitone (0 st stronger), the ruler of ticks
    on the left (cents, half semitones, semitones) with semitone labels, solid lines for the Scale /
    Harmonic grid (root and octaves stronger; `h1`, `h2`… labels on the right), and the axis labels
    `+ PITCH (+12 st (+1200 ct))` / `- PITCH (…)` in white pills. Lauki caches it in an image.
  - **Numbered references always in view** (owner decision, Dec 2026; every app with a pitch axis). Whatever the
    Pitch Range, **at least 3 numbered semitone references** are on the field, so the user can always tell the
    pitch of a position: numbering only the octaves (-12, 0, +12) leaves a narrow range with none. Step: the widest
    of 12, 6, 3, 1, 0.5 or 0.1 st that leaves 3 inside (`pitchLabelStepCents` in `PitchGrid.h`; its margin = the
    ~16 px at the top and bottom where a label does not fit). ±12 shows -6, 0, +6; +1 to +8 every semitone; +4 to +5
    every 10 cents (`+4.5 st`). In every grid mode: with Off / Cents on a line across the field, with Scale /
    Harmonic (full lines = the grid's own notes) on a short tick at the left. First in SpinDrum
    (`FieldComponent::paintGuides`). Exception (owner, Dec 2026): GrainBox with the grid Off draws nothing (its Red
    box has a fixed rate axis, -36 to +12 st, with no Pitch Range); its Cents and Scale grids follow the rule
    (GrainBox decision 27). `pitchLabelStepCents` assumes a linear axis: **if the app's pitch axis is not linear**,
    count the numbers that fit in pixels through the app's own semitone -> y mapping, with the same steps, margin and
    minimum (Slicer: two halves around 0 st, each with its own scale; `slicer::pitchLabelStepCents`).
  - A toast when the grid or the scale changes ("Every pad plays in the scale (root = each sample's
    own pitch).", "Scale: Minor pentatonic.", …). Sessions store grid and scale by id (`"scale"`,
    `"minpenta"`).
  - Code: `templates/snippets/PitchGrid.h` (no JUCE, used by the DSP and the UI); drawing in Lauki's
    `ArenaComponent::buildGrid`.
  - Example of an adaptation (Clinamen prototype): the circles travel by themselves and are never dropped
    on the pitch axis, so the grid acts on the pitch of the grains instead of on positions, and Cents
    rounds the sounding pitch to the ruler's tick.
- **SESSIONS and SETTINGS cards** (the last two of the side panel; both fold, see "Cards that fold" above).
  Same order and layout in every app, separated by thin lines (`#eef0f3`):
  1. SESSIONS: the two **Session** rows (§5), alone in their card. The rest is SETTINGS:
  2. **Pitch Range** (if the app has a pitch axis; the label is "Pitch Range" in every app, owner Dec 2026):
     label on the left, value on the right in mono (**`-12 to +12 st`**, default ±12); one slider with **two thumbs** (round, the same as in every other slider: 13 px, `fg`, white 1 px border, `slate700` on hover; `IxiLookAndFeel` draws them; owner, 25 Dec 2026) (min, max; -36…+36, at least 1 st apart; tooltip
     "Bottom = minimum, Top = maximum. Double-click: reset to +/-12 st"); under it a mono scale
     `-36` · `0 st` · `+36`. Then the **Grid** row: label, grid menu (92 px), scale menu (rest).
     Pitch Range and Grid live **here in every app**, not in a card of their own (owner, Dec 2026). Exceptions
     (see each app's DECISIONS): GrainBox (two spaces, one grid per space on a rate axis, in its SPACE card);
     SonicPen (its own PITCH card — Scale, Key, low note, octaves — a note mapping, not a ±12 st range).
  3. **Background | Hide Guides (G)**, half the width each. *Background*: label + a colour **swatch**
     (28 px: white frame, the colour inside, border) that opens a colour picker (JUCE: `ColourSelector`
     with colour space and sliders in a `CallOutBox` next to the swatch, applied live). The swatch's
     tooltip gives the hex ("Field colour #ffffff. Click to change it"); **no hex label** next to it
     (owner, Dec 2026; Lauki and SpinDrum drop theirs). Default white; it is the colour of the field, under the guides. Saved with the session
     (`backgroundColor` in Lauki, `bgColor` in Slicer: **new apps use `backgroundColor`**) and reset by
     `reset to default`. *Guides* button: "Hide Guides (G)" / "Show Guides (G)", `active` style while
     the guides are hidden, a toast or status line when it changes; same as the `G` key.
  4. **Background image** (owner, Dec 2026; **every app with a field**; first in Clinamen). The user puts a picture of theirs behind the field: a
     score, a graphic score, a map, a photo, a drawing to play over. It is only seen: it never controls the sound.
     - *Row Image*, under Background: label + a button, `Load Image` (with an image: its file name, cut with "…"; a click chooses another) + `×` (danger,
       22 px) that removes it. With an image, two more rows: **Amount** (0 to 100 %, starts at 35 %, double-click = 35 %) mixes it with the background
       colour, so that items and guides read well; **Fit**: `Stretch` (default) | `Crop`. Without an image these rows and the `×` are hidden.
     - *Stretch* by default because positions are relative to the field: each item stays on the same point of the image when the window
       changes size. *Crop* fills the field and keeps the proportions, but the items move over the image when the shape of the window changes.
     - PNG and JPG (JUCE reads no WebP; a web page also takes it). An image **dropped on the window** is the background too, also over an item;
       audio and `.json` files as before. A file that cannot be read: a toast, and the image there was stays.
     - Under everything: colour, image, guides, items. `G` hides the guides, not the image. Seen in full screen too.
     - Draw it **once** into a cached layer (key: field size, display scale, colour, image, Amount, Fit), never scaled on every frame.
     - *Sessions* **link** it, like the samples (owner, 24 Dec 2026; before, they carried a copy): `image: { path, name, amount, fit }`, next to the
       background colour (`settings.image`, or wherever the app keeps the colour), in the file and in the plugin state. No image data in either.
       Found like a sample (§5; `SessionStore::resolveFile`). Not found: the plain colour, a toast with its name, and the link stays in the
       session, so that saving again does not lose it; the row shows the name and `×`. Load and scale it off the message and audio threads;
       in memory, no larger than the screen needs.
     - Sessions already saved with the copy inside (`data`, no `path`) still open and show it, and keep it when saved again. No new ones are made.
     - **Clinamen is the exception** (owner): a web page cannot see paths, so its sessions keep a reduced copy, `image: { name, id, amount, fit, data }`:
       a data URL of up to 1600 px and about 600 000 characters, each image once in the state. Pictures that *are* the sound (SonicPen's drawings
       and photos) are not a background: they stay inside the session.
     - `reset to default` and `new session` remove it, like the background colour.
     - **Help**: say it in SETTINGS, with what it is for: "a score, a graphic score, a map or a photo to play over".
     - *Phones' photos*: JUCE ignores the orientation in the EXIF data, and they would lie on their side: turn them (`BackImage` does).
       Read the size in the header first and refuse the huge ones, before they take the memory.
     - *Thin lines* (the staves of a score) must weigh the same all over: reduce the image by averaging all that each pixel covers
       (`BackImage::resample`, from Slicer). JUCE's high quality filter looks only at the nearest pixels: some lines nearly vanish, others come out black.
     - *Folders* dropped on the window: ignore the pictures inside (sample folders often bring a cover).
     - *Ink*: guides and texts go white or black by the colour and the image together, not only by the colour.
     Code: Clinamen `web/index.html` (`backLayer`, `loadImage`, `setImage`, `keepImages`). JUCE: `templates/look/BackImage.h` (`load` a file, `unpack` the
     copy of an older session, `draw`); SpinDrum `Model.cpp` (`loadFieldImage`, `imageFromJson`).
  5. Then the app's own switches (Lauki: Loop crossfade, Pad animation), as two-segment toggles.
  6. `reset to default` at the end, on the right: it resets the settings, not the sessions.
  Code: Slicer `InspectorPanel.cpp` (`ColourSwatch`, `BackgroundPicker` in `PluginEditor.cpp`), Lauki
  `ui/InspectorComponent.cpp`.
- **The field is the whole window.** When porting an app whose original had a fixed, smaller stage
  (e.g. a Director movie of 800 × 600), the objects are not placed on a letterboxed copy of that stage:
  the whole usable area of the window (everything but the top bar and the side panel) is the field. Keep
  positions normalised (0..1) so they follow the window when it is resized, and when distances matter
  (a radius, a range), measure them in units of the field's height (e.g. the original's stage height =
  600 units, width = 600 × aspect), so circles stay round and the original's numbers still make sense.
  (StockSynth v0.1.0, owner decision.)

---

## 4. Standalone app

- Custom standalone (`JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1` + `StandaloneApp.cpp`): a copy of
  JUCE's `StandaloneFilterApp` whose window subclasses `StandaloneFilterWindow` and overrides the
  (private, virtual) `buttonClicked` to show an **Options menu with only "Audio/MIDI
  Settings..."**. No save/load/reset state there: that lives in the Session section (§5).
- **Maximise button**: `setTitleBarButtonsRequired (allButtons)` — called through
  `MessageManager::callAsync` from the editor's `parentHierarchyChanged`, standalone only.
  Calling it while the window is being built squeezes the editor to its minimum size.
- **Restore after maximise** is tracked by the app: store the bounds in a timer while not
  maximised; the maximise button's `onClick` toggles itself — the second click calls
  `setFullScreen (false)` and restores the bounds. On Linux with the non-native title bar the
  second click did not restore (the peer re-reads `_NET_WM_STATE`).
  The click leaves the keyboard focus on the title bar and the shortcuts stop working: give it back to the editor
  (`grabKeyboardFocus` in the same `onClick`).
- Opens at a size where the whole side panel fits without scrolling (Lauki 1280×950, Slicer
  1280×780), clamped to the screen's user area; never at the minimum (Lauki 760×480, Slicer
  960×600).
- The app reopens with the state it was closed with (the standalone saves the plugin state in its
  settings file: `~/.config/<App>.settings`, `~/Library/Application Support/<App>.settings`,
  `%APPDATA%\<App>.settings`). The only sessions in the binary are the four presets (§5); the only
  sample, the one below.
- **A sound inside every app that plays samples** (owner, 26 Dec 2026), so that something sounds when it is opened for the first time:
  - One short sound (more only if the app needs it, as WireSampler's eight buffers), under about 1 MB in all, as binary data. The owner chooses it and confirms that it may be distributed.
  - The first time the app runs (no saved state), it is in the library and the items have it, so Play or a click sounds. The app opens stopped, as always, at a
    moderate level. A plugin: the same, in a new instance.
  - The level depends on how many items sound at once: in Lauki a peak of -10 dBFS (at -6, nine loops went over 0). If it loops, no seam: the end of the cut is
    mixed with what came before its start (Lauki, 60 ms).
  - It is a sample like any other: its name in the menu, it can be deleted, and then it does not come back by itself. It is not added to the library of somebody who
    already used the app, nor to their sessions.
  - Sessions keep the path of each sample and this one has none: write it as built in, with its name, and find it in the binary when opening. An older
    version, or another app, treats it as a missing file: check that it says so and does not fail.
  - Presets are the same as before: they play the sound that there is (§5), which the first time is this one.
  - Not in apps with synthesis (Clinamen, SonicPen). The first app that does it proposes the common code for `templates/`.
  - To try it where the app has already been used (Linux): with an empty home, which leaves the user's settings alone (Slicer): `HOME=$(mktemp -d) ./<App>`.
- **JACK on Linux** (every app, from Lauki v0.3.0): `JUCE_JACK=1` on Linux only
  (`if(UNIX AND NOT APPLE) target_compile_definitions(<App> PUBLIC JUCE_JACK=1)`). JUCE loads libjack at
  run time, so there is no new run-time dependency; the headers come from `libjack-jackd2-dev` (CI apt list).
  With jackd or PipeWire's `pipewire-jack` the app is **one client** in qpwgraph / Helvum / Carla (ALSA
  through PipeWire shows up as two nodes, capture and playback).
  - **The first time on a machine** (flag `jackChecked` in the settings file, so also over an audio setup saved by an older version): if a JACK server answers, switch to
    JACK and save it at once, in case the run does not quit cleanly. No server: ALSA as before. `scanForDevices()` never starts a server.
  - **The card is the default one of the system, at every start, until the user chooses another** in Audio/MIDI Settings (owner, 27 Dec 2026; in StockSynth it opened the
    laptop's card and not the USB one). PipeWire gives its default device first in the list. Before, the one of the first start was saved as if the user had chosen it, for
    ever. Now the app saves apart what it sets by itself (`audioSetupByApp`) and changes it only while the setup is still that one. An install of before keeps its card.
    **The microphone too** (found by Clinamen): JACK's list of sources also has what the computer plays and the app's own ALSA client, which JUCE opens before the move to JACK;
    that one was saved and at the next start did not exist. Only devices with `capture_` ports count; with none, no input.
    Code: `templates/standalone/SystemSoundCard.h`, called in `createPluginHolder` (`StandaloneApp.cpp`).
  - Test with two false cards: PipeWire, `pipewire-jack` and WirePlumber (without its bluetooth part, which wants logind; 0.4 exits if `bluetooth.lua.d` is empty: leave an empty `.lua` in it) under `dbus-run-session`, two
    `support.null-audio-sink` nodes, and `pw-metadata 0 default.configured.audio.sink '{ "name": "usb" }' Spa:String:JSON` (without the type it does nothing).
  - JUCE registers one JACK port per channel of the device (e.g. `in_1..in_4` with a 4-input card); the
    extra ones stay idle (owner decision: no JUCE patch).
  - Apps with inputs that never reach the output (Lauki: input only feeds sampling) keep the input
    unmuted (`getMuteInputValue().setValue (false)`); JUCE mutes it by default to avoid a feedback loop.
    Output-only apps (SonicPen) get only `out_1`, `out_2`.
  - Test in a session without audio: `apt install jackd2`, `jackd -n test -d dummy &`,
    `JACK_DEFAULT_SERVER=test`, a fake ALSA card in `$HOME/.asoundrc`
    (`pcm.!default { type null hint { show on description "Null" } }`), run the Standalone with an empty
    `HOME`, check `jack_lsp` and `audioSetup` in the settings file. With no ALSA device at all JUCE already
    opens JACK as the default, and since nothing was chosen explicitly `audioSetup` stays empty: harmless.

---

## 5. Sessions

The whole state of the app can be saved as a session and switched live.

- **File**: JSON with `"app": "<App>"`, a schema version, all settings, and the samples:
  `samples: [{path, name}]` + `activeSample`. Suggested name `<app>-<sample>-<date>.json`
  (lower-case app name first, so sessions of different apps are told apart).
- Sessions whose `"app"` is another app are refused (files without `"app"` are accepted). An app that changed
  its name opens its old ones too: `SessionStore::olderNames` (Clinamen, `{ "Circles" }`).
- **Renaming an app** (owner, 2 Jan 2027; done in WireSampler, formerly Shell), so that nobody loses anything:
  - Sessions: `store.olderNames = { "Old" }`, and the same in the app's own check of `app` when it applies a session, if it has one, or it refuses the old ones.
  - Standalone: when it starts, if the new settings file is not there and the old one is, copy it: the sound card, the session list and the sounds go on.
  - `Music/<Old>/state` still counts as a state folder when a session is saved. Nothing in `Music/<Old>` is moved, tidied or deleted.
  - The title in the top bar and in the Help is measured (`GlyphArrangement::getStringWidth`), not given a fixed width, or a longer name is cut.
  - The bundle id, the plugin code and the LV2 URI changed too, because no version was out: to a DAW it is another plugin. In an app already released, ask the owner first.
- Loading samples: absolute path if it exists, else by name **next to the session file**; missing
  ones are reported in a toast. If exactly those files are already loaded, nothing is
  reloaded (switching stays instant).
- The **session list and the selected session are part of the plugin state** (saved with the DAW
  project and with the standalone), so they survive closing the app.
- **Panel layout** (card "SESSIONS"):
  - Row 1, height 22: label `Session` · 6 px · combo (rest of the width) · 6 · `×` (danger,
    width 22) · 6 · `Save` (dark, 40) · 6 · `Import` (normal, 50).
  - 4 px gap.
  - Row 2, height 20: `new session` (ConfirmButton, normal, 84) on the left. `reset to default`
    (ConfirmButton, danger, 104) is the last row of the SETTINGS card (owner, 24 Dec 2026).
  - Combo texts: "No sessions" (empty list), "None selected".
- **Behaviour**:
  - Picking a session applies it; **picking the selected one again reloads it** (a plain JUCE
    ComboBox does not fire then: use a `ReselectComboBox` that overrides `showPopup`).
  - `×` removes the selected session from the list (the file is kept), no confirmation; enabled
    whenever a session is selected (update it in the combo's `onChange` too).
  - `Save`: file chooser with the suggested name; the saved session becomes the selected one. Written whole or not at all (`SessionStore::writeWhole`): JUCE's `File::replaceWithText`
    says true with the disk full and leaves an empty file. And not `withFileExtension` on a name that somebody wrote: it takes the `.2` of "live 1.2" for an extension.
  - `Import`: multi-select chooser, adds only the chosen files, applies the first one, reports
    files that are not sessions of this app.
  - `new session`: start from scratch (Slicer: removes the samples and resets the settings;
    Lauki: keeps the library, empties the pads). No session selected afterwards.
  - `reset to default`: every setting back to default, keeps samples and list; does not touch
    play.
  - **Switching never starts or stops playback.** New samples load in the background while the
    old ones keep playing, then the library is swapped in one go. (Lauki: pads are replaced, so
    their loops stop.)
- Tooltips (Slicer wording): × "Remove the selected session from the list (its file is not
  deleted)"; Save "Save the session (settings and loaded samples) to a JSON file"; Import
  "Import <App> session(s): select one or several files"; new session "Start from scratch:
  …"; reset "Back to the default settings (keeps the samples and the session list)".

### One session code

Every JUCE app uses `templates/session/SessionStore.h` and `SessionRow.h`, **copied without changes** (owner, 24 Dec 2026). Slicer and Lauki,
which had their own, move to them **before** adding the presets, as a step of its own (its own commit, tests passing).

- `SessionRow` has no `reset to default`: it is the last row of the SETTINGS card, drawn by the app. The local versions that
  hid it (`setResetShown`, `showReset`) go away.
- `setNewSessionTooltip`: each app says what its `new session` does with the samples and the items (Slicer removes the samples, Lauki keeps them).
- **Nobody loses sessions**: states saved by earlier versions must still open, with the same list and the same one selected. Test it with a state
  written by the last release.
  - Slicer: its state has the same format (`sessions`, `selectedSession`): `fromState` reads it as it is.
  - Lauki: its state has a `SESSIONS` child (`active` index; per `SESSION`: `name`, `file`, `json`). Lauki's own code turns it into the
    properties `sessions` (a JSON array of `{key, file, data}`) and `selectedSession` (a key) and then calls `fromState`; the store does not
    know about it. The key is the file name with `.json` (Lauki's `name` has no extension) and is unique: two sessions with the same name need different ones. Only when the state has no `sessions` property.
    New states are written with `toState`. `SessionStore` sorts by name; Lauki's list was in the order of loading.
- If an app needs something the store does not do, it is added to the template first.

### A session in one file, with its sounds

`templates/session/SessionPackage.h`, used by `SessionStore` (owner, 1 Jan 2027: "prepare the format"). Tried first in WireSampler; **for every app, each in its turn**
(owner, `SYNC.md` row 47). An app may copy the new `SessionStore.h` before: it needs `SessionPackage.h` next to it, and without `setSaveWithSounds` nothing is seen.

- **Save stays as it is**: a small JSON with links to the files. `save with sounds` (row 2 of the card, on the right) writes everything in one file, to keep it or take it to another computer. The owner worries
  about the size, so the big file is only made when it is asked for, and the toast says how big it is.
- **The file**: `<name>.ixisession`, a zip with `session.json`, `sounds/` and `images/`. The JSON is the app's own, with `"package": 1`, and the `path` of each file inside says where: `sounds/kick.flac`. Any object
  with a text `path` is a link, so no app changes its format. `builtin:` stays: that sound is in the app. Renamed to `.zip` it opens anywhere, and `session.json` then finds its sounds.
- **Always inside**: the imported sounds, the recordings and the background image. What is not found is named in the toast, in red.
- **FLAC where nothing is lost**: WAV and AIFF of 16 bits stay in 16, the others go in 24. A floating-point file over 0 dBFS goes as it is, and so does what is already compressed. A file used several times goes in once.
  Measured on the sounds that come with the apps (16 bits): from 33 % of the WAV (Slicer's `snake`) to 88 % (noisy ones of WireSampler). Do not promise half.
- **To open it**: Import, or drop it on the window. Its files are written once to `Music/<App>/sessions/<name>-<number>/` and from there on it is a session like any other: an app's loading code does not change. The
  number comes from the content, so another file of the same name touches nothing. If that folder is deleted, picking the session writes it again while the `.ixisession` is there. Nobody deletes those folders but the user.
- **Limits**: 2 GB. Only sounds and images are written, by their name alone, never outside that folder. Writing goes on a thread of its own; opening, on the message thread.
- **In an app**: `row.setSaveWithSounds` -> `store.saveWithSoundsDialog (chooser, lastDirectory, sampleName, done)`; `done` comes twice, at the beginning and at the end, so take a SafePointer. Where files are
  dropped, `SessionStore::isSessionFile (f)` in place of `hasFileExtension ("json")`. An app whose sounds may have no file yet (WireSampler) gives `snapshotWithFiles`, which writes them first where they can stay. One line in
  the Help. Look for a sound in the library by its path; by its name only when
  that file is not there, or a `rec-001.wav` of another computer plays this one's. Tests: save, delete the sounds, import, and it sounds the same; the same with another sound of that name in the library; a missing one.

### Presets

Every app comes with **four sessions inside** (owner, 24 Dec 2026), in the Session menu from the first start.

- **The same four roles in the same order**, so that the apps feel like one family:
  1. **Calm**: slow, few elements, room to listen.
  2. **Rhythm**: clear pulses or loops.
  3. **Melody**: pitches in a scale or the harmonic series (where there is no pitch axis: contrast between registers or timbres).
  4. **Extreme**: the far end of what the app does, still at a safe level.
- **Files**: `presets/1 Calm.json`, `2 Rhythm.json`, `3 Melody.json`, `4 Extreme.json` in the repo. The names are the same in
  every app, are the text in the menu (the number keeps them first) and are the id in saved states: never rename them once
  released. Improving what is inside is fine.
- **Format**: a normal session of the app, saved by the app itself, with `"app"` and the schema version. Then take out
  `samples`, `activeSample`, every sample index, name and path (also per item: WireSampler's `buffer`) and the background image.
  No paths or names from anybody's computer.
- **The user's background image stays too**, with its Amount and Fit: a session without `samples` and without `image` does not touch it. A normal session
  without an image removes it, as before. (First in Clinamen.)
- **No samples: the user's sound stays.** A session without the `samples` key keeps the library, and each item keeps the sound it has;
  an item without one takes the active sample. An app that makes its items again goes by number: the new item 1 takes the sound of the
  item 1 there was. With nothing loaded, the items that need a sample are silent and the toast says so
  ("Preset "1 Calm" loaded. Load a sample to hear it."). It must be true: the first sound loaded or recorded after that goes to **all** the
  items of the preset without a sound, also where a sound loaded with none selected is only for the next items (SpinDrum). Items with a synthetic source (Clinamen, SonicPen...) sound at once.
  **Check this in `applySessionJson`**: in GrainBox, StockSynth and WireSampler a session without samples emptied the items. GrainBox,
  StockSynth and SpinDrum always write `samples`, even when empty, so their own sessions behave as before; check it in the other apps. WireSampler has no
  `samples` key, only a `buffer` per shape: it is written even when empty, so there a shape without the `buffer` key keeps its sound.
- **Behaviour**: they work like any session (pick, pick again to reload, ×), and do not start or stop playback. The app does not pick
  one by itself: it opens as before, with "None selected" the first time. They also appear for people who already use the app.
  × takes one off the list for good (kept in the plugin state); it comes back by importing its file from `presets/`.
  Save after changing one writes a new file, as always: a preset is never overwritten.
- **Code**: `SessionStore::addPreset`, in the constructor after `looksValid`, and
  `juce_add_binary_data(<App>Assets SOURCES ... "presets/1 Calm.json" ...)` (the symbol is `BinaryData::_1_Calm_json`).
  Slicer and Lauki move to the common session code first (see "One session code" above).
  Web prototypes: the same four files, inside the page.
- **Tests**: the four load; with nothing loaded, the first sound loaded afterwards is heard in every item of the preset; none has `samples` or a path; applying one keeps the loaded samples and the sound of the items, and does not touch Play;
  a state saved before the presets shows them; a removed one stays removed after save / restore; the output of each stays under 0 dBFS, measured with the limiter off, or the test always passes.
- **The user listens to the four** before the merge. The help mentions them in the sessions part.

---

## 6. Audio engine conventions

- Box/automatic motion runs on the **audio thread**, so it works with the editor closed and when
  rendering offline.
- **A limiter at the output of every app** (owner, 26 Dec 2026): `templates/source/Limiter.h`, from Clinamen, after Vol and before the meters, Rec WAV and what
  SAMPLING takes from the output. It acts only over 0 dBFS, on both channels alike; under it the sound is the same, 3 ms late.
  - `Limiter` ON | OFF in the SETTINGS card, on by default, with a line in the Help. It is saved in the session and in the plugin's state; an old session without it opens with
    it on, so only those that went over 0 dBFS sound different.
  - `setLatencySamples (ixi::Limiter::latency (sampleRate))` in `prepareToPlay`. The delay is the same with it off: the switch makes no click and the host does not have
    to compensate again. Tests that compare the output with a time or a sample must count it.
  - An app that places its sounds by the host's song position: in Ardour 8.4 they come 3 ms after the beat (measured by SpinDrum's session), because Ardour gives a
    plugin the position of its output, not of its input. Left as it is: 3 ms are not heard, and other hosts may do it otherwise.
  - An app that records its own output on the beat (WireSampler): the output is 3 ms late, so a slot that starts on the beat would hold 3 ms of what came before. There the
    sampler gets everything that late, the input and the beat too, and a sound that starts late starts that many samples in (`ShellEngine`, `startAhead`).
  - "Absent = on" needs nothing in the plugin's state: in JUCE 9.0.6 `APVTS::replaceState` puts a parameter that the old state does not have at its default (read in its
    code and tried, 26 Dec 2026; this guide said the opposite for some hours). Setting it by hand, as StockSynth and Clinamen do, does no harm. In a session it is the app's
    own reading that has to take the default.
  - **It must not pump** (owner, by ear, in StockSynth, 26 Dec 2026; the first version recovered at one speed, 400 ms). Now it comes back fast from a single peak and slowly
    while there are many. With 16 loops far over 0 dBFS the volume moves about half as much as before. Far over, it always moves a little: the cure is a lower Vol.
    Switched off, the volume is back in about half a second (it took several; owner, in StockSynth, 27 Dec 2026).
  - **It says when it works** (owner, in StockSynth, 27 Dec 2026): the meters come after it and never go over 0 dB, so nothing else tells. While it turns the output down by
    0.1 dB or more, an amber `Badge` (`Tone::warn`) next to the name `Limiter` in SETTINGS says how much, "-9.8 dB": `takeReductionDb()` at each tick of the panel, and the
    most of the last second, so that it can be read. The tooltip and the Help say what it is and that a lower Vol makes it go.
  - An app that stops computing when nothing sounds goes on until `empty()`.
- Parameters through `AudioProcessorValueTreeState`; changes from the UI with
  `beginChangeGesture / setValueNotifyingHost / endChangeGesture`. Layout/positions that move by
  themselves are state, not parameters.
- **A playhead never stays outside its loop**: when the loop moves away (node dragged, random,
  automation, session), it jumps in with a short crossfade (Slicer: after 40 ms out, 5 ms fade out
  + 5 ms fade in; Lauki: checks every 32-sample sub-block, 2 ms fade). Region edits relocate at
  once on mouse-up.
- **Detune of an object is random and changes** (owner, 29 Dec 2026: "all as Clinamen and Lauki"): up to ±100 cents, after the pitch grid, drawn again at every start, every blow and
  every pass of a loop, applied at once; what sounds without a break wanders slowly (Clinamen: Lines, Spectral, Breath). Not one draw that stays (tried in WireSampler).
  Not in every app (owner): Slicer has its own, a fixed one between its first and last layer (the Grey node, sideways), and GrainBox its random rate per box; both stay.
  Not asked for in SpinDrum. StockSynth may get one (SYNC.md, "To think about").
- **A loop that must keep time lasts exactly its length on every pass** (owner, 29 Dec 2026, in WireSampler): the crossfade takes no time from it. The next pass starts at the exact
  point and the one that ends fades out under it, over the samples that come after its end; where there are none, the sound goes on with its own last period: `templates/source/LoopEnds.h` (WireSampler). Not read back as in a
  mirror: with a low tone that knocks (owner). Under some 33 Hz it does not find the period. A crossfade before the loop
  point makes each pass shorter: with 5 ms, 0.1 s in 20 passes. Test it over 100 passes or more. Code: WireSampler `dsp/ShellEngine.cpp`.
  `LoopEnds::stretch` (a pass reads up to 1.5 % more or less, so that a tone meets itself in step) is only WireSampler's, with its switch `Smooth loops`.
- **Forward, Reverse, Mirror** (owner, 1 Jan 2027, tried in WireSampler): every app with Reverse has Mirror too, the sound played there and back.
  - One button with three states instead of Reverse; a click goes to the next one. It says the state: `Forward` (not lit), `Reverse`, `Mirror`; `Mixed` when the items of the card differ,
    and then a click puts them all in Forward. Tooltip: "How the loop plays; a click goes to the next: Forward, Reverse (backwards), Mirror (there and back)."
  - Session: `reverse` as it was, and `mirror: true` written only when it is on; absent = off, and with it on `reverse` does not count. The same with a host parameter: `reverse` stays
    the switch that it is, with its id, and Mirror is a new one, so that projects and automation go on working.
  - Engine: the head goes on forwards over twice the region and what it reads is folded at the two ends, so there is no jump and no crossfade there. One pass is there and back: twice
    as long, and the detune is drawn once in it. Changing the state, or dragging the region, goes on from the same place of the sound, under a short crossfade. The playhead goes back too.
  - Test: no step at the turns, the length of a pass, the playhead inside the region, no clicks when it changes. Code: WireSampler `dsp/ShellEngine` (`Fold`, `refold`), `Model::setWay`,
    `InspectorContent::nextWay`.
  - To ask the owner in the app's turn, with a proposal: in Lauki, where it goes in GATE | LOOP | REVERSE, and what it does in a one-shot; in SpinDrum, whose blow sounds once, whether there
    and back may last twice as long.
- **A recorded sound played faster is read without aliasing** (owner, 30 Dec 2026, heard in WireSampler): `templates/source/CleanReader.h`. Cubic Hermite, not linear, up to the original
  speed; between 1 and 1.1 times, `mix()` of both; from there only the clean one. The speed is the real one, with the file's sample rate against the device's. Example: WireSampler's `readAt`.
  Eight stereo voices take 5 % of a core at +12 st, 9 % at +24, 17 % at +36: with many voices or grains at once, measure it in the app and tell the owner before going on.
  Saved sessions sound a little different when the pitch goes up: say so in the notes of the Release.
- Stop with a short fade-out (30 ms), never a hard cut.
- Master gain (smoothed, tau 15 ms): the per-sample loop only while the gain moves; once settled
  (|target − current| < 1e-6, then current = target) one `FloatVectorOperations::multiply` per output
  channel, and the meter peaks from `buffer.getMagnitude`. Take the channel pointers once per block, not
  per sample. (Slicer code review, Dec 2026.)
- Sample loading on a background thread pool; the audio thread swaps samples through a spin-lock
  and keeps the old one alive (graveyard) until released. A whole file decoded to float can take
  gigabytes, and a damaged FLAC / Ogg header can claim hours (JUCE 9 does refuse a WAV whose data chunk
  is longer than the file): refuse files over a length limit (Slicer: 30 minutes) and catch
  `std::bad_alloc` around the allocation, since an exception on the loader thread terminates the app
  (or the host). The job checks `ThreadPoolJob::getCurrentThreadPoolJob()->shouldExit()` between files
  and between chunks of the read, so destroying the processor does not wait for a long load.
- Rec WAV: records the master output (24-bit stereo; a mono output is written to both channels). The
  audio thread only **try-locks** the writer (`SpinLock::ScopedTryLockType`; skip the block if it is
  taken), never a `CriticalSection`; count the frames written, so stopping with none (engine suspended)
  deletes the empty file and says "Nothing was recorded" (JUCE's WAV header is ~100 bytes, so a
  "file larger than 44 bytes" check does not work).
- **SAMPLING card** (apps with a sample library; Lauki v0.3.0, Slicer): records an input, the
  app's own output or both into a **new library sample**. Sources: Input 1, Input 2 (mono files),
  Input 1+2, `<App> output` (after the master), Input + `<App> output` (stereo); fixed while recording.
  Mini meter in the title row (−60…+6 dBFS, amber mark = Start at) and a badge READY / WAITING /
  ● REC m:ss.s. **Start at** threshold (all the way left = off, record at once; otherwise wait for the
  level and keep ~10 ms of pre-roll). **Gain** slider under Source: -24..+24 dB, step 0.1, double-click = default, **one value per
  source**, applied before the meter and Start at (what they show is what is recorded). An item plays its sample below
  its own level (item volume, headroom, pan law, master), so each time the app's output was sampled and played again it came back
  quieter. So the default of the two sources with the app's output **is that loss, in dB** (measure it: one item at its
  default volume, pan centre, default master; Clinamen 12.4), and 0 dB for the inputs. Check: sample
  the output into the item that plays it four times in a row; the level must stay within 1 dB. Exception: StockSynth, where the level depends on the distance to
  the microphone (0 dB at it, 5 to 8 dB lower in a box's first place), so one default fits one distance only: the owner leaves it at 0 dB (26 Dec 2026). **Into selected** switch (off: armed for the next item clicked;
  on: to the selected items, see §3). Button "Sample" / "■ Stop (R)", shortcut `R`. Every recording is
  written while it records (`ThreadedWriter`, **32-bit float WAV**, so output above 0 dBFS never clips)
  to `~/Music/<App>/recordings/rec-NNN.wav` (next free number) and then loaded like an imported file:
  no memory-only samples, sessions and the plugin state find it by path. **1-minute limit.** The card's
  settings are plugin state, not session data. Audio side: preallocated buffers only; `captureInput`
  before the output is written into the buffer, `process` after the master; `process` returns at once if
  `prepare()` has not run yet (its scratch buffers are still empty). Code:
  Lauki `plugin/Source/SampleRecorder.{h,cpp}` (no Lauki dependencies).
  - **From Waiting to Recording by `compare_exchange_strong`**, never a plain `store`: if the user stops while the audio thread is in that block, the store sets
    Recording again after `stop()`, and the card says REC with no file behind until the next `R` (Clinamen, Dec 2026: 1663 of 4000 starts and stops in a test, 0 after).
    `int waiting = (int) State::Waiting; state.compare_exchange_strong (waiting, (int) State::Recording);`
    Test: 1500 starts and stops against a thread that calls `process()`; none stays in Recording (StockSynth).
  - **When the sample rate changes, what is being recorded ends**, SAMPLING and Rec WAV, and it is told in red (`prepareToPlay` with another rate: the sound card was
    changed). If not, the file goes on with the rate of its header, and from there on it plays at another pitch (Clinamen, Dec 2026).
  - `R` held repeats: only the first press counts, as with Space and V, or it starts and stops again and again.
  Not in WireSampler (owner, 29 Dec 2026: "it makes no sense in this app"): there sampling starts on the beat and goes on round the slots. And what keeps a sound from being
  sampled over is called **Protect**, with a small umbrella: Lock and the padlock, in every app, hold the pan or the pitch.
- **Optional audio input** for sampling: a stereo input bus (mono accepted), enabled by default only
  in the Standalone; disabled by default in VST3/LV2 (the host may enable it; not every host feeds an
  instrument); an instrument AU (`aumu`) gets none. The input is **never sent to the output**, so the
  Standalone keeps it unmuted (§4). Input-only sources refuse to start without input channels (toast).
  **Also when the host bypasses the plugin**: override `processBlockBypassed` to clear the buffer
  (and the MIDI); JUCE's default leaves the input channels as they are, so a bypass passes the input
  through. The buffer has max(in, out) channels: render and meter `getTotalNumOutputChannels()`
  channels (a mono output with a stereo input gets two; the host hears the first, which must carry
  the mono downmix). (Slicer code review, Dec 2026.)
- **Threads in plugins**: assume any host call can come from another thread. The LV2 wrapper on
  Linux has its own message thread, so `get/setStateInformation` and the destructor arrive on the
  host's thread, while the plugin's message thread keeps running timers, UI and callbacks on the
  same model. Applying the state directly on the calling thread is not safe either, and never
  `callAsync ([this] …)` unprotected. Common fix: `templates/snippets/TimedMessageLock.h` (Slicer) —
  take the message-thread lock with a time limit in get/setStateInformation and in the destructor;
  if it can't be taken (JUCE-based hosts block their message thread while asking for the state:
  an unbounded `MessageManagerLock` deadlocks), getState returns a cached state and setState is
  applied just after on the message thread. Forget that waiting state only when the cache already has it: before,
  a host that saved at that moment got the old one (Clinamen, Dec 2026). Test of that: a listener called while the state is
  being applied starts a thread that asks for the state, and it has to get the new one (StockSynth). Test: load the LV2 in a
  host, change the sample rate several times (it re-instantiates and calls get/setState from the
  host thread), repeat ~25 times.
- **Following the host's transport** (apps whose events fall on the song's beat grid; SpinDrum v0.1.x,
  found testing in Ardour 8):
  - **A start on an event plays it.** When the host starts, loops or seeks, the app places its objects
    at the new position; if that position is exactly on an event (play from bar 1, a loop that starts on a
    beat), the event must sound on the first sample, as it would if the song had been playing before it.
    Placing everything silently on a jump loses the downbeat.
  - **LV2: JUCE gives no beats.** JUCE's LV2 wrapper passes the song position in samples, the tempo and
    the bar count, but drops the host's `time:beat` (`getPpqPosition()` is empty). Beats = samples x the
    current tempo is wrong after any tempo change in the song. While the song plays on (each block starts
    where the last one ended) add the beats up block by block at each block's tempo; use samples x tempo
    only after a start, seek or loop. What remains: up to one block at the old tempo per tempo change
    (Ardour: 3 ms), and a start in the middle of the song after a tempo change is still off the grid.
    VST3 / AU get the beats from the host.
  - Test: a host test whose play head counts samples on its own (not derived from the ppq), with a tempo
    change in the song. A real DAW, headless: Ardour (Ubuntu package) makes a session with `ardour8-lua`
    (Dummy backend), the plugin state is written into the session (LV2: `plugins/<id>/state1/state.ttl`;
    VST3: the `<chunk>` preset in the `.ardour` file; VST3 needs a scan first with
    `/usr/lib/ardour8/ardour-vst3-scanner`), `ardour8-export` renders it, and the onsets are measured
    against the grid. A copy of the LV2 left in `~/.lv2` makes JUCE's host test see two bundles with the
    same URI: remove it before `ctest`.

---

## 7. CI (GitHub Actions)

`.github/workflows/build.yml`:

- Triggers: `push` with `branches-ignore: ['main']` and `tags: ['v*']`, plus manual
  (`workflow_dispatch`); **no `pull_request`**. `paths-ignore: docs/**, **.md` (documentation-only
  pushes do not build; tags always do).
- A `plan` job builds the matrix and a `full` flag:
  - **work branches → Linux Standalone only** (`--target <App>_Standalone`, no tests, no pluginval,
    the package holds only `Standalone/` — JUCE creates empty VST3/LV2 folders at configure time);
  - **`main` and pull requests → nothing**;
  - **`v*` tags and manual runs → full build**: all formats on Linux, macOS, Windows, tests and
    pluginval. The tag build is the last release check (the `release` job needs every build). Manual run
    from a session: `gh api -X POST repos/<o>/<r>/actions/workflows/build.yml/dispatches -f ref=<branch>`.
  (A fixed `include` cannot be filtered: an include that matches nothing becomes a new entry.)
- Runners: `macos-latest` (universal), `windows-2022`, and Linux on **`ubuntu-22.04`** (glibc
  2.35, so the binary runs on older distros). Linux apt deps: ALSA, JACK, X11 libs (including `libxi-dev`: JUCE 9 needs
  `X11/extensions/XInput2.h`), freetype, fontconfig, ninja, xvfb, openbox. Linux runs the tests
  with `scripts/run-gui-tests.sh` (Xvfb + openbox: JUCE windows need a window manager).
- Actions on current versions (Node 24): `actions/checkout@v6`, `upload-artifact@v6`,
  `download-artifact@v7`.
- **Packaging** (same in every app):
  - Folder `<App>-<ref>-<Platform>/` with JUCE's artefact folders as they are (`Standalone/`,
    `VST3/`, `LV2/`, `AU/`) + `LICENSE` + `README.md`.
  - Actions artifact: upload the **folder** (GitHub zips it once; no zip inside a zip).
    upload-artifact does not keep Unix permissions: the Linux binary may need `chmod +x`.
  - Release: one **`.zip` per platform** (also Linux), `<App>-vX.Y.Z-<Platform>.zip` —
    `ditto -c -k --keepParent` on macOS (keeps bundle symlinks), `7z a -tzip` on Windows,
    `zip -qry` on Linux (keeps symlinks and the executable bit).
- **Release job** (on `v*` tags, `permissions: contents: write`): downloads the zips and, if the
  release already exists (created on the web), `gh release upload --clobber`; otherwise
  `gh release create --title "<App> vX.Y.Z" --generate-notes`. Then, while macOS is unsigned, it appends the
  macOS opening notes to the Release (§8), so they are never pasted by hand.
- macOS: universal binary checked with `lipo`; optional signing with repository secrets (ad-hoc
  signature if there are none — Lauki `packaging/macos-sign.sh`, `docs/macos-signing.md`).
- macOS runners are sometimes cancelled for lack of capacity: "Re-run failed jobs" (Clinamen: "cancelled" after 15 minutes without having started, "not acquired by Runner"). Lauki 0.5.0 needed
  four attempts; `gh api -X POST repos/<owner>/<repo>/actions/runs/<run>/rerun-failed-jobs` repeats only what is missing. The Release has no packages until all three are built.

---

## 8. Versions and releases

- Tags **`vX.Y.Z`**, semantic versioning, **0.x.y until the user considers the app finished**
  (then v1.0.0). First release of a new app: `v0.1.0`.
- `project(<App> VERSION X.Y.Z)` always equals the tag; the UI shows `v<version>` next to the
  name; DAWs see the same version.
- Releases only when the user asks, from `main`. Batch fixes rather than one release per fix. Merging
  builds nothing: the tag build (three platforms, tests, pluginval) is the last check, and the
  Release is created only if it passes.
- **Order**: version bump on a branch named **`release-X.Y.Z`** (never `vX.Y.Z`: a branch with the
  tag's name makes `vX.Y.Z` ambiguous in git) → **full build of that branch** → merge → only then the user creates the tag on the
  new `main`. Tell the user explicitly "now you can tag".
- **Full build before the tag** (owner, 26 Dec 2026): a manual run on the release branch (§7), with the three platforms, tests and pluginval, and nobody has to ask for it. No
  merge and no "now you can tag" until it passes. Branch builds run no tests, and Lauki's first v0.4.0 tag failed in the tests of the three platforms. Check that the run
  was not cancelled: with the older `concurrency` group a push of the same branch cancels it (the template now has one group for each kind of run).
- **Tag created too early** (before the bump or a last change was merged; happened twice in
  Lauki v0.3.x): cancel the tag's run before it creates the Release
  (`gh api -X POST repos/<owner>/<repo>/actions/runs/<run>/cancel`), merge what was missing, and the
  user moves the tag: `git push origin :refs/tags/vX.Y.Z && git tag -d vX.Y.Z`, then tag again on
  `main`. Check that the tag points at the new `main` before watching the build.
- **The text of the Release comes with the request for the tag** (owner, 27 Dec 2026): whoever tells the user to create a tag, the app's session or the guide's, gives in
  that same message the description in English, whole and in one block ready to paste (what is new for somebody who uses the app, what was fixed, what may change in
  old projects), without waiting to be asked. The macOS note is added by the workflow.
- The **user creates the tag** (sessions cannot): on the web ("Draft a new release" → new tag on
  `main` → Publish) or `git fetch origin && git tag vX.Y.Z origin/main && git push origin vX.Y.Z`.
  CI builds the three platforms and attaches the zips.
- Old test releases are marked **pre-release** (by the user, on the web).
- macOS builds are **unsigned** (no certificate yet). Say so in the README **and in every Release's notes**.
  Right-click → Open is no longer enough on macOS 15 (Sequoia) and later, and plugins need their own
  command. **The release job adds this text by itself** (`templates/ci/build.yml`, step "macOS notes in the
  Release"): after the notes written on the web or generated, once (it checks for "not signed or notarized"),
  with the app's name, and not when the `MACOS_CERTIFICATE` secret exists. Nobody pastes it by hand (owner,
  Dec 2026; StockSynth v0.2.0). Change the app name in that step's `sed` when copying the workflow. The text
  (from Slicer v0.4.1; v0.4.0's notes, copied from GrainBox by hand, still said `GrainBox.app`):

  ```
  **macOS:** the packages are not signed or notarized yet, so macOS blocks them the first time:

  - **App:** right-click `<App>.app` → Open → Open. On macOS 15 (Sequoia) and later, try to open it once,
    then go to System Settings → Privacy & Security and click "Open Anyway".
  - **Plugins (VST3 / AU):** after copying them, remove the quarantine flag in Terminal, or the DAW may not
    load them:

        xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/<App>.vst3
        xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/<App>.component

    The same command works for the app: `xattr -dr com.apple.quarantine /path/to/<App>.app`.
  ```

---

## 9. README of each app

1. Title, then a paragraph saying what the app is (by ixi audio, what it does, how it is played).
2. **Screenshot** right after it (`docs/screenshot.png`, taken from the test snapshot at 50 %).
3. One sentence of history (e.g. "started as a Python / OpenGL desktop app (link)") — no ages or
   dates.
4. "How it works": short list of the main ideas; "Press Help in the app for the full description".
5. Platforms/formats table, Building, Building on GitHub, Releases, notes, License.

Screenshots for the user are rendered under Xvfb with a window manager (openbox) and driven with
python-xlib XTEST; crops with ImageMagick.

---

## 10. Pitfalls already hit (JUCE / platforms)

- `juce::String (x, 0)` is not "no decimals": with 0 JUCE writes the number in the C++ default format, with its decimals. Use `juce::String (juce::roundToInt (x))` (WireSampler).
- **Tests that passed on Linux and failed in the tag build** (Lauki 0.4.0, Dec 2026; branch builds run no tests):
  - *Windows*: processors as local variables overflowed the stack (13 of 200 KB in one function; Windows gives 1 MB). `std::make_unique`, and
    `-Werror=frame-larger-than=200000` for the test file with GCC and Clang (Lauki's `CMakeLists.txt`). If a
    test needs them there, `/STACK` in its link options (Clinamen's engine tests).
  - *macOS*: a plain word searched in a session's JSON (`fold`) was found in a path of `/var/folders`. Search for the key with its quotes.
  - *macOS*: Ctrl + click is the right button there. A test that holds the key uses `ModifierKeys::commandModifier` (Ctrl on Linux and Windows), and the hints say Cmd (WireSampler 0.1.0).
  - *Any, now and then*: a control that a timer updates was read before its tick. Call the tick first.
    And a glide of 150 ms looked at once, 60 ms after it began, had ended on a busy runner: try again until it is caught on its way (WireSampler 0.1.0).
  - *Top bar*: text is wider on macOS and Windows. Test it some pixels narrower than the smallest window (Lauki: 730 for 760); with no room, "Vol" goes and then its
    slider shrinks.
- **In VST3 the host sees 2080 parameters more**, "MIDI CC 1|0" and so on: JUCE's way of receiving controllers. A test that moves every parameter sends CC 120 / 123 and
  the app stops, only in VST3. `templates/tests/host_tests.cpp` leaves them out (Clinamen, Dec 2026).
- **Three cheap tests that found NaN in an engine** (Clinamen, Dec 2026): `prepareToPlay` with 0 Hz, a parameter that is NaN (in StockSynth
  one in Vol left the engine silent for ever: a glide that takes it in never comes back), and a float WAV with values like 1e30.
- **Two files with the same name, from two folders, dropped together**: if the library replaces by name, the second one takes away the first and the item is left with an id
  that is gone (a crash in Clinamen). Replace by the whole path and keep the id, as SpinDrum, GrainBox and StockSynth do, and test it.
- **"+0.0" on arm64** (first macOS build of Clinamen, Dec 2026): a value that should be 0 may come as 1e-17, and `v > 0 ? "+" : ""` writes a sign. Round first, then take the
  sign from the rounded number. The same expression is in the readouts of the other apps; whether it shows there has not been looked at.
- **The host test opens the plugin's editor**: run `ctest` (or the host test) under
  `scripts/run-gui-tests.sh`; without an X display it crashes in JUCE's `XEmbedComponent` right after
  "editor created". (GrainBox.)
- **ASan + UBSan run of the tests**: `templates/scripts/asan-build.sh` (an example from GrainBox: change the
  target names) builds the engine, plugin and host tests with `-fsanitize=address,undefined
  -fno-sanitize-recover=undefined` (RelWithDebInfo, `-O1`, IPO off, as `tsan-build.sh`) and runs them; any
  report stops the binary. JUCE 9.0.6's **LV2 host** (only the test host uses it) reads an uninitialised
  `bool` (`juce_LV2PluginFormat.cpp`, `ConfiguredEditorComponent::resizingSelf`, when the plugin's UI asks for
  a resize while it is being built): the script compiles the host test's `juce_audio_processors.cpp` again with
  `-fno-sanitize=bool`; the plugin keeps every check. (GrainBox v0.1.0.)
- **Synthetic mouse drags in the plugin tests**: a `mouseDrag` that checks
  `ModifierKeys::getCurrentModifiersRealtime().isAnyMouseButtonDown()` ends the drag at once with the tests'
  synthetic events; trust the event in `mouseDrag` and catch a lost mouse-up in the timer instead, so the tests
  can drag for real. (GrainBox.)
- **Field positions as host parameters** (GrainBox's boxes): a custom `NormalisableRange` whose
  `convertFrom0to1` / `convertTo0to1` is the app's own warp makes the parameter's normalised value equal the
  position on the field; a drag is `setValueNotifyingHost (position)` between `beginChangeGesture` /
  `endChangeGesture` (one gesture per drag, opened on the first movement) and the field just reads
  `getValue()`, so automation moves the item. (GrainBox decision 16.)
- **`unzip` is gone from the GitHub Windows runner** (Dec 2026): the pluginval step failed with
  `unzip: command not found` (exit 127) after the tests had passed, so the tag build made no Release.
  Extract with `7z x -y pv.zip` on Windows (`templates/ci/build.yml`). Apps that copied the template
  need the same change before their next release.
- `if (auto* a = juce::JSON::parse (...).getArray())` dangles (the `var` is a temporary): keep the
  parsed `var` in a local first.
- `setTitleBarButtonsRequired` during window construction → editor squeezed to its minimum size
  (use `callAsync`).
- KDE: un-maximising did not restore the size → track and restore the bounds yourself.
- A plain `ComboBox` does not fire `onChange` when the selected item is chosen again.
- Enabling a button only when a list is rebuilt misses user selections: update it in `onChange`.
- `clearLibrary()` that also stops playback made session switching stop the sound: swap the
  library instead.
- `-Wshadow`: constructor parameters named like base members (`text`, `label`) warn.
- Empty environment variables still count as "set" in test scripts.
- **No gesture that needs a letter, a number or Space held while the pointer moves** (found by the owner in WireSampler, M + drag, 31 Dec 2026): a laptop's trackpad on Linux stands
  still while such a key is down ("disable while typing" of libinput): the click arrives, the movement does not. Ctrl / Cmd and Shift do not do that (Alt neither, but the window
  managers take it), so WireSampler uses Ctrl / Cmd + drag. A mode that is switched on with a key was tried there, and the owner refused it: one cannot tell when it is on.
  Read in the driver's source by WireSampler's session, and tried by the owner on their laptop: M + drag did not work, Ctrl + drag does.
- macOS CI: `macos-14` labels disappear; use `macos-latest`. Node 20 actions deprecated → update.
- A PAT without the `workflow` scope cannot push workflow changes.
- LV2 on Linux: `setStateInformation` doing `callAsync ([this] …)` ran concurrently with the next
  `getStateInformation` (changing the sample rate re-instantiates the plugin) and corrupted the
  heap 1 time in 8 → message-thread lock with a time limit (§6, `TimedMessageLock.h`).
- Held keys on Linux: `KeyPress::isKeyCurrentlyDown` only knows the events; a lost key-up
  (KDE trackpad, focus change) leaves the key "down" forever → ask the X server with
  `XQueryKeymap` (dlopen `libX11.so.6` with RTLD_NOLOAD) on key events and in a timer.
  Reproduce with xdotool: keydown, switch focus, keyup.
- A drag cancelled from outside (Slicer: H opens Help in the middle of a node drag and resets the
  drag) must still call `endChangeGesture` for every gesture the drag began, or the host keeps the
  parameter "touched" and touch / latch automation goes on writing.
- Drags stuck after a lost mouseUp: in `mouseDrag` check
  `ModifierKeys::getCurrentModifiersRealtime().isAnyMouseButtonDown()`; in `mouseDown` end any
  previous drag.
- Partial repaint: when a component moves, also invalidate its old rectangle, or traces remain.
- **Idle CPU from the editor's timers.** Editors refresh their widgets from timers several times a second,
  so a setter that always repaints keeps the GUI busy while nothing changes (Slicer repainted ~35 buttons a
  second while idle). Setters compare before repainting (`IxiUiKit.h`: `StyledButton::setStyle / setFontPx
  / setRadius`); `setIcon` and similar setters that cannot compare are called only on a real change. Work
  done every frame (Slicer's field "signatures" that decide whether to redraw) reuses member scratch
  vectors (`clear()` keeps the capacity) instead of allocating new ones. (Slicer code review, Dec 2026.)
- JUCE's LV2 host on Windows/macOS does not detect an instrument without the LV2 spec installed;
  in tests read the bundle's `dsp.ttl`.
- `JucePlugin_VersionString` is missing in targets that compile the sources separately (tests):
  pass the version as a define.
- `juce::String` is UTF-8: `text[i]` and `length()` walk the string from the start, so an index
  loop over a big string is O(n²). The host test's state rewrite (`replaceBlobInText`) took ~110 s
  on SonicPen's state (PNGs in base64); convert once to `std::string` and loop on that (~3 s).
- MSVC: a lambda without captures cannot use a local `constexpr` variable (`constexpr int A = …;
  auto f = [] { return A * 2; };` fails with C3493; GCC and Clang accept it). Use the global constant
  or capture it.
- Layout tests that pass on Linux can fail on macOS: its fonts are wider (SonicPen's side panel took
  909 px on macOS vs 895 on Linux). Leave a few % of margin in "fits" checks.
- FileChooser patterns on Linux: JUCE passes them as they are to zenity / kdialog, which match them
  **case-sensitively**, so `"*.wav"` hides `SOUND.WAV` (found in SpinDrum's Load Sample(s); Lauki, Slicer and
  SonicPen had the same filter). Give both cases: `"*.wav;*.WAV"` (SonicPen builds them with a small
  `chooserPatterns ("png;jpg")` helper and tests it with a case-sensitive `matchesWildcard`). Mixed case
  (`Foto.Jpg`) stays hidden: `[jJ]`-style patterns would fix it on Linux but macOS's chooser does not
  understand them. `File::hasFileExtension` (drag & drop, checks) already ignores case.
- **A click on an empty part of the side panel must not give the keyboard to a menu** (SpinDrum, Dec 2026). When the component
  clicked does not want the focus, JUCE goes up through its parents and gives it to the first child that does: the panel's first
  menu, which then takes the arrow keys. `setMouseClickGrabsKeyboardFocus (false)` on the panel, its `Viewport` and the
  viewport's content stops it there; labels and buttons inside need nothing, and menus and number boxes still take the focus
  when clicked. Test with real clicks: an empty part, a label, a button, then the arrows; and a click on the panel while a
  number is being typed, because the box now keeps the focus.
  With containers inside the panel it is not enough: a click on a label or a meter goes up to its container, and that one gives the focus to its first menu. Set it on
  every child that does not want the keyboard, in one recursive pass at the end of the editor's constructor (Lauki, `keepFocus`).
- **After `Esc` the shortcuts must go on working** (GrainBox, Dec 2026). `unfocusAllComponents()` in the editor's `keyPressed` leaves no component
  with the focus, and JUCE then sends the keys to the window, not to the editor: arrows, Space and letters do nothing until the next click.
  Use `grabKeyboardFocus()` on the editor instead; it takes the focus out of a text box too. Tried with real keys in a small JUCE 9.0.6 window
  (Linux; not in a DAW). Test with real keys: click an item, `Esc`, an arrow; then the same from a text box.
- **A menu switched off while it has the keyboard takes the shortcuts with it** (GrainBox, seen with real keys): choose Source in its menu, press `R`; SAMPLING switches that menu
  off, and no key works, not even `R` to stop, until a click on the field. `ixi::ui::enableMenu (menu, on)` (IxiUiKit.h) in place of `setEnabled`: the editor takes the keyboard first.

---

## 11. What we would have liked to know on day 1

- Agree from the start, between all the apps: branches, "sube"/"mergea", version scheme, package
  layout.
- Test with a real host (VST3 and LV2 binaries) from the beginning, and repeat the tests.
- Treat every host call as possibly coming from another thread.
- Decide the default window size early, so the side panel fits whole.
- Generate an example session (synthetic WAVs + JSON) for screenshots and UI tests under Xvfb.
- Keep the README, Help and `docs/DECISIONS.md` updated in the same commit as the change.

---

## 12. Checklist of shared features

Go through it when an app (or a web prototype) starts, and again before its first release. "Applies"
says when an item is expected: when it applies, **implement it without asking** (marked "by default"
where the owner said so explicitly). An app may leave one out or adapt it only with a reason, written in
its `docs/DECISIONS.md`. The guide session adds a row whenever something new becomes common.

| Feature | Applies | Where |
|---|---|---|
| Working rules, branches, "sube" / "mergea", CI on demand | always | §1, §7, `templates/CLAUDE.md`, `templates/ci/` |
| Project setup: JUCE 9.0.6, formats, codes, GPL, version in the UI | always (JUCE) | §2 |
| One look: palette, fonts, buttons, cards, no bold in the panel (Lauki and SonicPen too) | always | §3, `templates/look/IxiUiKit.h` |
| Top bar: name + version + ixi logo as the site link (no text link), Play / Stop with icons, master box (meters, Vol), Rec WAV, Help, Hide Panel with icon + text | always | §3, `templates/Resources/ixi_logo.png`, `IxiUiKit.h` (`LogoLink`, `playIcon`, `stopIcon`, `panelIcon`) |
| Side panel in cards, scroll, Hide Panel | always | §3 |
| Full screen (V, F11): only the field; Esc leaves without stopping the sound; in a plugin the field fills its window | apps with a field | §3, `templates/standalone/FullScreen.h` |
| Sliders move pixel by pixel, except where the value has a natural step (semitones, counts) | always | §3 |
| Side panel measures: 6 between cards, 8 / 10 card padding, 5 between widgets (1 between sliders in a row), buttons 24 (exception: Slicer 22) | always | §3 |
| The field is the whole window, normalised positions, units of the field height | apps with a field | §3 |
| Toasts for everything the user should know; errors in red, 5 s | always | §3, `templates/ui/Toast.h` |
| ConfirmButton "Sure?" for destructive actions (`asks`: only when it would act on all) | always | §3, `IxiUiKit.h` |
| Help overlay (sections, about, H / ? / Esc), updated with every change | always | §3 |
| Keyboard: Space, G, V, Esc, R, Del, Shift+click, box selection, right-click | where the action exists | §3 |
| Item context menu (right-click at mouse up): header, the sound (mute, reverse sound or `loop ▸`, import sound…, sound ▸, copy sound to ▸), the app's own, clone, delete, the whole field | apps with items that have a sound (not Slicer: its layers share one sample) | §3 |
| Copy a sound by dragging with the right button (copy cursor, dotted line, targets ringed, selection rule, toast) | apps with items tied to sounds (not Slicer: its layers share one sample) | §3 |
| Audio files dropped on an item: that item (or its selection) gets the first one; targets ringed while dragging | **apps with items tied to sounds, by default** (not Slicer: its layers share one sample) | §3 |
| Trigger feedback (flash + ring) | apps that trigger items | §3 |
| Selection mark: blue 1 px frame 3 px out + white 1 px line inside, item border untouched | apps with selectable items | §3 |
| Sample menu ("— Choose or import audio —" when empty), library row (Load / delete / delete all), chooser filters in both cases | apps that load samples | §3, §10 |
| Item cards act on the selected items, or on all (badge ALL PADS in amber) when none is selected; relative volume; mixed switches unlit | apps with selectable items and a card for them | §3, `IxiUiKit.h` |
| The item card shows the colour of the selected item (two or three: one square each; more: none) | apps whose items have their own colour | §3 |
| Several selected items take a new sound | apps with selectable items that play samples | §3 |
| Region (Start / End), as Lauki: Full, In / Dur / Out | **every app that works on a sample, by default** | §3, `templates/ui/RegionEditor.h` |
| Pitch grid (Off / Cents / Scale / Harmonic), numbered references always in view (at least 3 in any Pitch Range; exception: GrainBox with the grid Off) | apps with a pitch axis | §3, `templates/snippets/PitchGrid.h` |
| SESSIONS card, and SETTINGS card: Pitch Range + Grid (exceptions: GrainBox, SonicPen), Background (no hex), Hide Guides | always (parts as they apply) | §3, §5 |
| Background image (a score, a map, a photo...): Image, Amount, Fit in SETTINGS; dropped on the window; linked in the session, like the samples (Clinamen: a copy); in the help | **every app with a field** | §3, `templates/look/BackImage.h` |
| Sessions: JSON, list in the state, Save / Import / × / new / reset | always | §5, `templates/session/` |
| A session in one file with its sounds (`.ixisession`) | always | §5, `templates/session/SessionPackage.h` |
| Four presets: 1 Calm, 2 Rhythm, 3 Melody, 4 Extreme; without samples, they keep the user's | always | §5 Presets, `templates/session/SessionStore.h` (`addPreset`) |
| Standalone: Options menu, maximise / restore, start size, reopens with its state | always (JUCE) | §4, `templates/standalone/` |
| JACK on Linux (one node, switch once) | always (JUCE) | §4 |
| Motion on the audio thread, no allocations, fades, sample loading off the audio thread | apps with motion / samples | §6, `templates/source/AudioBridge.h` |
| SAMPLING, SESSIONS and SETTINGS fold (title line, triangle, what they tell closed) | always (WireSampler may keep SAMPLING open) | §3, `IxiUiKit.h` (`FoldHead`) |
| SAMPLING card (R) and optional input bus | apps with a sample library | §6 |
| Limiter at the output, with its switch in SETTINGS | always (JUCE) | §6, `templates/source/Limiter.h` |
| Plugin state from host threads (TimedMessageLock) | always (JUCE) | §6, `templates/snippets/TimedMessageLock.h` |
| Robustness (Slicer code review, Dec 2026): bypass = silence, render / meter the output bus's channels, long or damaged files refused, `bad_alloc` caught, loader stops on `shouldExit()`, Rec WAV try-lock + frame count ("Nothing was recorded"), gestures closed when a drag is cancelled, no idle repaints; tests for each, ASan + UBSan and TSan runs | always (JUCE; the sample / input / Rec WAV parts where they exist) | §6, §10, Slicer `Tests/OfflineRenderTest.cpp` ("Robustness"), `templates/scripts/asan-build.sh`, `tsan-build.sh` |
| MIDI: note 36 = first item, CC 120 / 123 stop | instrument apps | §3 |
| Tests: engine, plugin, host (VST3 + LV2), pluginval, example session | always (JUCE) | §2, `templates/tests/` |
| Packaging, releases, README layout, screenshot | always (JUCE) | §7, §8, §9 |
| Web prototype rules | web prototypes | §13 |

---

## 13. Web prototypes

Before porting an idea to JUCE it may be tried as a web page (Clinamen started like this). Same look and
behaviour as the apps, so the port only translates code:

- One self-contained `web/index.html` in the app's repo (no build step, no CDN): it opens from
  `file://`. Images (the ixi logo) embedded as base64.
- The **engine** (DSP, motion, anything that will run on the audio thread) lives apart from the UI, in an
  `AudioWorklet`, with no DOM and fixed-size pools, as the future `dsp/` code. The UI only sends commands
  and reads snapshots (~60 per second). Code shared by the engine and the UI (e.g. the pitch grid) goes
  in its own script block that the page also prepends to the worklet.
- Load the worklet from a `data:` URL, not a `blob:` one: Chrome refuses a `blob:` worklet on `file://`.
- Same UI as the apps (palette, top bar, cards, the side panel's measures and drawn controls, SETTINGS card, toasts, Sure?, Help, shortcuts, sessions
  as JSON, meters, Rec WAV): go through the checklist (§12).
- Browser limits are written down in `docs/DECISIONS.md` (e.g. sessions keep only sample names; loaded
  samples are not kept between visits).
- Test it with the pre-installed Chromium + Playwright (console errors, a screenshot, the meter moving).
- **Web versions** of a finished app, for people who have not installed it: what is decided is at the top of `docs/WEB-EVALUATION.md`.
  In all of them the limiter is always on and its switch is not shown (owner, 30 Dec); the apps keep theirs.
  - **Welcome card** (owner, 30 Dec), over the field at every load, with the field in sight behind it. The same in every page; only the text of the app changes:
    - `<App>` and the badge `web version`; then "A light version to try <App> in your browser. The free app and plugin do more: ..." with one or two things that
      the app does and the page does not. Check each one in the app's code (a first text said that Slicer uses MIDI: it does not).
    - Two steps at the most, the first things to touch. Not "Press Play": the button says it.
    - A big **Play**, which starts the sound and closes the card, and two links: `Get the app` (its Releases page) and `Help`.
    - Only one Play at a time: that of the top bar is hidden while the card is open. Space starts too, and closes it. No "do not show again".

