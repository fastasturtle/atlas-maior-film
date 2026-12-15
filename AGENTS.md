# Editing Atlas Maior

This is the standalone renderer for the approved two-minute cut (v14). Start with README.md and the shot list in src/cut.cpp. No chat history or external assets are required. Treat the current cut as the baseline for further work.

## Art direction

- Keep the quiet, cool watercolour washes, engraved coastlines, paper, warm lighthouse and small red pennant. The cartographer remains unseen. The boat is the recurring subject.
- The rectangles are parcels on the land. Preserve the irregular coast. Zoom into the same geography and reveal nested areas in place. The common geometry lives in src/charts/map.h and mainland.inc. The shared course in sail.inc starts during scanning.
- The distant lighthouse and the one in the spyglass share src/sea/point.inc and tower.inc. Keep the three windows and solid base consistent.
- Brief UI controls appear at the bottom centre. Rule explanations belong on the map. The search result appears on Enter. Keep the red pencil loop slightly irregular.
- Mark Cargo first, then Maven. Keep both markings visible until the deletion. The little checkbox fills quickly. The chart takes longer, with a complete new diagonal stroke on each frame in the overhead shot. Keep the bow clear of land as the passage opens.
- Preserve the musical breathing room near the passage. The upper right sail of the final mark stays white on navy.

## Timing and tests

- The master clock is 24 fps. src/cut.cpp advances the UI clock by three seconds during film seconds 31–80. src/press.h uses absolute frame numbers. Audio cues in audio/ are absolute seconds.
- The harbour source starts at film second 49, pauses for the five-second macro insert at second 55 and resumes at source second 6. The boat keeps moving during the insert. Check both src/harbor/course.inc and timing.inc when retiming.
- src/grade.inc indexes the ordered shot list. If adding a shot, review its grade, the end hold, audio duration, teaser ranges and tools/check.py.
- Seeded random streams affect texture placement. Changing when a random number is drawn can change later details. Compare neighbouring frames for flicker.
- Use `make build/NAME.mp4` for a shot, then `make -j3 check` for the integrated cut. Inspect the joins at 7, 14, 55, 60 and 103 seconds and the sail-to-logo transition. Check keyboard, hatching and audio cues against visible actions. Use `make teaser` if changing the opening or the title.
- Keep generated videos, thumbnails, audio, object files and intermediate SVG frames under build/. Commit only source and docs. No release or upload is part of the render process.
