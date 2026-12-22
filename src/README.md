# Making the wallpapers

The finished wallpapers are in `themes/*/backgrounds/`, so nobody needs this folder to use the themes. It holds the
scripts that made them, so every picture can be made again and checked.

| Script | What it makes |
|---|---|
| [`build`](build) | Remakes a theme's wallpapers and preview: `src/build <theme>...` or `src/build --all` |
| [`photowall.py`](photowall.py) | Photo wallpapers: downloads each photo once, cuts it to 16:9 at 3840 x 2160, draws the label bottom right inside the 3:2 view; for Snow Crystal it first cuts the round plate out of each museum scan; with `fit` it sets a whole photo of one animal on a field of its own background colour (Pond Drop) |
| [`fractalwall.py`](fractalwall.py), [`fractal.c`](fractal.c) | Seahorse Valley's fractals, drawn from their formulas |
| [`pixel-rain/`](pixel-rain/) | Pixel Rain draws a city at night on a 640 × 360 grid, then enlarges each pixel to a 6 × 6 square |
| [`mainframe/`](mainframe/) | Mainframe traces the lights of a city, a circuit board, a server hall and a globe in Hackerman green |
| [`sundown-drive/`](sundown-drive/) | Sundown Drive draws striped sunsets, chrome peaks and winding roads in the colours of Retro '82 |
| [`quicksilver/`](quicksilver/) | Quicksilver traces light through glass and across metal, silk and molten rock |
| [`sky-isles/`](sky-isles/) | Sky Isles builds floating cliffs, trees and houses above a sea of clouds |
| [`alien-worlds/`](alien-worlds/) | Alien Worlds draws a ringed planet, an ice canyon, a crystal field, a desert with two suns, glowing mushrooms and a storm at sea |
| [`filament/`](filament/) | Filament traces light through the glass of radio valves, Nixie tubes and an oscilloscope, and draws the arcs of a Tesla coil |
| [`pipeline/`](pipeline/) | Pipeline builds a night factory from plain solids and traces its lamps through fog: every machine is a Linux command |
| [`merge/`](merge/) | Merge builds a railway at night from plain solids and traces its lamps through fog and rain: git history as tracks, trains and signals |
| [`runway/`](runway/) | Runway builds an airport on a foggy night from plain solids and traces its lamps through fog and rain: the Linux scheduler as aeroplanes, a runway and a tower |
| [`wall-of-fire/`](wall-of-fire/) | Wall of Fire builds a city around a firewall, folds three layers of flame across the skyline and traces the light of gate 443 in the wet street |
| [`fork/`](fork/) | Fork cuts branching river beds into a dark valley and traces the light from the water through the mist |
| [`root/`](root/) | Root draws the Linux filesystem as a glowing tree and traces its reflection in a cavern lake |
| [`daemon/`](daemon/) | Daemon draws six guardians from threads of golden light above a sleeping harbour |
| [`compile/`](compile/) | Compile traces welding sparks and guide beams as an orbital shipyard weaves code into a starship |
| [`ping/`](ping/) | Ping traces green questions and blue replies as waves of light across a dark ocean planet |
| [`buffer/`](buffer/) | Buffer shows a dam holding back a lake of light, from the first spill to the town on the lake bed |
| [`devnull/`](devnull/) | Devnull traces streams of data from the rooftops of a machine city into a black hole |
| [`zombie/`](zombie/) | Zombie follows a walking lantern machine as it gathers the last lights of old terminals in a misty valley |
| [`rolling-release/`](rolling-release/) | Rolling Release follows glowing packages from mountain springs to a city that lives by the tide |
| [`redrock/`](redrock/) | Redrock stacks sandstone cliffs round a canyon oasis, with palms, still pools and falling water |
| [`hollow/`](hollow/) | Hollow lights a limestone cavern through holes in its roof, with a mirror lake, dripstone columns and glowing toadstools |
| [`blossom/`](blossom/) | Blossom stacks stone terraces above a sea of cloud, with blossom trees in flower, raised pools and small falls |
| [`tidewall/`](tidewall/) | Tidewall stacks sea stacks and arches on a wild coast, with a swell that bends round them and breaks into foam and spray |
| [`oldwood/`](oldwood/) | Oldwood grows giant trees with furrowed bark and creeping roots over a brook, with ferns, fungi, fog and shafts of sun |
| [`icefall/`](icefall/) | Icefall freezes a waterfall rib by rib, hollows a cave through a glacier, floats icebergs and settles snow on mountains, firs and stones |
| [`tape-out/`](tape-out/) | Tape-out follows light through the wires, posts, switches and memory stairs of a chip, with signals glowing in the copper |
| [`gradient/`](gradient/) | Gradient trains two small neural networks and draws their real mistakes, weights and answers as landscapes, lines and clouds |
| [`lidar/`](lidar/) | Lidar builds a street, a cathedral, a forest, a bridge, a city and a station from solid shapes and scans them with millions of rays |
| [`attractor/`](attractor/) | Attractor follows six short rules of chaos for millions or billions of steps and draws where the points go |
| [`mirror/`](mirror/) | Mirror builds a jade city and its rose twin, with the archive, rivers, viaduct, observatory and tower that keep them in step |
| [`segfault/`](segfault/) | Segfault lays out a land of black memory blocks under a cold moon, cracked by molten light and mended with gold |
| [`legacy/`](legacy/) | Legacy grows a glowing forest over old data halls, with a tape machine, a waterwheel reel, punch cards, valves and a snowy ridge |
| [`labzero/`](labzero/) | LabZero follows a robot rabbit scientist down a via into an archive of datasets and back to the lab bench |
| [`termfractal.py`](termfractal.py) | One of those fractals drawn inside a terminal |
| [`earthspin.py`](earthspin.py) | Low Orbit's turning Earth video |
| [`trippyvid.py`](trippyvid.py), [`trippy.frag`](trippy.frag), [`trippygl.c`](trippygl.c) | Good Trip's moving patterns: the shader runs on the graphics chip without a window and ffmpeg makes each seamless loop |
| [`astra/`](astra/) | Astra 6.3's six parody launch pages: HTML + CSS drawn at 3840 x 2160 by headless Chromium (needs `chromium` and the Adwaita Sans font) |
| [`grok/`](grok/) | Grok 5's six parody pages, the same way (uses astra/build.py's renderer); `2-launch` is a 4 s moving loop |
| [`meta/`](meta/) | Personal Superintelligence's six parody pages, the same way (uses astra/build.py's renderer); `2-reality-labs` is a 4 s moving loop |
| [`google/`](google/) | Gemini 4 Argon's six parody pages, the same way (uses astra/build.py's renderer); `2-ai-overview` is a 6 s moving loop |
| [`claude/`](claude/) | Claude Opus 5.6's six parody pages, the same way (uses astra/build.py's renderer); `2-usage-limit` is a 4 s moving loop |
| [`boardroom/`](boardroom/), [`traceroute/`](traceroute/) | The two board themes, from KiCad board files |
| [`asciiart.py`](asciiart.py) | A wallpaper as braille text art for a theme's `screensaver.txt` (see [`extras/screensaver`](../extras/screensaver/README.md)) |
| [`grain.py`](grain.py) | Measures a photo's grain at screen size, to check it before it goes in |

## What they need

- Python 3.11 or newer with [Pillow](https://pypi.org/project/pillow/); numpy for the fractals, the board themes
  and the Earth; scipy for the Earth and `grain.py`. On Arch: `sudo pacman -S python-pillow python-numpy python-scipy`.
  Or set `PYTHON` to a virtual environment that has them: `PYTHON=.venv/bin/python src/build nordlys`.
- gcc with OpenMP for the fractals; ffmpeg for the Earth; gcc, EGL with OpenGL ES 3.1 (Mesa or a GPU driver) and
  ffmpeg for Good Trip; KiCad 10 (`kicad-cli` and its `pcbnew` Python module) and
  `rsvg-convert` for the board themes.
- The labels use Nimbus Sans (`/usr/share/fonts/gsfonts`, package `gsfonts`) and the board themes JetBrains Mono Nerd
  Font, both installed with Omarchy.

Pixel Rain, Mainframe, Sundown Drive, Quicksilver, Sky Isles, Alien Worlds, Filament, Pipeline, Merge, Runway, Wall of Fire, Fork, Root, Daemon, Compile, Ping, Buffer, Devnull, Zombie, Rolling Release, Redrock, Hollow, Blossom, Tidewall, Oldwood, Icefall, Tape-out, Gradient, Lidar, Attractor, Mirror, Segfault and Legacy use the stock
palettes in `/usr/share/omarchy/themes/`, GCC with OpenMP (GNU C11 for Alien Worlds and Filament, C++17 for the others),
GNU awk, libpng and `flock`. Their `build.sh` scripts also use ImageMagick 7 for contact sheets.
LabZero uses its own palette derived from the LabZero website. Its [renderer](labzero/README.md) needs GCC
with C++20 and OpenMP, pkg-config, Cairo 1.18, libpng, JetBrains Mono Nerd Font, `flock` and ImageMagick 7.

For these eighteen themes, `src/build` draws only missing PNGs in
`${XDG_CACHE_HOME:-~/.cache}/omarchy-themes/<theme>/src/`, then `photowall.py` adds the labels and saves the JPEGs.
To redraw a picture after changing its source, remove that PNG from the cache and run `src/build <theme>` again.
Each renderer takes `cpu.lock` in the PNG output folder, so only one picture draws at a time.
Set `OMARCHY_RENDER_LOCK` to share one lock file between builds.

## Examples

```sh
src/build nordlys                 # the photos (~110 MB) download once into ~/.cache/omarchy-themes/nordlys
src/build --all                   # every theme that can be made here (the board themes need BOARDS=<dir>)
python3 tools/unlock.py nordlys   # the boot screen pictures, after a colour change
python3 tools/credits.py          # CREDITS.md and REUSE.toml, after a wallpapers.json change
python3 tools/gallery.py          # docs/images (README pictures), after a preview.png changes

# Low Orbit's turning Earth: about 45 minutes at low priority on a ThinkPad T480 (measured 2026-11-18).
# A lossless master first, then the shipped file from it (H.264, 2560 x 1440, 30 fps, about 42 MB; crf 20
# measured SSIM 0.988 against the master, the same as crf 18 at 58 MB, and under the 50 MB check).
python3 src/earthspin.py ~/.cache/omarchy-themes/earthspin master.mkv --crf 0
ffmpeg -i master.mkv -c:v libx264 -preset slow -crf 20 -pix_fmt yuv420p -movflags +faststart \
  themes/low-orbit/backgrounds/0-earth-turning.mp4
```

Downloads go through each picture's `url` in `wallpapers.json`. Wikimedia Commons answers HTTP 429 (too many
requests) after about ten quick downloads; wait the ten minutes it asks for before trying again.
