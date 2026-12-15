# Atlas Maior · The film

A little cutter crosses a disk drawn as a nautical chart. When the cartographer erases two caches, a channel opens through the land.

This repository contains the source for the two-minute Atlas Maior film. It renders the scenery, interface, closing mark, music and sound effects locally. The file names, IP address and disk usage figures are illustrative. Rendering never scans a disk, connects to a server or deletes files. No product checkout, model, API key, stock footage or recorded sound is needed.

## Render on macOS

Install the Xcode Command Line Tools if needed with `xcode-select --install`. Then run the following from the repository root with Homebrew available.

```sh
brew install cairo freetype librsvg pkgconf ffmpeg python
make doctor
make -j3 check
```

Open **`build/Atlas-Maior.mp4`**. The master has 2,880 frames at 1600 × 900, 24 fps, H.264 and 48 kHz stereo AAC. The check inspects the streams and decodes the whole film. Use `make check` without `-j3` for a lower memory footprint.

| Command | Result |
| --- | --- |
| `make` | Render the full film or rebuild changed parts |
| `make -j3 teaser` | Make the 31-second 720p cut in `build/Atlas-Maior-README.mp4` |
| `make build/harbor.mp4` | Render the overhead harbour shot without UI or sound |
| `make audio` | Synthesize `score.wav`, `effects.wav` and `clicks.wav` in `build/` |
| `make -B check` | Force a complete render and verification |

All generated files go in `build/`. A fresh clone contains only sources and documentation. Apple Clang, Grand Central Dispatch and the macOS Baskerville and Gill Sans font collections are required. The scripts use only Python's standard library. The reference build used Apple Silicon, Apple Clang 21, GNU Make 3.81, Python 3.14, Cairo 1.18.6, librsvg 2.60 and FFmpeg 9.0.2. Font, compiler and encoder changes can affect the exact pixels or file hash.

## Edit a scene

Start with [the shot list and UI cues](src/cut.cpp). The paths in the list are stems of the intermediate movies in `build/`. Each shot has a duration in seconds, a blend length in frames and an optional source offset in seconds. A blend consumes live frames from the **end of the preceding source**. Keep those extra frames when changing durations.

| Film time | Action | Source |
| --- | --- | --- |
| 00:00 | Dawn at sea | [Sky](src/sea/sky.cpp) |
| 00:07 | A survey develops under the fog | [Scan](src/charts/scan.cpp) |
| 00:14 | Projects → Expedition, then search | [Zoom](src/charts/zoom.cpp), [pencil outline](src/charts/nib.inc) |
| 00:31 | Wind in the sail | [Rig](src/sea/rig.cpp) |
| 00:39 | Spyglass and remote disk | [Optics](src/sea/optics.cpp) |
| 00:49 | Port Cargo and the Isle of Maven | [Harbour](src/harbor/harbor.cpp), [annotations](src/notes.inc) |
| 00:55 | Mark the Cargo registry | [Macro](src/sea/macro.cpp) |
| 01:00 | Return to the harbour, clear the passage | [Hatching](src/harbor/timing.inc), [course](src/harbor/course.inc) |
| 01:20 | Open water | [Swell](src/sea/swell.cpp) |
| 01:31 | Age colours and night mode | [Dusk](src/sea/dusk.cpp) |
| 01:43 | Night, lighthouse and sail becoming the logo | [Sky](src/sea/sky.cpp), [vector generator](tools/logo.py) |
| 01:57 | Hold the final title | [Cut](src/cut.cpp) |

To preview one frame at 12 seconds into the harbour source, run

```sh
make build/harbor
build/harbor 12 | ffmpeg -v error -y -f rawvideo -s 1600x900 -pix_fmt rgb24 -i - -frames:v 1 build/detail.png
```

The chart renderers emit RGB24, while the sea scenes and compositor emit Cairo BGR0. For the finished film, Make passes these pixel buffers directly to FFmpeg without saving image sequences. The only generated frame assets are the small SVGs used for the closing transition.

See [the editing notes](AGENTS.md) before changing scene timing or the shared geometry.
