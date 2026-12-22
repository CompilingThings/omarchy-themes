<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Tidewall

Run `src/tidewall/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=4 SCENE=3 src/tidewall/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Catppuccin Latte palette from
`/usr/share/omarchy/themes/catppuccin-latte/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-the-arch` | A great sea arch in morning surf, white water running through it, a stack beside it and more in the haze. |
| `2-needle-stack` | One tall stack in a low golden sun, the swell wrapping round its foot, a bent tree on its top. |
| `3-surf-burst` | Close and low: a wave bursting on a dark reef against the light, the last one still running off the beds in little falls. |
| `4-tide-pool` | Quiet: a still pool on a rock shelf with weed and shells, the stacks mirrored in it, the sea beyond. |
| `5-cliff-top` | From the grass on top: sea pinks, a bent tree, a line of stacks along the coast and surf far below. |
| `6-last-light` | Dusk: stacks and a far arch in silhouette, the sun going under and its path on calm water. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles, shapes stacks, arches, reefs and cliffs, throws up the spray and composes the six views. |
| `sea.h` | Builds the open sea: trains of swell that bend round the rocks and break, a mesh that follows them, and for every pixel the mirrored coast and sky, the light inside a wave face, the sun's path, and foam from solid white to torn lace. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, fills raised pools with a reflected copy of their surroundings, and builds full falls and small spills. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows fronds for ferns, reeds, and loose flights of birds. |
| `trees.h` | Grows windswept broadleaf crowns and conifers at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `light.h` | Shades stone seams, the wet, weedy and barnacled band between the tides, lichen, moss, bark and spray. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Builds the clouds, and draws the sky, the sun's disc, distance haze, sun shafts and mist. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, gathers the mirror image the sea looks into, shows each pool's reflection only through its own surface, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
