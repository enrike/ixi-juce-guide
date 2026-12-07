# Templates

Files to **copy** into a new or existing ixi app instead of writing them again. Each one says where it
comes from; rename `Lauki`/`lauki`/`<App>` to the app's name and keep the shared behaviour identical
(see the guide, `../README.md`). When an app improves one of these, update it here too.

| File | What it is | Goes to |
|---|---|---|
| `CLAUDE.md` | Working rules for Claude sessions (branches, push/merge only when asked, releases, other sessions) | repo root |
| `ci/build.yml` | GitHub Actions: `plan` job (branches → Linux only; `main`/tags/manual → 3 platforms), build, tests under Xvfb, pluginval, packages, Release on `v*` tags (§7, §8). From Lauki: replace `Lauki` | `.github/workflows/` |
| `ci/macos-sign.sh`, `ci/macos-signing.md` | macOS signing/notarization when the secrets exist, ad-hoc otherwise | `packaging/`, `docs/` |
| `tests/host_tests.cpp` | Test host: loads the built VST3 and LV2 like a DAW (state save/restore across formats, threads, editor). From Lauki: adapt the app-specific checks; CMake lines in the file header | `plugin/tests/` |
| `ui/ConfirmButton.h` | Click-twice button ("Sure?", 3 s) | `plugin/Source/ui/` |
| `ui/Toast.h` | Toast (2400 ms + 180 ms fade, bottom right) | `plugin/Source/ui/` |
| `ui/ReselectComboBox.h` | ComboBox that reports re-picking the selected item (reload the current session) | `plugin/Source/ui/` |
| `snippets/MessageThreadLock.h` | Lock for state calls / destructor from a host thread (fixes the LV2 heap corruption) | `plugin/Source/` |
| `snippets/SpaceKey.h` | Real Space key state on Linux (XQueryKeymap): no stuck move mode after a lost key-up | `plugin/Source/` |
| `scripts/screenshot.sh` | Screenshot (and crop) of the Linux Standalone under Xvfb, optional demo HOME | scratchpad / `tools/` |

The headers use `namespace ixi`; they compile on their own against JUCE 9 (`juce_gui_basics`).
