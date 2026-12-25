# Lauki: notes for its turn

From the owner, 25 Dec. Lauki has not been told yet; when its turn comes they go to its own docs and this file is deleted. "Now" is Lauki's `main` 8642161.

1. **Gap**: the piece that comes out on the right has the height of the pad, as if the pad became a rectangle. Now: a bar 10 px high.
2. **Click on a pad**: all the ways of starting a pad have to be thought over; see "Starting and stopping a pad" below.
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

## Starting and stopping a pad

"Something that bothers me a lot is the different trigger modes there are. Think of all the combinations." (owner, 25 Dec). **Not decided.**

### What the owner described

- Mouse down, silent: it starts (loop or not).
- Mouse down, sounding: a loop stops. A one-shot starts again, in place of the one before, or as a new layer over it (owner: "not sure whether this piles up
  too many layers").
- Mouse up, sounding: it stops, if Momentary.

### What there is now (read in the code, not tried)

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

### The owner's reference: the Boss Dr. Sample (25 Dec)

"I was thinking of the trigger modes of a Boss sampler of the DR family", taken here as the Dr. Sample line. From what web searches quote of the manuals
(the manuals themselves were not read; the SP-202's was not found):

- **SP-505**, one choice per pad, *Pad Play*: **TRIG** (press: starts and goes on after letting go; press again: stops), **GATE** (sounds only while held),
  **DRUM** (press: plays once to the end point; Loop has no effect). Loop is a separate on / off.
- **SP-303**: a GATE button per pad (lit: gate; not lit: press to start, press to stop), LOOP (or one-shot) and REVERSE as separate buttons, and HOLD, which works on gate pads only.

So three modes and Loop:

| Mode | With Loop | Without Loop | In Lauki today |
|---|---|---|---|
| **Trigger** | press: starts; press: stops | the same, and it ends by itself | the loop; new for one-shots |
| **Gate** | while held | while held, to its end at most | Momentary |
| **Drum** | Loop has no effect: greyed out | every press plays it whole | one-shot, Retrigger on or off |

Open in Drum: does a new press cut the one before, or sound over it? The quotes do not say what the SP-505 does. Lauki's Retrigger is off by default, so its one-shots
sound over each other today, also in saved sessions.

### First proposal (the guide session's, before the Dr. Sample)

Loop stays, and **one choice, "Click", takes the place of Retrigger and Momentary**. Every combination means something:

| Click | With Loop | Without Loop (one-shot) |
|---|---|---|
| **Start / Stop** | click: starts; click: stops (today's loop) | click: plays; click before the end: stops (new) |
| **Hold** | sounds while pressed (today's Momentary) | sounds while pressed, to its end at most (today's Momentary) |
| **Restart** | every click starts it from the beginning (new; stops with Stop All or the menu) | every click starts it from the beginning (today's Retrigger on) |
| **Layer** | not offered: loops would pile up with no way to stop one | a new layer each click (today's Retrigger off), 4 per pad at most, then the oldest goes |

Old sessions and presets sound the same, except for more than 4 layers: Momentary on -> Hold; else Loop on -> Start / Stop; else Retrigger on -> Restart; else Layer.

### The other ways in, to go through with each mode

- **Sweep** (drag across pads): now a sounding loop that the pointer enters **stops**, the others start. Should a sweep ever stop anything? A Hold pad sounds while the
  pointer is on it. The trail stops the oldest when more than 12 pads are in it.
- **MIDI**: a note is a press, its end counts only in Hold.
- **The pad menu**: start / stop, whatever the mode; not for Hold.
- **Shift / Ctrl / Cmd + click** selects without sound. **Move mode**: a press moves, no sound.
- **The first click after loading a sound**: the pad takes it and starts, even if it was sounding.
- **Changing the mode while it sounds**: now Loop off stops the loop, Momentary on stops the pad; Loop on lets the one-shot end. Reverse goes on.
- **With Gap**: a click in the silence between repetitions counts as sounding, so it stops. Is that what one expects?
- **With Detune**: a new detune at every start, also in Restart and Layer.
- **The 13th pad**: the oldest one stops, whatever its mode.
- **Several pads selected**: a click plays only the one clicked. Should it start them all?

### To decide

1. The three modes of the Dr. Sample (the guide session's pick: fewer, and known to who has used one), or the four of the first proposal?
2. Drum: a new press cuts the one before, or sounds over it?
3. Layers: at most 4 per pad, another number, or none?
4. Does a sweep stop the loops it crosses?
