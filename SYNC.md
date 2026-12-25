# Where each app stands

What became common, and which apps have it. **Kept by the guide session**, which looks at each app's code on GitHub, not at what is said in messages.
The rules are in `README.md` §1, "Stay in sync"; the full list of shared features, in §12.

`main` = merged · `branch` = built, not merged · **NO** = missing · `old copy` = has it, with an outdated copy of the template · `-` = does not apply ·
`own` = differs with the owner's yes (see the app's `docs/DECISIONS.md`) · `?` = not checked.

Last look: 24 Dec 2026, 20:30 UTC (Slicer, Lauki, SpinDrum, StockSynth, Circles, SHELL and rows 7, 13 and 15: 25 Dec). Work that is only in a session, not on GitHub yet, is not here. SonicPen is **set aside for now** (owner, 25 Dec): no notices, and its column does not count as behind.

| # | Date | What | Guide | Slicer | Lauki | SpinDrum | GrainBox | StockSynth | SHELL | Circles | SonicPen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 24 Dec | SAMPLING: Gain per source | §6 | main | main | main | branch | branch | branch | main | aside |
| 2 | 24 Dec | Full screen (V, F11) | §3 | main | main | main | branch | branch | branch | main | aside |
| 3 | 24 Dec | Item cards act on the selected items, or on all | §3 | - | main | main | - | branch | branch | main | aside |
| 4 | 24 Dec | SAMPLING, SESSIONS and SETTINGS fold; two cards | §3 | main | main | main | branch | branch | branch | main | aside |
| 5 | 24 Dec | The item card shows the colour of the item | §3 | - | main | own | - | - | branch | main | aside |
| 6 | 24 Dec | Sliders in a row 1 px apart | §3 | main | **NO** | main | branch | branch | branch | main | aside |
| 7 | 24 Dec | Background image | §3 | main | **NO** | main | branch | branch | branch | main | aside |
| 8 | 24 Dec | One session code: `SessionStore.h`, `SessionRow.h` | §5 | main | main | main | old copy | branch | branch | - | aside |
| 9 | 24 Dec | Four presets | §5 | main | main | main | **NO** | **NO** | branch | main | aside |
| 10 | 24 Dec | "The common line comes first" in `CLAUDE.md`; "Guide:" in STATUS | §1 | main | main | main | branch | branch | branch | main | aside |
| 11 | 24 Dec | `tsan-build.sh` that finds the JUCE programs | - | - | - | main | old copy | branch | branch | - | aside |
| 12 | 24 Dec | Sliders move pixel by pixel | §3 | main | **NO** | main | **NO** | branch | branch | main | aside |
| 13 | 24 Dec | Seven more scales, real Pelog | §3 | main | **NO** | main | **NO** | **NO** | branch | main | aside |
| 14 | 24 Dec | The background image is linked, not copied | §3 | main | **NO** | main | **NO** | branch | branch | own | aside |
| 15 | 25 Dec | Errors in red, 5 s | §3 | main | **NO** | main | **NO** | **NO** | branch | main | aside |
| 16 | 25 Dec | Pitch Range: two round thumbs | §3 | main | **NO** | main | - | branch | branch | main | aside |
| 17 | 25 Dec | A click on the side panel gives the keyboard to no menu | §10 | main | ? | main | ? | ? | branch | main | aside |
| 18 | 25 Dec | `BackImage.h`: the thin lines of a score weigh the same | §3 | main | **NO** | main | **NO** | **NO** | branch | main | aside |

17: found in SpinDrum; the apps marked "?" have to try it.
13: "ok in principle" (owner, 25 Dec), after SpinDrum.

**One app at a time, two at the most** (owner, 25 Dec): Slicer and SpinDrum are done; SHELL and Circles now (Circles: its port to JUCE, in a new session), then GrainBox, Lauki and StockSynth. Only the app whose turn it is gets notices.

## To think about

Noted by the owner, **not decided**: no app builds any of this yet.

- **Global detune** (25 Dec) in every app where more than one object sounds. No app has it. What exists is per pad, and random: Lauki up to
  ±12 st, Circles up to ±100 cents, after the Grid (first tried up to ±12 st and before the Grid: "not what the owner meant"). To decide: does
  each object get its own small deviation, or do all move together (a transposition)? Its range, and its place in the panel.
- **`reset to default`** (25 Dec): what does it refer to, and is there a better way? Today it is the last row of SETTINGS but does more than
  that card: it puts every parameter of the app back, also those of other cards and the master volume, and in Lauki, Circles and Slicer the objects too (pad layout,
  layers). It goes back to the values the app is born with, not to those of the current session. Options: (a) `reset settings`, only what
  the SETTINGS card shows; (b) no button, since `new session` starts from scratch; (c) back to the session as it was loaded, which picking
  the current session again already does.
- **The sound sources of Circles in other apps** (25 Dec, through the SpinDrum session): Sample, Lines, Spectral, Breath, Pluck, Klang. In
  SpinDrum, and in which others do they make sense? SpinDrum's first thoughts, not the owner's: Pluck and Klang fit it (one blow per hit);
  Lauki and StockSynth next; Slicer, SHELL and GrainBox less, they work on a recorded sound. If several get them: one DSP file in `templates/`.
- **Solo** (25 Dec, proposed by the Circles session): a switch in the item's card, under Mute | Lock: only the selected items sound, and it follows the
  selection; with none selected, all sound. Mute wins over it, and it is not saved. The owner, on the other apps: SHELL maybe; Lauki, it does not make
  much sense there; the rest, doubtful. So for now it is Circles' own, not a common feature. Its code was not on GitHub yet when this was written.

## Notes for an app's turn

- Lauki: [`notes/lauki.md`](notes/lauki.md), the owner's list and the ways of starting a pad (25 Dec).
- StockSynth: in its own `docs/STATUS.md`, "Owner's notes to think about" (`next-version-6`, 7ccf0ea; 25 Dec). One of them is common: pan and pitch lock as in
  Lauki, for the guide. Do it after Lauki's own change (point 7 of its notes), so that it is copied once.

What is for one app goes to that app's session, which writes it in its STATUS; what is for several goes to the guide session.

## Sessions

One per app. When an app moves to a new session, the new one tells the guide session its id **first thing**: the notices go to the id written here.

| App | Session |
|---|---|
| Guide | `session_01UHj6KeN8Fkw14wf1H3qfT4` |
| Slicer | `session_01UHj6Kc73b5rcsXCCmu945e` |
| Lauki | `session_01UHj6KcG1byJV9QZpUWMA9n` |
| SpinDrum | `session_01UHj6Kbm6J6uYhrpMWRvdDX` |
| GrainBox | `session_01UHj6Kf3w9yVJWpuo4TosLB` |
| StockSynth | `session_01UHj6KdWtajrJsCfzCHjCEq` |
| SHELL | `session_01UHj6KbuRc4y8ugakLYxr4A` |
| Circles | `session_01UHj6KdhJea9coRpBLbc3fC` |
| SonicPen | none, set aside. When the owner takes it up again, its session starts with this table and fills in its column (the repo is private) |
