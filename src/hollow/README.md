<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Hollow

Run `src/hollow/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=4 SCENE=3 src/hollow/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Anduril Bluechip palette from
`/usr/share/omarchy/themes/anduril-bluechip/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-skylight-fall` | A fall pours through a hole in the cavern roof, down a sunlit wall into the lake. |
| `2-mushroom-shore` | A colony of glowing toadstools on a mossy shore, the sunlit fall far behind. |
| `3-root-curtain` | Looking up at the opening: hanging roots, falling leaves, trees on the rim and birds. |
| `4-still-lake` | The wide mirror lake with dripstone columns, islets and two far shafts of light. |
| `5-fern-island` | An islet in a pool of sunlight: a small tree, ferns, flowers and a stepped spring. |
| `6-deep-passage` | A river passage with a chain of toadstool lights leading to a far blue chamber. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives, the shore map of the lake and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles and composes the six views: cavern, roof openings, dripstone, water, plants, light and air. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, lays open ground, floods still water with a reflected copy of the scene, and builds full falls and the boil at their foot. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows fern fronds, glowing toadstools, long hanging roots, falling leaves and loose flights of birds. |
| `trees.h` | Grows windswept broadleaf crowns and conifers at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `lake.h` | Shades still water: bends the reflection through ripples and rings, shows the shallows, and adds shore lines, foam and glints. |
| `light.h` | Shades limestone beds, seams, damp patches and moss, bark and falling water. Computes contact shadows, soft sunlight through the roof openings, daylight pools and the light of the toadstools. |
| `weather.h` | Draws the sky seen through an opening, distance haze, low mist, sun shafts and spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, gathers planar water reflections, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
