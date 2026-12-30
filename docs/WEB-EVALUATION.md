# Web versions of the ixi apps: evaluation

> **Since then (guide session, 30 Dec 2026).** The evaluation was made without seeing Slicer's page, which the owner then had made: branch `web-version` of its repo, `web/index.html`
> and `docs/WEB.md`. It works in Chromium, so Slicer goes first with Clinamen, not last.
> Decided by the owner: a web version may stay behind its app; the sounds that are inside the apps may go online; each page goes in its own section of the ixi site, and that is the last step.
> Also decided (30 Dec): the C++ engine in WebAssembly wherever it is apart from JUCE, never written again by hand (only Slicer's is). One common shell for all the pages (Play, Vol, presets, sessions,
> toasts, Help, colours), taken from Slicer's page when the second one is made. The pages keep what the owner finds important: Rec WAV, Grid and scales, box selection, axis lock, shortcuts;
> and sessions too, as they are already written. So "What stays out", below, no longer holds for those. The limiter stays, **always on, with no switch in the page** (owner, for every web version; the apps
> keep theirs): a session with `limiter: false` plays with it on too. Nothing that works is taken out of Slicer's page.
> The built-in sound goes in a file of its own when a page is published (it is 93 % of Slicer's): the FLAC of the app, not an MP3, which may add silence at the ends of a loop.
> Order proposed, not decided: Slicer and Clinamen tried on a real iPad and phone; then SpinDrum, with its C++ engine in WebAssembly and the skeleton of Slicer's page; then StockSynth and GrainBox;
> Lauki and SHELL later.

30 Dec 2026. Read on each app's `main`: Lauki 5434f3a, SpinDrum a3d779d, GrainBox 84f2d54, StockSynth cc160f7, SHELL ee38c30, Slicer 4a392e9, Clinamen 008663a; guide b27b222.
Marks: **[M]** measured here, **[R]** read in code or in a cited source, **[S]** my judgement or supposition.

## Recommendation

**Yes to small demos. No to web versions of the seven apps.** The aim (owner) is to show what an app does before installing it, and to reach people who will never install it. The hard parts can stay out.

1. **Publish Clinamen's page as it is.** It sounds at the first touch, with no file to load, and nothing has to be written.
2. **Make one new demo, SpinDrum**: its real C++ engine in WebAssembly, under a small touch interface. This is the pilot.
3. **Then stop and look.** If people use it, StockSynth and GrainBox come next with the same shell. Lauki, SHELL and Slicer wait.

One rule makes it affordable: **a demo is not an eighth app to keep in line.** It shows a fixed release and has no column in `SYNC.md`.

## App by app

Work is for a demo, not for the whole app. **[S]**, based on the code and the tests below.

| App | Demo? | Work | Why |
|---|---|---|---|
| Clinamen | **Yes, now** | Low | The page exists, sounds on touch **[M]** and makes its own sounds. It has the full panel, which is a lot for a casual visitor. Heaviest engine: try it on a real tablet |
| SpinDrum | **Yes, the pilot** | Medium | Plays by itself; at most 10 spins, one built-in sound. Engine already proven in the browser **[M]**. The work is the interface and the shared shell |
| StockSynth | Yes, second | Medium; low to medium once the shell exists | 16 boxes and a "microphone" to drag: understood in seconds, good for touch. That microphone is virtual: no permission needed |
| GrainBox | Yes, third | Medium | Moving boxes changes the texture at once. 20 boxes in two spaces need a clear, reduced screen |
| Lauki | Later | Low to refresh the page, medium to redo it | Its page is v0.1.0, the app v0.5.0; it opens **silent**, with a field of empty pads **[M]**. Do not publish it without a sound inside |
| SHELL | Not now | High as itself, medium as a player | It is a live sampler: without a microphone the main idea is lost. It could only play the eight original sounds |
| Slicer | Not now | High through C++; unknown through its old page | The voices are inside `PluginProcessor.cpp`, tied to JUCE buffers and parameters **[R]**. The engine would have to be taken out first. If the old page is good, publishing it may be low |

## What a demo gives, and to whom

- **Before installing**: a link instead of a download. A video already shows the idea (the site has them for Slicer and Lauki **[R]**); a demo adds *touching it*.
- **People who will not install**: something to play with on a tablet or laptop. For them, fewer controls are better.
- **Current users** gain nothing: the app does more. Every demo needs a "Get the full app" link.

## What stays out

| Left out | Why it is a problem | What the demo does instead |
|---|---|---|
| Plugin, automation, following the DAW | Impossible in a page | Link to the app |
| MIDI | Safari has none [1] | Touch and mouse |
| Microphone, SAMPLING, recording what the computer plays | Permission prompts, plus open and past Safari bugs with sound distorted while the microphone is on [2] | Built-in sounds |
| Rec WAV | Easy in Chrome; file saving differs in Safari and Firefox [3] | Out at first; easy to add |
| Own sounds, library, folders | Safari and Firefox pages cannot reopen a file by themselves; a stereo minute takes 23 MB in memory | One to three built-in sounds. *First thing to add later*: "try your own sound", one short file, forgotten on leaving |
| Saving, importing and listing sessions | Safari may delete a site's data after 7 days without use [4] | The app's four presets, read from the same `.json` |
| Grid, scale, Pitch Range, background image, guides | The controls take room | Fixed, or set by each preset |
| Right-click menu, right-drag copy, box selection, shortcuts, movable cards, long Help | They do not suit a touch screen | Tap, drag, three to five big controls, one line of help |
| Low latency, choice of sound card, sound with the screen locked | The browser and the tablet decide **[S]** | Nothing: these apps mostly play by themselves |

## The paths

| Path | For | Against |
|---|---|---|
| **a) By hand in JavaScript** (Lauki, Clinamen) | No build. Already works. One file | The engine is written twice, and drifts: Lauki's page is four minor versions behind, and its loop crossfade no longer matches the app **[R]**. About 250 KB of page each |
| **b) C++ engine in WebAssembly + shared web shell** | **Same code, same sound [M]**. The engine is not rewritten. No JUCE in it, so no JUCE licence in the page. 48 KB | The interface is still new JavaScript for each app. A compile step |
| **c) The whole JUCE app** | In theory, everything at once | Not real today. JUCE 9.0.6 knows WebAssembly only in `juce_core`, with nothing in its interface, events or audio device modules **[R]**. The best-known port, `juce_emscripten`, stopped in July 2020 **[R]** [5]. YUP, a fork of JUCE 7's modules, does run in browsers and is very active, but says "early development", and would mean porting the interfaces to it **[R]** [6] |
| **d) Video, or a WebView interface shared by app and web** | Video: nothing to maintain. WebView: one interface for both | Video cannot be played with. WebView was already rejected by the owner for good reasons (Lauki `STATUS.md`) |

**Best: b)**, with Clinamen's finished page as the exception, and videos for the apps without a demo.

## What can be shared

- **Engine: all of it, in six apps [M].** No JUCE in `plugin/Source/dsp`; `Limiter.h` and `PitchGrid.h` have none either. Each app needs a thin C door (24 lines for SpinDrum). Slicer: only its small maths (`SlicerModel.h`).
- **Presets `.json`: yes.** The test read SpinDrum's "4 Extreme" directly. Each app's format needs its own short reader.
- **Interface: the look, not the code.** Colours, sizes, buttons and toasts can be copied from Clinamen's page into one common shell (Play, Vol, presets, logo, "Get the app"). The field of each app must be drawn again: 600 to 1,000 lines of C++ in the apps, less in a demo **[S]**.

## Who changes what

One new repository for all demos, looked after by one session. **App sessions do nothing for the web.**

| When... | Who | What |
|---|---|---|
| An app changes its interface, menus or panel | Nobody | The demo stays as it was |
| An app fixes or changes its engine | Nobody at once | The demo stays on the release it pins |
| The owner wants a newer sound in a demo | Web session | Moves the pin to a new tag, rebuilds, compares the sound with the native engine. If the engine's interface changed, it does not compile: it cannot go wrong unseen |

What this costs: demos will look a bit behind the apps. Say it on the page ("demo of v0.4.0"). If that is not acceptable, the answer becomes **no**: seven more things to keep equal is not worth it. Cost of each demo then: first time medium, afterwards low **[S]**.

## The test: SpinDrum's engine in Chromium [M]

The unchanged `SpinEngine.cpp` and `Limiter.h`, compiled with Emscripten 7.0.5, inside an AudioWorklet in Chromium 159 (headless, this container). Preset "4 Extreme" with the app's own sound `plasma`: 32 voices nearly all the time, its maximum.

| | Result |
|---|---|
| Sound against the native engine, 20 s at 48 kHz | **Identical, bit by bit** (1,920,000 values). Control: one spin 0.1 dB louder does show as different |
| CPU, native | 1.8 to 2.7 % of a core, depending on compiler |
| CPU, WebAssembly, rendering offline | 3.0 % (2.5 % with SIMD) |
| CPU, WebAssembly, playing live | 4.3 % for the audio thread; an empty worklet takes 0.9 % |
| Dropouts in 13 s live | None |
| Latency reported by the browser | About 35 ms on average (this machine has no real sound card) |
| Size / memory | 48 KB (26 KB compressed) / 16 MB |

**Also:** the engine tests of Lauki, SpinDrum, GrainBox, StockSynth, SHELL and Clinamen were compiled to WebAssembly and run in Node at 48 kHz: **all pass**, as they do natively. So path b) works for six of the seven engines.

Clinamen's own notes give 16 to 30 % of a core for its heaviest case, natively **[R]**. Expect somewhat more in WebAssembly, and more on an old tablet **[S]**. Demos should have fewer objects than the app.

## Browser, server, cost, licences

- **Sound starts only after a touch**: a big Play button solves it.
- **Server**: static files over https. The way tested here uses no shared memory, so no special headers. That matters because GitHub Pages cannot set them [7].
- **Hosting: free**, on GitHub Pages, where `enrike.ixi-audio.net` already is and where the Txalaparta web app already runs **[R]**. Limits: 1 GB per site, 100 GB a month [8]. A demo is well under 1 MB (SHELL's sounds, 1.9 MB). No database, accounts or cookies.
- **Licences** (my reading, not legal advice): engine and page are ixi's own GPL-3 code. Sending them to a browser is distributing them, so the page needs the licence notice and a link to its exact source. JUCE (AGPLv3 or commercial **[R]**) only comes in with path c).
- **Sounds**: the guide records the owner's yes to distribute the built-in sounds of Lauki, Slicer, StockSynth, SpinDrum, GrainBox and SHELL **[R]**. Inside a web page anyone can download them separately: to be confirmed for that use. Clinamen makes its own.

## Not checked

- **Safari, iPad, Firefox, any real tablet or phone, any real sound card.** Only Chromium was available. This is the main risk: try the pilot on an iPad before making a second demo.
- Clinamen's page was tried with an emulated iPad size and touch in Chromium, not by ear and not in Safari.
- CPU and battery of a finished demo with its drawing.
- Slicer's old web version: not in its repository, not seen.
- Whether visitors want this: only publishing one will tell.

## Sources

1. WebKit bug 107250, https://bugs.webkit.org/show_bug.cgi?id=107250; https://caniuse.com/webmidi
2. WebKit bugs https://bugs.webkit.org/show_bug.cgi?id=326286 and https://bugs.webkit.org/show_bug.cgi?id=251091 (search summaries, not reproduced)
3. https://caniuse.com/mdn-api_window_showsavefilepicker; https://web.dev/articles/files/save-a-file
4. https://webkit.org/?p=14403; https://bugs.webkit.org/show_bug.cgi?id=209501. Pages added to the home screen count their days separately
5. https://github.com/Dreamtonics/juce_emscripten (last commit 18 Jul 2020); JUCE 9.0.6 source, https://github.com/juce-framework/JUCE
6. https://github.com/kunitoki/yup (`README.md`, `docs/audio/web.md`; last commit 29 Dec 2026)
7. https://github.com/orgs/community/discussions/13309
8. https://docs.github.com/en/pages/getting-started-with-github-pages/github-pages-limits
