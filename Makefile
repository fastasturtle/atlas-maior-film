# GNU Make 3.81 (macOS) or newer. Keep all generated files under build/.
SHELL := /bin/bash
.DELETE_ON_ERROR:
.DEFAULT_GOAL := film
CXX := clang++
PKG := cairo freetype2 librsvg-2.0
FLAGS := -O3 -MMD -MP
RAW := -v error -y -f rawvideo -s 1600x900 -r 24
AVC := -c:v libx264 -pix_fmt yuv420p -movflags +faststart
SHOTS := dawn scan zoom rig optics harbor macro swell dusk night
CHARTS := scan zoom harbor
MOVIES := $(addprefix build/,$(addsuffix .mp4,$(SHOTS)))
AUDIO := build/score.wav build/effects.wav build/clicks.wav
FILM := build/Atlas-Maior.mp4

.PHONY: film check doctor teaser audio
film: $(FILM)
audio: $(AUDIO)
doctor:
	@bash tools/doctor.sh

build:
	@mkdir -p $@

# The two sky shots use the same camera. Most shots use fast math, but
# these three retain the original renderer's floating point behaviour.
build/sky build/swell build/cut: STD := -std=c++17
build/scan build/zoom build/harbor build/rig build/optics build/dusk build/macro: STD := -std=c++20 -ffast-math
build/sky: src/sea/sky.cpp
build/swell: src/sea/swell.cpp
build/cut: src/cut.cpp
build/scan: src/charts/scan.cpp
build/zoom: src/charts/zoom.cpp
build/harbor: src/harbor/harbor.cpp
build/rig: src/sea/rig.cpp
build/optics: src/sea/optics.cpp
build/dusk: src/sea/dusk.cpp
build/macro: src/sea/macro.cpp
build/sky build/swell build/cut build/scan build/zoom build/harbor build/rig build/optics build/dusk build/macro: Makefile | build doctor
	$(CXX) $(FLAGS) $(STD) -MF $@.d $(filter %.cpp,$^) $$(pkg-config --cflags --libs $(PKG)) -o $@

build/frames.stamp: tools/logo.py | build
	cd build && python3 ../tools/logo.py && touch frames.stamp

build/dawn.mp4: build/sky
build/night.mp4: build/sky build/frames.stamp
$(filter-out build/dawn.mp4 build/night.mp4,$(MOVIES)): build/%.mp4: build/%
build/dawn.mp4 build/night.mp4: SKY := sky
$(MOVIES): Makefile
	@echo "Rendering $@"
	@set -eo pipefail; cd build; ./$(SKY)$(if $(SKY), )$(basename $(notdir $@)) | \
	  ffmpeg $(RAW) -pix_fmt $(if $(filter $(CHARTS),$(basename $(notdir $@))),rgb24,bgr0) -i - \
	  $(AVC) -preset veryfast -crf 14 "$(notdir $@)"

build/picture.mp4: build/cut $(MOVIES)
	@set -eo pipefail; cd build; ./cut | ffmpeg $(RAW) -pix_fmt bgr0 -i - $(AVC) \
	  -preset fast -crf 16 -g 48 -maxrate 6200k -bufsize 9200k picture.mp4

build/music: audio/music.cpp Makefile | build
	$(CXX) $(FLAGS) -std=c++17 -MF $@.d $< -o $@
build/foley: audio/foley.cpp Makefile | build
	$(CXX) $(FLAGS) -std=c++17 -MF $@.d $< -o $@
build/score.wav: build/music
	cd build && ./music
build/effects.wav: build/foley
	cd build && ./foley
build/clicks.wav: audio/clicks.py | build
	cd build && python3 ../audio/clicks.py

$(FILM): build/picture.mp4 $(AUDIO) Makefile
	ffmpeg -v error -y -i $< -i build/score.wav -i build/effects.wav -i build/clicks.wav \
	  -filter_complex "[1:a]volume=-3.2dB[score];[2:a]volume=-0.7dB[ambient];[score][ambient][3:a]amix=inputs=3:normalize=0,afade=t=in:st=0:d=0.6,afade=t=out:st=118.5:d=1.5[a]" \
	  -map 0:v -map '[a]' -c:v copy -c:a aac -b:a 256k -ar 48000 -metadata title="Atlas Maior" -movflags +faststart "$@"

teaser: build/Atlas-Maior-README.mp4
build/Atlas-Maior-README.mp4: $(FILM) tools/teaser.sh
	cd build && bash ../tools/teaser.sh
check: $(FILM) tools/check.py
	python3 tools/check.py $<

-include $(wildcard build/*.d)
