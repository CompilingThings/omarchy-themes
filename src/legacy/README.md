<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Legacy

A forest has grown up through an old data hall. The machines are still running. Six wallpapers follow the light in their roots from the tape room all the way to the city.

| File | View | Samples per pixel |
| --- | --- | ---: |
| `1-legacy.png` | Two reels turning above the stream in the old hall | 32 |
| `2-mount.png` | A waterwheel draws tape through a sunlit clearing | 36 |
| `3-punch-card.png` | Falling cards cast a pattern of light on the autumn path | 36 |
| `4-vacuum-tube.png` | Moths among the hot valves of a rain-soaked glasshouse | 36 |
| `5-patch.png` | A spliced cable and a plank crossing above a waterfall | 36 |
| `6-uptime.png` | The last lamp on a snowy ridge feeds a city below | 32 |

## Build

Use Bash, GNU core utilities, awk, flock, g++ with C++17 and OpenMP, and libpng development files. ImageMagick 7 supplies `magick` for the optional contact sheet.

```sh
./build.sh out
SCENE=2 ./build.sh out
SCENE=4 WIDTH=960 SPP=6 ./build.sh proofs
SCENE=1 CROP=632,620,528,720 ./build.sh proofs
```

The first command builds all six 3840 × 2160 PNGs and, when ImageMagick is available, a 1920 × 720 JPEG contact sheet. The second renders Mount alone. A different width or a crop produces `previewN.png` for scene N. A crop uses x, y, width and height in pixels from the upper left of the full frame. For a precise check of the glow at the edges of a crop, cut it from the finished image. The bloom filter can only see sources inside the rendered area.

| Variable | Default |
| --- | --- |
| `SCENE` | All six, or choose a number from 1 to 6 |
| `WIDTH` | 3840 pixels at 16∶9 |
| `SPP` | The value listed for each scene |
| `CROP` | Full frame |
| `PALETTE` | `/usr/share/omarchy/themes/miasma/colors.toml` |
| `RENDER_THREADS` | 6 |
| `OMARCHY_RENDER_LOCK` | `cpu.lock` in the output directory |

To build elsewhere, set `PALETTE` to a copy of Miasma's stock colour file. The script converts its colours to linear RGB in a temporary header. Miasma's cyan gives the warm gold of the lamps. Green ranges from deep blue-green shadow to the yellow tips of sunlit fronds. An orange core, scattered light and bloom pick out the live cables. Builds sharing one machine can use the same lock file to serialize compilation, rendering and sheet assembly.

## Renderer

Each scene is a separate C++ translation unit. The CPU ray tracer in `engine.h` groups solid geometry and curved mesh patches in a bounding volume hierarchy. It traces shadows, ambient occlusion and reflections, then filters the surface lighting and atmospheric scattering separately before applying bloom and tone mapping.

* `wood.h` sweeps fluted cross sections along cubic splines. The angular coordinates follow each bend so the fissures, lichen and live veins in `bark.h` wrap continuously around the wood.
* In the tape hall and the clearing, shafts of light pass through the canopy. The mill race has a disturbed surface around the paddles.
* Each card uses the same pattern of holes for the visible paper and its shadow. The light shaft follows the curve of the foreground card.
* The glasshouse combines reflective valve envelopes with a transmitted view of the filaments, raindrops on the panes and illuminated moth wings.
* `splice.h` builds the torn pipe walls, collars, hanging conductors, lashings and planks. The falling water follows curved strips over the lip of the gorge.
* `winter.h` builds a perspective terrain mesh. A spatial grid of branching paths controls how light spreads through the snow.
