#!/bin/bash
set -eo pipefail
ffmpeg -v error -y -i Atlas-Maior.mp4 -filter_complex "[0:v]trim=start=4:end=31,setpts=PTS-STARTPTS,fade=t=in:st=0:d=0.45[v0];[0:v]trim=start=115:end=120,setpts=PTS-STARTPTS[v1];[v0][v1]xfade=transition=fade:duration=0.65:offset=26.35,scale=1280:720:flags=lanczos,format=yuv420p[v];[0:a]atrim=start=4:end=31,asetpts=PTS-STARTPTS,afade=t=in:st=0:d=0.65[a0];[0:a]atrim=start=115:end=120,asetpts=PTS-STARTPTS[a1];[a0][a1]acrossfade=d=0.65,afade=t=out:st=30:d=1.35[a]" -map '[v]' -map '[a]' -c:v libx264 -preset fast -crf 18 -maxrate 2050k -bufsize 2700k -pix_fmt yuv420p -c:a aac -b:a 136k -movflags faststart Atlas-Maior-README.mp4
ffprobe -v error -show_entries format=duration,size Atlas-Maior-README.mp4
