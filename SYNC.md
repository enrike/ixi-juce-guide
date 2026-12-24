# Where each app stands

What became common, and which apps have it. **Kept by the guide session**, which looks at each app's code on GitHub, not at what is said in messages.
The rules are in `README.md` §1, "Stay in sync"; the full list of shared features, in §12.

`main` = merged · `branch` = built, not merged · **NO** = missing · `old copy` = has it, with an outdated copy of the template · `-` = does not apply ·
`own` = differs with the owner's yes (see the app's `docs/DECISIONS.md`) · `?` = not checked.

Last look: 24 Dec 2026, 20:30 UTC, guide 028d0e3 (12 and 14 are newer: nobody has them yet). SonicPen's repo is private: its session has to fill in its column.

| # | Date | What | Guide | Slicer | Lauki | SpinDrum | GrainBox | StockSynth | SHELL | Circles | SonicPen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 24 Dec | SAMPLING: Gain per source | §6 | main | main | main | branch | **NO** | branch | main | ? |
| 2 | 24 Dec | Full screen (V, F11) | §3 | main | main | main | branch | branch | branch | main | ? |
| 3 | 24 Dec | Item cards act on the selected items, or on all | §3 | - | main | main | - | branch | branch | main | ? |
| 4 | 24 Dec | SAMPLING, SESSIONS and SETTINGS fold; two cards | §3 | main | main | main | branch | branch | branch | main | ? |
| 5 | 24 Dec | The item card shows the colour of the item | §3 | - | main | own | - | ? | branch | ? | ? |
| 6 | 24 Dec | Sliders in a row 1 px apart | §3 | **NO** | **NO** | branch | branch | ? | **NO** | main | ? |
| 7 | 24 Dec | Background image | §3 | branch | **NO** | branch | branch | branch | branch | main | ? |
| 8 | 24 Dec | One session code: `SessionStore.h`, `SessionRow.h` | §5 | **NO** | branch | branch | old copy | old copy | old copy | - | **NO** |
| 9 | 24 Dec | Four presets | §5 | **NO** | branch | **NO** | **NO** | **NO** | **NO** | main | branch |
| 10 | 24 Dec | "The common line comes first" in `CLAUDE.md`; "Guide:" in STATUS | §1 | **NO** | branch | branch | branch | **NO** | **NO** | main | ? |
| 11 | 24 Dec | `tsan-build.sh` that finds the JUCE programs | - | - | - | old copy | old copy | old copy | old copy | - | ? |
| 12 | 24 Dec | Sliders move pixel by pixel | §3 | **NO** | **NO** | **NO** | **NO** | **NO** | **NO** | ? | ? |
| 13 | 24 Dec | Seven more scales, real Pelog | §3 | waits | waits | branch | waits | waits | waits | waits | waits |
| 14 | 24 Dec | The background image is linked, not copied | §3 | **NO** | **NO** | **NO** | **NO** | **NO** | **NO** | own | ? |

13 waits until the owner has listened to it in SpinDrum.

## Sessions

One per app. When an app moves to a new session, the new one tells the guide session its id **first thing**: the notices go to the id written here.

| App | Session |
|---|---|
| Guide | `session_01UHj6KcXnNyFk2eF1S7wsi9` |
| Slicer | `session_01UHj6Kc73b5rcsXCCmu945e` |
| Lauki | `session_01UHj6KcG1byJV9QZpUWMA9n` |
| SpinDrum | `session_01UHj6KbCLZtufJqaxMYGy8E` |
| GrainBox | `session_01UHj6Kf3w9yVJWpuo4TosLB` |
| StockSynth | `session_01UHj6KdWtajrJsCfzCHjCEq` |
| SHELL | `session_01UHj6KeeuZMT4dMCauLroFY` |
| Circles | `session_01UHj6KbRhEnRXzT79976fWJ` |
| SonicPen | `session_01UHj6KbbBEvUVq4LNgA2HLJ` |
