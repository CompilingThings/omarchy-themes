<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Redrock

Run `src/redrock/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=4 SCENE=3 src/redrock/build.sh <outdir>`.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7 (only for the contact sheet, which is skipped when `magick` is
missing). It reads the stock Flexoki Light palette from
`/usr/share/omarchy/themes/flexoki-light/colors.toml`, or from the file named
by `PALETTE`, and runs each render on `RENDER_THREADS` low-priority CPU
threads (six by default) holding `cpu.lock` in the output folder, or the file
named by `OMARCHY_RENDER_LOCK`. No external geometry or texture files are needed.

| Picture | View |
| --- | --- |
| `1-arch-oasis` | A sandstone arch over the river, palms on the banks and a fall off the right pier. |
| `2-rimfall` | The fall close up: chutes, ledges, spray and wet rock. |
| `3-slot-canyon` | Inside a narrow water-cut slot, with one shaft of light on a small tree. |
| `4-palm-spring` | A still pool among date palms, with lily pads and reflections. |
| `5-mesa-dusk` | Buttes in haze after sunset, seen from a rim ledge. |
| `6-hanging-garden` | A seep wall of ferns and creepers under an overhang, dripping into a pool. |

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection, mesh primitives and the per-picture look settings. |
| `scenes.h` | Maps the palette onto scene roles and composes the six views: rock, ground, water, plants, light and air. |
| `terrain.h` | Stacks bedded slabs into rock masses of any shape, skins far cliffs and buttes, lays open ground, floods still water with a reflected copy of the scene, and builds full falls. |
| `landscape.h` | Builds single stones with rounded, chipped edges and split beds, turf, grass tufts, flowers, roots and trailing plants. |
| `plants.h` | Grows fronds for date palms and ferns, reeds, and loose flights of birds. |
| `trees.h` | Grows windswept broadleaf crowns and conifers at four levels of detail. |
| `water.h` | Divides a fall into chutes and strands and models impacts, runoff and droplets at its ledges. |
| `light.h` | Shades sandstone bands, seams, damp patches and moss, sand and bark. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Draws the sky, distance haze, low mist, sun shafts and spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, resolves planar water reflections, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
