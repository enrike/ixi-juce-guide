# Where each app stands

What became common, and which apps have it. **Kept by the guide session**, which looks at each app's code on GitHub, not at what is said in messages.
The rules are in `README.md` §1, "Stay in sync"; the full list of shared features, in §12.

`main` = merged · `branch` = built, not merged · **NO** = missing · `old copy` = has it, with an outdated copy of the template · `-` = does not apply ·
`own` = differs with the owner's yes (see the app's `docs/DECISIONS.md`) · `?` = not checked.

Last look: 24 Dec 2026, 20:30 UTC (Slicer, Lauki, SpinDrum, StockSynth, Clinamen, WireSampler, GrainBox and rows 7, 13 and 15: 25 Dec). Work that is only in a session, not on GitHub yet, is not here. SonicPen is **set aside for now** (owner, 25 Dec): no notices, and its column does not count as behind.

| # | Date | What | Guide | Slicer | Lauki | SpinDrum | GrainBox | StockSynth | WireSampler | Clinamen | SonicPen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 24 Dec | SAMPLING: Gain per source | §6 | main | main | main | main | main | main | main | aside |
| 2 | 24 Dec | Full screen (V, F11) | §3 | main | main | main | main | main | main | main | aside |
| 3 | 24 Dec | Item cards act on the selected items, or on all | §3 | - | main | main | - | main | main | main | aside |
| 4 | 24 Dec | SAMPLING, SESSIONS and SETTINGS fold; two cards | §3 | main | main | main | main | main | main | main | aside |
| 5 | 24 Dec | The item card shows the colour of the item | §3 | - | main | own | - | - | main | main | aside |
| 6 | 24 Dec | Sliders in a row 1 px apart | §3 | main | main | main | main | main | main | main | aside |
| 7 | 24 Dec | Background image | §3 | main | main | main | main | main | main | main | aside |
| 8 | 24 Dec | One session code: `SessionStore.h`, `SessionRow.h` | §5 | main | main | main | main | main | main | main | aside |
| 9 | 24 Dec | Four presets | §5 | main | main | main | main | main | main | main | aside |
| 10 | 24 Dec | "The common line comes first" in `CLAUDE.md`; "Guide:" in STATUS | §1 | main | main | main | main | main | main | main | aside |
| 11 | 24 Dec | `tsan-build.sh` that finds the JUCE programs | - | - | - | main | main | main | main | main | aside |
| 12 | 24 Dec | Sliders move pixel by pixel | §3 | main | main | main | main | main | main | main | aside |
| 13 | 24 Dec | Seven more scales, real Pelog | §3 | main | main | main | main | main | main | main | aside |
| 14 | 24 Dec | The background image is linked, not copied | §3 | main | main | main | main | main | main | main | aside |
| 15 | 25 Dec | Errors in red, 5 s | §3 | main | main | main | main | main | main | main | aside |
| 16 | 25 Dec | Pitch Range: two round thumbs | §3 | main | main | main | - | main | main | main | aside |
| 17 | 25 Dec | A click on the side panel gives the keyboard to no menu | §10 | main | main | main | main | main | main | main | aside |
| 18 | 25 Dec | `BackImage.h`: the thin lines of a score weigh the same | §3 | main | main | main | main | main | main | main | aside |
| 19 | 25 Dec | After Esc the shortcuts go on working | §10 | - | main | main | main | main | main | main | aside |
| 20 | 25 Dec | Region says "Select a pad" when none is selected (`RegionEditor.h`) | §3 | - | main | main | - | - | - | main | aside |
| 21 | 26 Dec | Esc never stops the sound: cancels, closes, leaves or clears the selection | §3 | main | main | main | main | main | main | main | aside |
| 22 | 26 Dec | Panel and Full Screen: only the icon (`setPanelButton`, `setFullScreenButton` in `IxiUiKit.h`) | §3 | main | main | main | main | main | main | main | aside |
| 23 | 26 Dec | Play / Stop in the top bar, in every app | §3 | main | main | main | main | main | main | main | aside |
| 24 | 26 Dec | Item menu: `copy all to`, `stop` / `play`, delete in rose, lower case; right-drag with Shift copies all, with a label | §3 | - | main | main | main | main | main | main | aside |
| 25 | 26 Dec | The right button opens the item menu in every app; double-click mutes where the right button did | §3 | - | main | main | main | main | main | main | aside |
| 26 | 26 Dec | A sound inside every app, for the first time it is opened | §4 | main | main | main | main | main | main | main | aside |
| 27 | 26 Dec | Plugin state: the pending one is kept until it is applied (`snippets/TimedMessageLock.h`) | §6 | main | main | main | main | main | main | main | aside |
| 28 | 26 Dec | The mouse wheel over a slider scrolls the panel and never changes a value: `wheelOnlyScrolls` (`look/IxiUiKit.h`) | §3 | main | main | main | main | main | main | main | aside |
| 29 | 26 Dec | SAMPLING: from Waiting to Recording by `compare_exchange_strong`; `R` held counts once | §6 | main | main | main | main | main | main | main | aside |
| 30 | 26 Dec | A limiter at the output, with its switch in SETTINGS and how much it takes off (`source/Limiter.h`) | §6 | main | main | main | main | main | main | main | aside |
| 31 | 26 Dec | Full build of the release branch before the tag; `concurrency` for each kind of run (`ci/build.yml`, `CLAUDE.md`) | §8, §7 | main | main | main | main | main | main | main | aside |
| 32 | 26 Dec | A recording ends when the sample rate changes; the pending state also when it is given on the message thread (`TimedMessageLock.h`) | §6 | main | main | main | main | main | main | main | aside |
| 33 | 26 Dec | macOS: the AU is signed too (`ci/macos-sign.sh`, from Lauki) | §7 | - | main | main | main | main | main | main | aside |
| 34 | 27 Dec | Pitch Range: dragging between the thumbs moves the whole range (`RangeSlider`, `look/IxiUiKit.h`) | §3 | main | main | main | - | main | main | main | aside |
| 35 | 27 Dec | Linux: the sound card is the default one of the system until the user chooses (`standalone/SystemSoundCard.h`) | §4 | main | main | main | main | main | main | main | aside |
| 36 | 27 Dec | The text of the Release is given with the request for the tag (`CLAUDE.md`) | §8 | main | main | main | main | main | main | main | aside |
| 37 | 29 Dec | Sessions: Save suggests a name where there is no Documents folder (Linux); x on a file with the name of a preset brings the preset back (`SessionStore.h`) | §4 | main | main | **NO** | main | main | main | main | aside |
| 38 | 29 Dec | The keys go on working when `R` switches off the Source menu that was just used (`enableMenu`); the limiter never lets anything over 0 dB, also with a broken file (`Limiter.h`) | §10, §6 | main | main | **NO** | main | main | main | main | aside |
| 39 | 29 Dec | The amber label of the limiter goes off in silence, instead of staying some 15 s after many peaks (`Limiter.h`) | §6 | main | main | **NO** | main | main | main | main | aside |
| 40 | 29 Dec | The cards of the panel are dragged by a small bar, and all of them fold; the order is remembered (`ui/CardStack.h`) | §3 | main | main | **NO** | main | main | main | main | aside |
| 41 | 30 Dec | Every build to try is given with its direct download link and a short list of what to check, in one message (`CLAUDE.md`) | §1 | **NO** | main | **NO** | main | main | main | main | aside |
| 42 | 30 Dec | Sounds played faster than recorded have no aliasing (`source/CleanReader.h`) | §6 | **NO** | **NO** | **NO** | **NO** | branch | main | **NO** | aside |
| 43 | 30 Dec | No knock at the end of a loop with low sounds (`source/LoopEnds.h`) | §6 | - | **NO** | - | - | - | main | - | aside |
| 44 | 1 Jan | What stands still is seen at the height of its note when Grid, the scale or the Pitch Range changes | §3 | main | **NO** | **NO** | - | - | main | - | aside |
| 45 | 1 Jan | Forward / Reverse / Mirror: the sound there and back, in every app with Reverse | §6 | **NO** | **NO** | **NO** | - | - | main | **NO** | aside |
| 46 | 1 Jan | Saving a session: with the disk full it says so and the good one stays; "live 1.2" and "live 1.3" are two files (`SessionStore.h`) | §5 | **NO** | **NO** | **NO** | main | main | main | **NO** | aside |
| 47 | 1 Jan | `save with sounds`: a session in one file with its sounds, `.ixisession` (`SessionPackage.h`) | §5 | **NO** | **NO** | **NO** | main | main | main | **NO** | aside |

19: read in the code (all five call `unfocusAllComponents()` on Esc); tried with real keys only in GrainBox, by its session. Slicer does not make that call. Clinamen: for its port to JUCE.
20: GrainBox and WireSampler need no text, but they copy `RegionEditor.h`: the new file goes with their next change, nothing looks different. StockSynth has no region editor.
21: read in the code. Slicer's Esc already stops nothing; since 27 Dec it clears the selection of boxes too (owner). Now: SpinDrum, GrainBox, WireSampler, Clinamen.
22: no hurry: it goes with the next change of each app (SpinDrum, GrainBox, WireSampler and Clinamen: with row 21).
24: Lauki has no `copy ... to` in its menu: its pads show neither name nor number on the field; the right-drag copies. StockSynth neither, for the same reason; the right-drag copies the sound only.
25: with row 24, which goes for GrainBox and StockSynth too, in what applies. 24 and 25: not for Slicer (owner, 27 Dec), whose right button goes on muting.
26: Lauki has it (4c5d7fb): `brickslow`, 1.93 s, FLAC, 260 KB, chosen by the owner, who confirmed that it may be distributed. Then each app with its next version. Sounds there are, in `plugin/tests/data/`: SpinDrum `Rided0.wav`, GrainBox `amiu.aif` and `hole.aif`, WireSampler `newset0_0..7.wav` (2.2 MB), none in Lauki; Slicer: `snake`, 12.83 s stereo, 719 KB, chosen by the owner, who confirmed to its session that it may be distributed. StockSynth: `music_box`, chosen by the owner, who confirmed to its session that it may be distributed. For the others the owner has not confirmed yet which ones, nor that.
27: seen in the code of the six apps. Rare: the host has to save in the instant in which a state that it has just given is being applied. With the next version of each app.
29: the same line is in the `SampleRecorder.cpp` of Slicer, Lauki, SpinDrum, GrainBox and StockSynth. WireSampler records in its engine and does not have it: only the held `R`, which none of the six guards. Clinamen has the fix in its port.
30: Clinamen has all of it since v0.1.0. 31: with the next version of each app.
34: Slicer has a Pitch Range of its own (`PitchRangeComponent`): the gesture goes there, or it takes the common one.
35: not the file of 1615ebf, whose microphone could be wrong: the call has a third argument, the inputs that the app declares. Reproduced and tried with two false cards and a false microphone in PipeWire 1.0.5, in a small Standalone made with the templates; and by the owner in StockSynth (told by its session). Each app takes `StandaloneApp.cpp` with its own changes in it.
37: both found by SpinDrum, which has the first one in its `PluginEditor.cpp`. No hurry: with the next change of each app. With kdialog (KDE) JUCE suggests no name for a new file.
38: found by GrainBox, which has its own of both. The Source menu is in SpinDrum, StockSynth, Slicer, Lauki and Clinamen too (`setEnabled` in their code; not tried there). `enableMenu` tried with real keys in GrainBox (told by its session). With the next change of each app. In WireSampler it was the scale menu, off when the grid is not Scale. And `asan-build.sh`: `set -eo pipefail`, or a test that failed left the script with exit 0 (found by WireSampler): copy the line.
39: found by Lauki. Only `Limiter.h` to copy; the sound is the same. No hurry.
40: Lauki was the first (`InspectorContent`, `layOutPad`...). The others one by one, after the versions that are on their way. Clinamen has its own code, with the same behaviour. WireSampler: SAMPLING moves but does not fold (owner).
32: read in the code of the six apps: none ends its recording in `prepareToPlay`. WireSampler samples in its engine: for it, Rec WAV; the rest is to be looked at. Clinamen does it (`robustness_tests.cpp`). 33: only matters with an Apple certificate, or for the ad-hoc signature.
StockSynth (27 Dec): v0.3.0 is out (`main` cc160f7), in line with b525031, every row done and tried by the owner (told by its session).
Master box, 6 px short (found in Clinamen, 26 Dec; seen in the code of all the JUCE bars but Slicer's, not looked at there): seven things in it need six gaps and two sides, `8 * 6`, and `TopBar::resized` has
`7 * 6`, so the value of Vol touches the right edge. With the next change of each app.
Clinamen is the new name of Circles (owner, 26 Dec), and `enrike/Clinamen` its repository (before, `enrike/Circles`: GitHub redirects). Its `web/` is closed at 213b879, the reference for the port to JUCE.
17: found in SpinDrum; the apps marked "?" have to try it.
13: "ok in principle" (owner, 25 Dec), after SpinDrum.
42: no release only for this: with the next version of each app. Slicer and Clinamen also go from linear interpolation to cubic Hermite, which cleans the pitches under the original. Lauki and GrainBox: many voices or grains, measure the CPU first. GrainBox, measured by its session
(48 kHz, % of a core): 30 grains 2.2 -> 13.4, 180 grains at rate 2 (its most) 8.9 -> 86: left out for now, with the owner's OK (told by its session). Its samples are mono and both channels read the same: a mono `read()` in the template would help.
40, 41, 46, 47 in GrainBox: in its `main` (PR 8, 0359128), on the owner's word (told by its session).
StockSynth, measured by its session (one core, 16 boxes at the top, 48 kHz): 1 % before, 28 % at +36 st. With `dsp/HalfSpeedCopies.h` (branch `box-detune`, 72bf962; chosen by the owner there), copies of each sound at half
the speed, a quarter..., it stays at 9 %; price, up to twice the memory of each sound. Its session proposes it for `templates/source/`: to ask the owner, who has not decided for the others. It may make GrainBox's row 42 possible.
43: read in the code: only Lauki reads back as in a mirror (`mirrored`). Not found in the others.
45: WireSampler: in its `main` (25dfd2c), liked by the owner (1 Jan). Each of the others in its turn. Clinamen: only the source Sample. Lauki and SpinDrum have something to ask the owner first (§6). GrainBox and StockSynth have no Reverse.

46: found by WireSampler's audit (its `docs/AUDIT.md`). JUCE's `replaceWithText` says that all went well with the disk full and leaves the good session empty. Two files to copy, `SessionStore.h` and `SessionPackage.h`
(the second one does nothing by itself); nothing else changes in the app. No release only for this. WireSampler has its own save, with both fixed in its `main` (12d1159).
47: for every app, each in its turn, with the rest of what it lacks (owner, 1 Jan); no release only for this. WireSampler: `main` (PR 25, 12d1159), the three files unchanged, tried by the owner on Linux (told by its session). It brings row 46 too.
47, to look at in each app: **the name of a sound counts only when its file is not there** (found by GrainBox). The library was looked through by path and then by name before the file was loaded, so an `.ixisession` from
another computer with its own `rec-001.wav` would sound with this one's. Fix: GrainBox `Model::findSample`. The same search is in Lauki (`findSampleForRef`, by name only), SpinDrum and StockSynth (read in the code);
Clinamen keeps its list of sounds by name (`ModelSessions.cpp`): to be looked at; Slicer, not looked at.

WireSampler is the new name of SHELL (owner, 2 Jan, before its first version), and `enrike/WireSampler` its repository (before, `enrike/SHELL`: GitHub redirects; a session started before the change only
reaches it by the old name). In its `main` (8be9814). The original of 2003 is still Shell.

**Now (2 Jan)**: GrainBox has v0.2.0 out (1a3c978), with every row but 42. WireSampler has v0.1.0 out (cf1f1b8, a pre-release), with every row.
StockSynth now (v0.3.0 out; rows 36 to 41, 46 and 47 in its `main`, e0c4b37, with Random start for Stutter, only there; row 42 and Detune to do); next, when the owner says "siguiente": SpinDrum, Lauki, Clinamen and Slicer, one by one, with what the table says. What follows is the story until 30 Dec.

**One app at a time, two at the most** (owner, 25 Dec): Slicer, SpinDrum, WireSampler and GrainBox are done but for row 26, Lauki with it; Clinamen is in JUCE, v0.1.1 out on 27 Dec, with every row; StockSynth has every row, v0.3.0 out on 27 Dec (cc160f7); Slicer has every row in its `main` (503358d), tried by the owner (told by its session), and the owner has made the tag v0.4.2 (4a392e9, 27 Dec). SpinDrum has v0.4.0 out on 29 Dec (a3d779d), with rows 1 to 36, and `plasma` inside (1.54 s, stereo), the owner's own, who confirmed to its session that it may be distributed. WireSampler now (29 Dec): rows 27 to 37 in its `main` (ded174b), tried by the owner (told by its session), with no version yet; it stays a live sampler (owner). In its `main` too (513b49a, on the owner's word, told by its session): Speed and Detune per shape, white squares, row 26 with the original's eight sounds (FLAC, 1.9 MB); the owner confirmed to its session that they may be distributed. Row 38 too (5dbe879). In its `main` since ee38c30, tried by the owner (told by its session), all asked for by them there: Clear sound per shape, slots and shapes go round independently as in the original, Protect in place of Lock, no Start at. Next: row 39 with v0.1.0. Lauki has v0.5.0 out (9d9deff), with every row to 40, tried by the owner (told by its session); `CardStack.h` fitted as it is; also its Loop crossfade takes no time from the loop any more (measured there: 0.5 s short in 100 passes), so there it differs from the web. GrainBox now too (29 Dec): rows 26 to 39 in its `main` (84f2d54, on the owner's word, told by its session), with no version yet; `amiu` inside, from the original (1.19 s, mono), the owner confirmed to its session that it may be distributed. There too: its loops no longer run ahead of the beat (README §6). Only in Slicer: the pitch spread of the Grey node is a detune, a tone at most. Only the app whose turn it is gets notices.

## To think about

Noted by the owner, **not decided**: no app builds any of this yet.

- **SpinDrum: a number held + click** makes a spin where the pointer is; on a laptop's trackpad the pointer cannot move meanwhile (README, "No gesture that needs a letter").
  It works if the pointer is there before the key; `Create` does it too. To decide: leave it so, or also Ctrl / Cmd + click. The other apps have no such gesture (read in the code).
- **WireSampler's panel** has SAMPLING first by default (owner, 31 Dec): it is the core of that app. Only there.
- **An audit of each app before its version** (1 Jan, the owner asked whether it would be good; the plan is the guide session's, and the owner said to wait): one app at a time, when it
  is about to be released, by a new session that did not write its code. It only reads and tries: crashes, clicks, sessions that do not open well, lost recordings, the audio thread,
  old sessions that sound different; not the look, nor what the table above already says. It gives a short list, the worst first, each with how to reproduce it; the app's session
  fixes them, and what may be in several apps comes to the guide. High effort only while it lasts. First WireSampler, after `mirror` is merged and before v0.1.0; then GrainBox;
  the others in their turn, if their engine has changed.
- **Scenes: they wait** (owner, 1 Jan, told by WireSampler's session: no time now, to think about it well later, also for the other apps). Tried in WireSampler and liked; the card is hidden there, its code stays (`InspectorContent::withScenes`). What it is: keep how things are now and go back to it while playing.
  WireSampler has it in its `main` (3cb7456): a card with eight numbers, Load | Save, and Time (0 to 5 min) for the glide; without the sounds; saved in the session
  (`scenes`, `scene`, `sceneSeconds`); what the user touches on the way stays theirs (`Model::stepScene`). Not yet: keys, MIDI or the host.
  The guide session's evaluation, from each app's code and README; **the owner has not decided**:
  - **GrainBox, yes, the first**: 20 boxes of continuous values, so all of it glides, from one texture to another. To see: one scene for both spaces or one for each; its boxes are host parameters,
    so a glide must not fight with automation.
  - **StockSynth, yes**: 16 boxes, the microphone and its Range. Its original had it ("sets"), left out in favour of sessions (its DECISIONS, 10). To see: Auto move, and the boxes with Lock.
  - **Slicer, yes, smaller**: three nodes and up to eight boxes change everything at once. To see: Box speed moves the boxes meanwhile; the number of layers jumps.
  - **SpinDrum, perhaps, in another way**: place and volume glide, but squares, Turn and which spins there are can only jump, better on the beat. Its original had it ("displays"), left out (its DECISIONS, 8).
  - **Lauki, perhaps later**: place and volume glide, but its pads are played by hand, and a press in the middle of a glide would sound at a pitch not expected.
  - **Clinamen, no**: its circles travel by themselves, so there is no still arrangement to go back to; only the squares and the settings would.
  When a second app gets it, the card (`SceneButton`, Time) and the session keys go to `templates/` first, so that it is the same in all.
- **Two more things of WireSampler** (1 Jan, its `main` 3cb7456, told by its session; the owner has not asked for them elsewhere):
  - Undo for the last recording: Ctrl / Cmd + Z, and a button beside Overdub.
  - Silence while the app opens (`Model::coming`): the audio started before the sounds of the last state had been read, so for some ms one heard those the app is born with. It may be a
    fault in any app with a sound inside that reads its state in the background: to look at in each one's turn, or in its audit.
- **Who cleans `Music/<App>/sessions`**, where the sounds of the opened `.ixisession` files stay (row 47)? Nobody today. WireSampler sends its own old recordings to the trash, only on its own, never in a host (its
  DECISIONS, 1 Jan). And the web pages could open an `.ixisession`: a browser reads zip and FLAC (not tried).
- **Other sound code of WireSampler that may serve the rest** (30 Dec, `main` 9aee275; the owner likes it in WireSampler, not asked for the others):
  - `LoopEnds::stretch()`, the switch `Smooth loops` of SETTINGS, on at first: the pass reads up to 1.5 % more or less, so that a tone meets itself in step. Not in the others for now.
  - `dsp/Oversampler.h`: a saturation without aliasing, at four times the rate. Only for an app with a drive.
  - `ui/ClickOrDrag.h`: on something that moves by itself, a press under 0.25 s is always a click. For Clinamen, and any app whose items travel.
- **Invert Pan in every JUCE app** (owner, 30 Dec), as Slicer has it: a switch that swaps left and right (session key `invertPan`, a host parameter). To decide: whether it is of the whole
  app, as there, or of each item; and its place in the panel.
- **Web versions**, as demos of one release that may stay behind the app (owner, 30 Dec): `docs/WEB-EVALUATION.md`. No column in the table above, and the app sessions do nothing for them.
- **Detune in StockSynth** (owner, 2 Jan): on its branch `box-detune` (72bf962). In Loop as Lauki and WireSampler, up to ±100 cents, another one at every start and pass; in Stutter it wanders slowly. Not SpinDrum (owner: it may not add much).
- **Global detune** (25 Dec) in every app where more than one object sounds. No app has it. What exists is per pad, and random: Lauki up to
  ±12 st, Clinamen up to ±100 cents, after the Grid (first tried up to ±12 st and before the Grid: "not what the owner meant"). WireSampler up to
  ±100 cents. All the same way (owner, 29 Dec): drawn again at every start and every pass of a loop (README §6). To decide: does
  each object get its own small deviation, or do all move together (a transposition)? Its range, and its place in the panel.
- **`reset to default`** (25 Dec): what does it refer to, and is there a better way? Today it is the last row of SETTINGS but does more than
  that card: it puts every parameter of the app back, also those of other cards and the master volume, and in Lauki, Clinamen and Slicer the objects too (pad layout,
  layers). It goes back to the values the app is born with, not to those of the current session. Options: (a) `reset settings`, only what
  the SETTINGS card shows; (b) no button, since `new session` starts from scratch; (c) back to the session as it was loaded, which picking
  the current session again already does.
  In Lauki the owner asked for "a way back to the original" (29 Dec, told by its session): `reset to default` fills the field again, with the missing pads back and a sound
  in the empty ones; those that have a sound keep it (`Model::fillField`). For the apps that start with a full field; not decided for the others.
- **The sound sources of Clinamen in other apps** (25 Dec, through the SpinDrum session): Sample, Lines, Spectral, Breath, Pluck, Klang. In
  SpinDrum, and in which others do they make sense? SpinDrum's first thoughts, not the owner's: Pluck and Klang fit it (one blow per hit);
  Lauki and StockSynth next; Slicer, WireSampler and GrainBox less, they work on a recorded sound. If several get them: one DSP file in `templates/`.
- **Isolate**, called Solo until 30 Dec (25 Dec, proposed by the Clinamen session): a switch in the item's card, under Mute | Lock: only the selected items sound, and it follows the
  selection; with none selected, all sound. Mute wins over it, and it is not saved. The owner, on the other apps: WireSampler maybe; Lauki, it does not make
  much sense there; the rest, doubtful. WireSampler has it too since 30 Dec.
  There the owner found it odd that a click on the empty field, with Solo on, let all sound again: in WireSampler clearing the selection now changes nothing, the last ones selected
  go on alone (told by its session). **Decided** (owner, 30 Dec): the name on the screen is `Isolate`,
  in Clinamen and WireSampler, because it is not the Solo of a mixer (one switch that follows the selection); tooltip "Only the selected pads are heard" (in WireSampler, shapes).
  And Clinamen does as WireSampler when the selection is cleared. Done in both: WireSampler `main` 9aee275, Clinamen `main` d426673;
  its badge ISOLATE is longer than SOLO, so the badges of the card get narrower when they do not fit (`PadCard::placeHead`). Code: Clinamen `main` d37eb6a, `web/index.html` (`unheard`, `syncSolo`).
- **A ring when the note changes** (25 Dec, proposed by the Clinamen session; it says the owner approved it in Clinamen): for items that travel along the
  pitch axis, with Grid on Scale or Harmonic. Two things that go together: the note changes when the item touches the line of another note, and holds until
  the next one (not the nearest note, which changes half way between two lines); and there a ring opens in the item's colour, 420 ms, clearer the louder it
  sounds. It could fit WireSampler (recorded movements), but may change how its saved sessions sound; not Lauki, its pads do not travel; SpinDrum and GrainBox: to
  be looked at (the guide session's thoughts, not the owner's). Code: Clinamen `main` d37eb6a, `web/index.html` (`travelPitch`, `showNote`).
- **Night mode** (owner, 25 Dec): an option that makes the whole app dark: top bar, panel, menus, Help and field, in every app. Today only the field can
  be dark, with its background colour. The colours are in `templates/look/IxiUiKit.h`, so it would start there. To decide: where the option goes, whether
  it follows the system, whether it is kept in the session or in the app, and what happens to a background colour that the user chose.
- **The apps link the common code instead of copying it** (26 Dec, from the Clinamen session): each app pins one version of the files that are identical
  everywhere; updating is moving the pin, and nobody changes a common file inside one app by mistake. The adapted files (`StandaloneApp.cpp`, `CLAUDE.md`,
  CI, `asan-build.sh`) stay copies, and SYNC.md is still needed for behaviour. Ways: a git submodule (clones and CI must ask for it), or CMake's FetchContent, as
  JUCE already comes (the guide session's thought). Neither tried. To decide: this repo or a small one with only the code. Not before Clinamen is in JUCE and the
  others are up to date.
- **`HeldKeys.h` in `templates/`** (26 Dec, from Lauki): SpinDrum's `isKeyReallyDown`, for any key (Esc, V, F11, Space), already copied into Lauki. It would replace
  `snippets/SpaceKey.h`. To do by the guide session with the next change of the templates.
- **From Lauki's part 2** (26 Dec, in its `main` 8683261, tried by the owner):
  - Common code for the sound inside the app: `Model.cpp`, `decodeSample`, `addBuiltInSound`, `isBuiltIn`, `builtInOnly`; in sessions its path is `builtin:<name>`.
  - `MultiToggle` (`ui/InspectorComponent`): several independent switches in one control, GATE | LOOP | REVERSE and Lock PAN | PITCH; a short line under the text when it is
    on in only some of the selected items. It would change "Mute and Lock in one line" (§3) where a Lock has axes.
    StockSynth has copied it for Lock PAN | PITCH (26 Dec, not pushed yet), in one line with Mute; menu words `lock pan`, `lock pitch`; on the item a padlock, or a double arrow
    along the axis still free. When the owner has tried it there: to `look/IxiUiKit.h`, and the rule to §3.
  - The badge with the sample's name takes only the room that the state badges leave. The playhead also in one-shots, and from right to left in reverse.
- **Sessions with an image inside** (26 Dec, from Clinamen's port): writing the list of sessions to the state every second took 20 to 190 ms in the message thread. It
  keeps that part already made and makes it again only when it changes (`Model::getListXml`). Only for apps whose sessions may carry the image itself.
- **MIDI in the apps whose items sound by themselves** (26 Dec, from Clinamen's port): a note turns the Mute of its pad on or off, as the owner chose there.
  SpinDrum, GrainBox, WireSampler and StockSynth say in their CMakeLists that MIDI is unused; whether any of them wants something like it is not asked nor decided.

## Notes for an app's turn

- WireSampler is a live sampler (owner, 29 Dec): no list of imported sounds and no `sound ▸`. Import only fills the buffer of a shape.
- StockSynth: in its own `docs/STATUS.md`, "Owner's notes to think about" (`next-version-6`, 7ccf0ea; 25 Dec). One of them is common: pan and pitch lock as in
  Lauki, for the guide. Do it after Lauki's own change (point 7 of its notes), so that it is copied once.

What is for one app goes to that app's session, which writes it in its STATUS; what is for several goes to the guide session.

## Sessions

One per app. When an app moves to a new session, the new one tells the guide session its id **first thing**: the notices go to the id written here.

| App | Session |
|---|---|
| Guide | `session_01UHj6Kf2ijBmaBHC77BTuSh` |
| Slicer | `session_01UHj6Kc73b5rcsXCCmu945e` |
| Lauki | `session_01UHj6KdnnJYi7KjfESiMxBL` |
| SpinDrum | `session_01UHj6KdYiDeER155jA6B3i2` |
| GrainBox | `session_01UHj6KejqEJoYWaCCBxqMcb` |
| StockSynth | `session_01UHj6Keo6vaPGPMuTFyygVW` |
| WireSampler | `session_01UHj6Kb9EHdyBfrYHToAMb5` |
| Clinamen | `session_01UHj6Ke3ruzbbPQCrBC21L9` |
| SonicPen | none, set aside. When the owner takes it up again, its session starts with this table and fills in its column (the repo is private) |
