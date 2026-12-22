<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Blossom

Run `src/blossom/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=4 SCENE=3 src/blossom/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Rose Pine palette from
`/usr/share/omarchy/themes/rose-pine/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-spilling-pools` | Stone shelves stepping down a mountainside, each pool spilling into the next; the long fall in the middle. |
| `2-petal-fall` | Low over a still pool: an old blossom tree leaning out, petals in rafts on the water, a mossy cairn. |
| `3-mist-valley` | Wide: terraced stacks and ridges standing out of the cloud at first light, seen from a near shelf. |
| `4-stone-stair` | A worn stair climbing from a causeway between two pools under meeting boughs, a rill running beside it. |
| `5-first-sun` | Against the rising sun: a backlit crown, shafts through the branches, dark slabs in front. |
| `6-moon-pool` | Before dawn: one still pool, a pale moon and its reflection. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles, lays out shelves, pools, stacks and ridges, and composes the six views. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, fills raised pools with a reflected copy of their surroundings, and builds full falls and small spills. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows fronds for ferns, reeds, and loose flights of birds. |
| `trees.h` | Grows windswept flowering crowns with small five-petalled flowers, and conifers, at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `light.h` | Shades stone seams, damp patches and moss, soil and bark. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Builds the cloud sea, and draws the sky, the moon, distance haze, sun shafts and spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, shows each pool's reflection only through its own surface, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
