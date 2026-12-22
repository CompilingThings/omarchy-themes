<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Oldwood

Run `src/oldwood/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=8 SCENE=3 src/oldwood/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Everforest palette from
`/usr/share/omarchy/themes/everforest/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-root-bridge` | A giant trunk whose roots arch over the brook, a fall under the arch, ferns, sun through the fog behind. |
| `2-stream-steps` | Low on the brook: a stair of small falls over mossy slabs between two great trees, a clear pool with pebbles. |
| `3-cathedral` | Looking straight up the trunks into the canopy: rays pouring down, lichen hanging from dead limbs. |
| `4-fern-floor` | The forest floor close: a fallen log with shelf fungus, a rill, toadstools, fern fronds with the light in them. |
| `5-fog-glade` | A clearing at sunrise: the low sun cut into hard beams by the trunks, a still pond, a deer far off. |
| `6-fallen-giant` | Dusk: a fallen trunk bridging a ravine, saplings on its back, the brook and a long fall far below. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles, lays out the brook, its weirs and banks, the forest floor and its plants, and composes the six views. |
| `wood.h` | Builds the giant trees: trunks with furrowed, plated bark in the mesh, buttresses, gnarled forking roots, braided root arches, fallen logs, crowns of fir boughs; also moss cushions, river stones, fine ferns, wood sorrel, flower spires, shelf fungus, toadstools, hanging lichen and the shading canopy with its sun gaps. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, fills level pools with a reflected copy of their surroundings, and builds full falls and small spills. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows plain fronds for distant ferns, reeds, and loose flights of birds. |
| `trees.h` | Grows conifers and windswept broadleaf crowns at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `light.h` | Shades stone, bark fibres, moss, the forest floor and fungus. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Builds fog banks, and draws the sky, distance haze, sun shafts and spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, shows each pool's reflection and its sunlit bed of pebbles only through its own surface, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
