# Where each app stands

What became common, and which apps have it. **Kept by the guide session**, which looks at each app's code on GitHub, not at what is said in messages.
The rules are in `README.md` §1, "Stay in sync"; the full list of shared features, in §12.

`main` = merged · `branch` = built, not merged · **NO** = missing · `old copy` = has it, with an outdated copy of the template · `-` = does not apply ·
`own` = differs with the owner's yes (see the app's `docs/DECISIONS.md`) · `?` = not checked.

Last look: 24 Dec 2026, 20:30 UTC (Slicer, Lauki, SpinDrum, StockSynth, Circles and rows 7, 13 and 15: 25 Dec). Work that is only in a session, not on GitHub yet, is not here. SonicPen is **set aside for now** (owner, 25 Dec): no notices, and its column does not count as behind.

| # | Date | What | Guide | Slicer | Lauki | SpinDrum | GrainBox | StockSynth | SHELL | Circles | SonicPen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 24 Dec | SAMPLING: Gain per source | §6 | main | main | main | branch | branch | branch | main | aside |
| 2 | 24 Dec | Full screen (V, F11) | §3 | main | main | main | branch | branch | branch | main | aside |
| 3 | 24 Dec | Item cards act on the selected items, or on all | §3 | - | main | main | - | branch | branch | main | aside |
| 4 | 24 Dec | SAMPLING, SESSIONS and SETTINGS fold; two cards | §3 | main | main | main | branch | branch | branch | main | aside |
| 5 | 24 Dec | The item card shows the colour of the item | §3 | - | main | own | - | - | branch | main | aside |
| 6 | 24 Dec | Sliders in a row 1 px apart | §3 | main | **NO** | main | branch | branch | branch | main | aside |
| 7 | 24 Dec | Background image | §3 | main | **NO** | main | branch | branch | branch | main | aside |
| 8 | 24 Dec | One session code: `SessionStore.h`, `SessionRow.h` | §5 | main | main | main | old copy | branch | old copy | - | aside |
| 9 | 24 Dec | Four presets | §5 | main | main | main | **NO** | **NO** | branch | main | aside |
| 10 | 24 Dec | "The common line comes first" in `CLAUDE.md`; "Guide:" in STATUS | §1 | main | main | main | branch | branch | **NO** | main | aside |
| 11 | 24 Dec | `tsan-build.sh` that finds the JUCE programs | - | - | - | main | old copy | branch | old copy | - | aside |
| 12 | 24 Dec | Sliders move pixel by pixel | §3 | main | **NO** | main | **NO** | branch | **NO** | main | aside |
| 13 | 24 Dec | Seven more scales, real Pelog | §3 | main | **NO** | main | **NO** | **NO** | **NO** | main | aside |
| 14 | 24 Dec | The background image is linked, not copied | §3 | main | **NO** | main | **NO** | branch | **NO** | own | aside |
| 15 | 25 Dec | Errors in red, 5 s | §3 | main | **NO** | main | **NO** | **NO** | **NO** | main | aside |
| 16 | 25 Dec | Pitch Range: two round thumbs | §3 | main | **NO** | main | - | branch | branch | main | aside |
| 17 | 25 Dec | A click on the side panel gives the keyboard to no menu | §10 | main | ? | main | ? | ? | ? | main | aside |
| 18 | 25 Dec | `BackImage.h`: the thin lines of a score weigh the same | §3 | main | **NO** | **NO** | **NO** | **NO** | **NO** | **NO** | aside |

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

## Notes for Lauki's turn

From the owner, 25 Dec. Lauki has not been told yet; when its turn comes they go to its own docs and leave this file. "Now" is Lauki's `main` 8642161.

1. **Gap**: the piece that comes out on the right has the height of the pad, as if the pad became a rectangle. Now: a bar 10 px high.
2. **Click on a pad.** Mouse down, silent: it starts, loop or not. Mouse down, sounding: a loop stops; a one-shot starts again, in place of the one before or
   as a new layer over it (owner: "not sure whether this piles up too many layers"). Mouse up, sounding: stops if Momentary. Now: this is what the code
   says, with Retrigger on (replace) or off (layers, up to 64 voices in all, then one is stolen). To ask: what did the owner see that differs?
3. **Playhead** always, in every mode, unless Pad animation is off. Now: only in loops.
4. **Playhead and Gap in Reverse**: the gap runs from right to left too. Now: always left to right.
5. **Gap without a switch**: 0 is off. Now: it has none; the switch on that line is Loop's, and it looks like Gap's. Set them apart.
6. **Detune**: only some cents. Now: up to ±12 st. Circles: ±100 cents, after the Grid. Say what happens to sessions and presets with more.
7. **Lock**: only PAN and PITCH, no on / off; both on is the old Lock. Sessions keep `locked`. If it stays, propose it for the guide (Mute and Lock in one line).
8. **Move mode**: something simpler than Space? Now: M, the button, a tap on Space, holding Space, or the middle button. Proposal, not the owner's: Ctrl / Cmd + drag
   on a pad moves it, without a mode (Ctrl / Cmd + click still selects), and the tap on Space goes. Not Alt: many Linux desktops move the window with it.
9. **"new pad here" does not exist**, the owner says. The code and the help have it: right-click on an empty place. Try it with real clicks, in the Standalone.
10. **Polyphony**: how much can it take, and should it be in SETTINGS? Now: 12 pads at once (the original's rule, not a limit of the computer) and 64 voices; Lauki's
    notes measured 64 stereo voices at about 4.5 % of a core. Proposal, not the owner's: 64 pads, and a setting only if a low limit is wanted as an effect.

## Sessions

One per app. When an app moves to a new session, the new one tells the guide session its id **first thing**: the notices go to the id written here.

| App | Session |
|---|---|
| Guide | `session_01UHj6KcXnNyFk2eF1S7wsi9` |
| Slicer | `session_01UHj6Kc73b5rcsXCCmu945e` |
| Lauki | `session_01UHj6KcG1byJV9QZpUWMA9n` |
| SpinDrum | `session_01UHj6Kbm6J6uYhrpMWRvdDX` |
| GrainBox | `session_01UHj6Kf3w9yVJWpuo4TosLB` |
| StockSynth | `session_01UHj6KdWtajrJsCfzCHjCEq` |
| SHELL | `session_01UHj6KbuRc4y8ugakLYxr4A` |
| Circles | `session_01UHj6KbRhEnRXzT79976fWJ` |
| SonicPen | none, set aside. When the owner takes it up again, its session starts with this table and fills in its column (the repo is private) |
