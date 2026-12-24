# Templates from Slicer

To be folded into `templates/README.md` (the index). Everything compiles against JUCE 9.0.6 with
`-Wall -Wextra -Wshadow` and was checked in Slicer; namespace `ixi`.

| File | What | How to use |
|---|---|---|
| `look/IxiUiKit.h` | Palette (slate + accents), fonts in CSS px (`sans`, `mono`), `StyledButton` with named styles (normal, dark, danger, armed, play, stop, rec, active, axis, locked), `ConfirmButton` ("Sure?" 3 s), `Badge`, `SegmentedToggle` (OFF/ON), `TextItem`, `Heading` (uppercase, not bold), `paintCard` / `paintSeparator`, `IxiLookAndFeel` (combo, popup, slider, tick box, tooltips) | `ixi::ui::IxiLookAndFeel lnf; setLookAndFeel (&lnf);` in the editor; build the panel from cards |
| `session/SessionStore.h` | Session list + selection, refusing other apps' sessions, suggested file name `<app>-<sample>-<date>.json`, save / multi-select import dialogs, sample lookup (absolute path, else by name next to the session; missing reported), list in the plugin state | Give it `snapshot`, `apply` (and `looksValid`); call `addPreset` for the four presets (§5), then `toState` / `fromState` from get/setState |
| `session/SessionRow.h` | The two Session rows of the panel, exact sizes and texts | Wire `onSelect`, `onRemove`, `onSave`, `onImport`, `onNew`, `onReset` to the store; `setSessions (store.displayNames(), store.selectedIndex())` |
| `standalone/StandaloneApp.cpp` | Custom standalone app: Options menu = "Audio/MIDI Settings..." only | Copy into Source/, `JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1` |
| `standalone/MaximiseButton.h` | Maximise button for the standalone window, restore to the previous size | `attach` in `parentHierarchyChanged`, `remember` in a timer |
| `snippets/TimedMessageLock.h` | Plugin state from host threads without races and without deadlocks; the full get/setState pattern is in its comment | See the comment; test with `scripts/tsan-build.sh` |
| `scripts/run-gui-tests.sh` | Runs a test binary under Xvfb + openbox (JUCE windows fail without a window manager: BadAtom) | `scripts/run-gui-tests.sh ./build/AppTest out` |
| `scripts/tsan-build.sh` | Builds a test target with ThreadSanitizer and counts the reports | `CMAKE_ARGS=-DAPP_BUILD_TESTS=ON scripts/tsan-build.sh . build-tsan AppTest out` |
| `scripts/kwin-maximise-check.py` | Checks maximise / restore of the standalone under KWin, headless | Instructions at the top of the file |
| `tests/template-check/` | Compiles all templates together and checks the session logic | Needs `ui/ReselectComboBox.h` (Lauki's templates) |

Notes for a host test (Lauki has `tests/host_tests.cpp`):
- Never process a block bigger than the one given to `prepareToPlay`: the VST3 wrapper's buffers
  get corrupted, which looks like a plugin bug.
- Do not open the plugin editor inside the test host under Xvfb: embedding fails (BadAtom /
  BadWindow). Test editor + host thread in-process instead (Slicer's SlicerTest "Host thread").
- Keep the host's message loop running in slices (`runDispatchLoopUntil`, needs
  `JUCE_MODAL_LOOPS_PERMITTED=1`): JUCE's VST3 host locks it in prepareToPlay / getState.
