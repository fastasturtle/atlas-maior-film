"""Decode the entire movie and verify the master delivery format."""

import json
import subprocess
import sys
from pathlib import Path

movie = Path(sys.argv[1])
info = json.loads(subprocess.check_output([
    "ffprobe", "-v", "error", "-show_streams", "-of", "json", movie
]))
streams = info["streams"]
expected = [
    dict(codec_name="h264", width=1600, height=900, pix_fmt="yuv420p",
         r_frame_rate="24/1", nb_frames="2880"),
    dict(codec_name="aac", channels=2, sample_rate="48000"),
]
if len(streams) != 2:
    sys.exit("Expected one video stream and one stereo soundtrack")
for stream, requirements in zip(streams, expected):
    for field, value in requirements.items():
        if stream.get(field) != value:
            sys.exit(f"{field} expected {value}, got {stream.get(field)}")
    if abs(float(stream["duration"]) - 120) > 0.001:
        sys.exit(f"Unexpected {stream['codec_type']} duration {stream['duration']}")
subprocess.run(["ffmpeg", "-v", "error", "-xerror", "-i", movie,
                "-map", "0", "-f", "null", "-"], check=True)
print(f"Verified {movie} (2,880 frames, 120 s, stereo 48 kHz)")
