# Lauki: notes for its turn

From the owner, 25 Dec. Lauki has not been told yet; when its turn comes they go to its own docs and this file is deleted. "Now" is Lauki's `main` 8642161.

1. **Gap**: the piece that comes out on the right has the height of the pad, as if the pad became a rectangle. Now: a bar 10 px high.
2. **Click on a pad**: Gate, Loop and Reverse, as in the Boss SP-303; see "Starting and stopping a pad" below.
3. **Playhead** always, in every mode, unless Pad animation is off. Now: only in loops.
4. **Playhead and Gap in Reverse**: the gap runs from right to left too. Now: always left to right.
5. **Gap without a switch**: 0 is off. Now: it has none; the switch on that line is Loop's, and it looks like Gap's. Set them apart.
6. **Detune**: only some cents. Now: up to ±12 st. Clinamen: ±100 cents, after the Grid. Sessions with more: limited to the new maximum (they may sound different, owner).
7. **Lock**: only PAN and PITCH, no on / off; both on is the old Lock. Sessions keep `locked`. If it stays, propose it for the guide (Mute and Lock in one line).
8. **Move mode**: something simpler than Space? Now: M, the button, a tap on Space, holding Space, or the middle button. Proposal, not the owner's: Ctrl / Cmd + drag
   on a pad moves it, without a mode (Ctrl / Cmd + click still selects), and the tap on Space goes. Not Alt: many Linux desktops move the window with it.
9. **"new pad here" does not exist**, the owner says. The code and the help have it: right-click on an empty place. Try it with real clicks, in the Standalone.
10. **Polyphony**: how much can it take, and should it be in SETTINGS? Now: 12 pads at once (the original's rule, not a limit of the computer) and 64 voices; Lauki's
    notes measured 64 stereo voices at about 4.5 % of a core. Proposal, not the owner's: 64 pads, and a setting only if a low limit is wanted as an effect.

## Starting and stopping a pad

**Decided by the owner, 25 Dec**: the names of the Boss SP-303 (Dr. Sample), and a new press cuts the sound before it. It may change how saved sessions sound:
hardly anybody uses Lauki yet.

Three switches per pad, as the buttons of the SP-303: **Gate**, **Loop**, **Reverse**. Momentary becomes Gate. Retrigger goes. Each combination does something of its own:

| Gate | Loop | Press, silent | Press, sounding | Let go |
|---|---|---|---|---|
| off | on | starts | stops | goes on |
| off | off | plays once | cuts it and starts again | goes on to its end |
| on | on | starts | - | stops |
| on | off | plays once | - | stops |

- No layers: a pad has one sound at a time (the one that is cut fades out as now).
- Reverse only changes the direction, in all four.
- Different from the SP-303, on purpose: there, with Gate off, a press on a sounding one-shot stops it (from quotes of its manual, not read whole).
- The SP-303 also has Hold (keeps a gate pad sounding after letting go). Not asked for.
- Sessions and presets: write `gate`; read the old `momentary` as Gate; ignore `retrigger`. Say it in the help. Listen to the four presets again.

### What there is now, for comparison (read in the code, not tried)

Three switches, Loop, Retrigger and Momentary: 8 combinations, but only 5 different behaviours, because Retrigger does nothing in a loop or, in practice, in a momentary pad.

| Loop | Momentary | Retrigger | Press, silent | Press, sounding | Let go |
|---|---|---|---|---|---|
| on | off | on or off (no effect) | starts | stops | goes on |
| on | on | on or off (no effect) | starts | (only with MIDI and mouse at once) starts again | stops |
| off | off | on | plays once | cuts it and starts again | goes on to its end |
| off | off | off | plays once | a new layer over it | goes on to its end |
| off | on | on or off (hardly any) | plays once | (only with MIDI and mouse at once) starts again or a layer | stops |

What is wrong with it:
- Retrigger can be switched in a loop, and nothing happens.
- A loop cannot be started again from its beginning with one click: it has to be stopped first.
- A long one-shot cannot be stopped with a click: only Stop All, or another sound that takes its place.
- Layers have no limit of their own: only the 64 voices of the whole app.
- Three switches to say one thing: what a click does.

### The other ways in, to go through with each mode

- **Sweep** (drag across pads): now a sounding loop that the pointer enters **stops**, the others start. Should a sweep ever stop anything? A Gate pad sounds while the
  pointer is on it. The trail stops the oldest when more than 12 pads are in it.
- **MIDI**: a note is a press, its end counts only with Gate.
- **The pad menu**: start / stop, whatever the mode; not with Gate.
- **Shift / Ctrl / Cmd + click** selects without sound. **Move mode**: a press moves, no sound.
- **The first click after loading a sound**: the pad takes it and starts, even if it was sounding.
- **Changing the mode while it sounds**: now Loop off stops the loop, Momentary (Gate) on stops the pad; Loop on lets the one-shot end. Reverse goes on.
- **With Gap**: a click in the silence between repetitions counts as sounding, so it stops. Is that what one expects?
- **With Detune**: a new detune at every start.
- **The 13th pad**: the oldest one stops, whatever its mode.
- **Several pads selected**: a click plays only the one clicked. Should it start them all?

- **Esc never stops the sound** (README §3, owner, 26 Dec): today `Esc` is Stop All, and no button for it was found. First the Play / Stop button in the top bar, then `Esc` changes.
- **Item menu** (README §3, owner, 26 Dec): `copy all to`, and `copy sound to`, which it does not have, if the pads can be told apart; `stop` / `play` instead of `stop all
  sounds`; right-drag with `Shift` copies all, with a label at the pointer.
- **Play / Stop in the top bar** (README §3, owner, 26 Dec): Stop silences everything and remembers the loops that were on; Play starts them again. A click on a pad always
  sounds, also after Stop. `Space` stays for moving pads.

### Still to decide

1. Does a sweep stop the loops it crosses?
2. With several pads selected, does a click start them all?
