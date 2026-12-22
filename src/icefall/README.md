<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Icefall

Run `src/icefall/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=8 SCENE=3 src/icefall/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Nord palette from
`/usr/share/omarchy/themes/nord/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-frozen-fall` | A frozen waterfall on a dark, bedded cliff, snowy firs, rugged peaks behind a bank of cloud, an open stream in front. |
| `2-ice-cave` | Inside a glacier, looking out along the brook that cut the cave; daylight soaks through the scalloped walls. |
| `3-glacier-lake` | The broken front of a glacier in low sun, icebergs and floes on a still lake. |
| `4-clear-ice` | Clear lake ice with cracks and bubbles below its surface, the sun rising in a notch between two mountains. |
| `5-snow-brook` | A brook stepping down through a firwood, snow caps on its stones, icicles beside the fall. |
| `6-northern-lights` | Night: the aurora over a lake, a frozen fall on the far cliff and a tent with a lamp inside. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles and composes the six views, with the cave walls, the glacier blocks, the icebergs and the tent. |
| `frost.h` | Builds snowfields, mountain ranges with snow on every slope that holds it, icicles, frozen falls made of ribs and pillars, pillows of snow, snow-capped stones and snowy firs. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, fills level pools with a reflected copy of their surroundings, and builds full falls and small spills. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows plain fronds for distant ferns, reeds, and loose flights of birds. |
| `trees.h` | Grows conifers and windswept broadleaf crowns at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `light.h` | Shades stone, snow with its crystals, blue ice, and mountain faces split into rock and snow per pixel. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Builds cloud banks, and draws the sky, stars, aurora curtains, distance haze and spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, shows each pool's reflection and its sunlit bed of pebbles only through its own surface, draws the cracks and bubbles inside clear lake ice, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
