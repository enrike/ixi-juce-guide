# Templates from SonicPen

Ready-to-copy pieces solved in [SonicPen](https://github.com/enrike/SonicPen) that other apps can use.
Copy the file into `plugin/Source/`, rename the namespace, keep the SPDX line. Each one compiles on its own
with JUCE 9.0.6 (`-Wall -Wextra -Wshadow -Werror`).

| File | What it is | Use it when |
|------|------------|-------------|
| `source/ImageBase64.h` | `imageToBase64` / `imageFromBase64`: images as base64 PNG inside JSON | A session holds drawings, pictures or thumbnails and must be one self-contained `.json` file |
| `source/AudioBridge.h` | Lock-free FIFO for commands + pointer hand-over of a big immutable object to the audio thread, freed on the message thread only when the audio thread uses a newer one | The UI builds something big (a score, a sample map, a table) that the audio thread must read without locks or allocations |
| `source/NoiseReverb.h` | Zero-latency convolution reverb with a seeded noise impulse (NonUniform partitions) | Porting a web version that uses a `ConvolverNode` with a generated IR, or any app that needs a light reverb |

## Patterns (no file: a few lines in each app)

- **Sessions with images, plugin state with names only.** The session `.json` embeds the images
  (`ImageBase64.h`), so it can be mailed or moved. The plugin state (`getStateInformation`) stores the
  *current* session as the same JSON plus the session list as name + file path only; the files are re-read
  when a session is opened. The DAW project stays small and the list never holds stale copies.
- **Repaint pacing.** One editor timer at 15 Hz for meters, scope and the playhead; the drawing surface
  switches to its own 60 Hz timer only while the mouse is dragging, and repaints only when a `needsRepaint`
  flag is set. Idle CPU stays near zero, drawing stays smooth.
- **Rebuild throttle.** Expensive analysis of the UI state (SonicPen re-reads the whole image) runs at most
  every ~55 ms while the user draws, then once more after the last change; the result goes to the audio
  thread with `AudioBridge::publish`.
- **"Panel fits" test with margin.** A test that checks the side panel fits at the default size must leave
  ~3 % margin: macOS fonts are wider than Linux ones (SonicPen: 895 px on Linux but 909 on macOS, 896
  available).
