# Templates

Files to **copy** into a new or existing ixi app instead of writing them again (namespace `ixi`, JUCE 9.0.6).
Rename `Lauki`/`Slicer`/`<App>` to the app's name and keep the shared behaviour identical (see the guide,
`../README.md`). When an app improves one of these, it sends the change to the guide session, the only one that edits this repo (guide §1). Per-app details:
[INDEX-slicer.md](INDEX-slicer.md), [SONICPEN.md](SONICPEN.md).

| File | What it is | From |
|---|---|---|
| `CLAUDE.md` | Working rules for Claude sessions (branches, push/merge only when asked, releases, other sessions) → repo root | Lauki |
| `ci/build.yml` | GitHub Actions: `plan` job (branches → Linux only; `main`/tags/manual → 3 platforms), build, tests under Xvfb, pluginval, packages, Release on `v*` tags (§7, §8) → `.github/workflows/` | Lauki |
| `ci/macos-sign.sh`, `ci/macos-signing.md` | macOS signing/notarization when the secrets exist, ad-hoc otherwise → `packaging/`, `docs/` | Lauki |
| `Resources/ixi_logo.png` | The ixi logo for the top bar (44×28 PNG, white and orange, transparent) → `Resources/`, embedded with `juce_add_binary_data` (§2, §3) | Slicer, Lauki |
| `look/IxiUiKit.h` | Palette, fonts in CSS px, `StyledButton` styles, **`ConfirmButton`** ("Sure?" 3 s; `asks` to ask only sometimes), `Badge` (`Tone::all`: ALL ... in amber), `SegmentedToggle` (`setMixed`), `Heading` (not bold), `FoldHead` (title line of a card that folds), cards, `IxiLookAndFeel`, top-bar icons `playIcon` / `stopIcon`, `setPanelButton` and `setFullScreenButton` (icons without text), **`LogoLink`** (the ixi logo is the site link) | Slicer, GrainBox |
| `look/BackImage.h` | The user's image behind the field (§3): reads PNG / JPG upright, no larger than the screen needs, opens the copy inside older sessions, draws it (Stretch / Crop) | SpinDrum |
| `ui/Toast.h` | Toast (2400 ms + 180 ms fade, bottom right; errors red, 5 s), IxiUiKit colours | Lauki |
| `ui/CardStack.h` | **Cards that move and fold** (§3): the bar, the drag, the saved order, the folding and the paint of the side panel's cards, for a panel laid out in one `resized()` |
| `ui/RegionEditor.h` | **Region (Start / End)** as Lauki: `RegionEditor` (waveform, handles, band) + `RegionSection` (title, Full, In / Dur / Out); gesture callbacks for host parameters (§3) | Lauki, GrainBox |
| `ui/ReselectComboBox.h` | ComboBox that reports re-picking the selected item (reload the current session) | Lauki |
| `session/SessionStore.h`, `session/SessionRow.h` | Session list and logic (other apps refused, suggested name, save/import dialogs, sample lookup, list in the plugin state, the four presets inside the app: `addPreset`) and the two Session rows | Slicer |
| `session/SessionPackage.h` | A session in one file with its sounds, `.ixisession` (zip, FLAC); used by `SessionStore.h`, copy both | needs `juce_audio_formats` |
| `standalone/StandaloneApp.cpp`, `standalone/SystemSoundCard.h`, `standalone/MaximiseButton.h` | Custom standalone (Options = Audio/MIDI Settings only, JACK and the system's sound card on Linux) and maximise/restore button | Slicer, Lauki |
| `standalone/FullScreen.h`, `standalone/FullScreen.cpp` | Real full screen of the standalone window (§3), asking the window manager on Linux; add the `.cpp` to the sources | Slicer |
| `snippets/TimedMessageLock.h` | **Plugin state from host threads**, without races or deadlocks (lock with a time limit + cached state) | Slicer |
| `snippets/PitchGrid.h` | Pitch grid Off / Cents / Scale / Harmonic: scales, snapping, harmonic series (no JUCE; DSP and UI). Only for apps with a pitch axis, adapted to the app (§3) | Lauki |
| `snippets/SpaceKey.h` | Real Space key state on Linux (XQueryKeymap): no stuck move mode after a lost key-up | Lauki |
| `source/Limiter.h` | Limiter at the output: acts only over 0 dBFS, 3 ms of latency | Clinamen |
| `source/CleanReader.h` | Reads a sound faster than recorded without aliasing (§6; no JUCE) | WireSampler |
| `source/LoopEnds.h` | What a sound goes on like past its ends, for a loop that keeps time without a knock (§6; no JUCE) | WireSampler |
| `source/ImageBase64.h`, `source/AudioBridge.h`, `source/NoiseReverb.h` | Images in JSON, lock-free hand-over to the audio thread, noise-IR convolution reverb | SonicPen |
| `tests/host_tests.cpp` | Test host: loads the built VST3 and LV2 like a DAW (state across formats, threads); CMake lines and Slicer's notes in its header | Lauki |
| `tests/template-check/` | Compiles all templates together and checks the session logic | Slicer |
| `scripts/screenshot.sh` | Screenshot (and crop) of the Linux Standalone under Xvfb, optional demo HOME | Lauki |
| `scripts/run-gui-tests.sh`, `scripts/tsan-build.sh`, `scripts/kwin-maximise-check.py`, **`scripts/check-guide.sh`** | GUI tests under Xvfb + openbox, ThreadSanitizer build, maximise check under KWin; **is this app in line with the guide?** (§1; run it from the clone, no need to copy it) | Slicer |
| `scripts/full-screen-check.sh` | Full screen of the Linux Standalone under KWin or openbox, with a fake desktop panel: sizes after every step (§3) | Slicer |
| `scripts/asan-build.sh` | ASan + UBSan build and run of the engine, plugin and host tests (example: rename the targets), with the JUCE LV2-host workaround (§10) | GrainBox |
