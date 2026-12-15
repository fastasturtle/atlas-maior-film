#!/bin/bash
set -eo pipefail
for tool in clang++ python3 pkg-config ffmpeg ffprobe; do
  command -v "$tool" >/dev/null || { echo "Missing $tool. See README.md" >&2; exit 1; }
done
pkg-config --print-errors --exists cairo freetype2 librsvg-2.0
for font in Baskerville GillSans; do
  file="/System/Library/Fonts/Supplemental/$font.ttc"
  [[ -r "$file" ]] || { echo "Missing macOS font: $file" >&2; exit 1; }
done
ffmpeg -v error -encoders | grep ' libx264 ' >/dev/null || { echo "FFmpeg needs libx264" >&2; exit 1; }
