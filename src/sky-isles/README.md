<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Sky Isles

Run `src/sky-isles/build.sh <outdir>` from the repository root. This creates
six 3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. A proof
of one scene can be made with `WIDTH=960 SPP=4 SCENE=3 src/sky-isles/build.sh <outdir>`.
Set `REVIEW_DIR` to an absolute directory outside the output folder to save
a 1280-pixel overview and four native-resolution detail crops per final.

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and
ImageMagick 7. It reads the system Everforest palette from
`/usr/share/omarchy/themes/everforest/colors.toml` and runs each render on
six low-priority CPU threads holding `cpu.lock` in the output folder (or the file named by `OMARCHY_RENDER_LOCK`).
No external geometry or texture files are needed.

| File | Role |
| --- | --- |
| `build.sh` | Loads palette values, compiles the renderer, schedules the pictures and assembles the sheet. |
| `base.h` | Provides linear colour, geometry, deterministic variation, camera projection and mesh primitives. |
| `scenes.h` | Places islands, trees, architecture, lights and birds for the six views. |
| `landscape.h` | Builds rock with rounded, chipped edges and split beds, turf, riverbanks, grass, roots and trailing plants. |
| `water.h` | Divides the river into falling chutes and models impacts, runoff and droplets at two ledges. |
| `boughs.h` | Models the foreground fir branches with curved needles and cones. |
| `trees.h` | Grows windswept oak crowns and tiered pine boughs at four levels of detail. |
| `houses.h` | Models the lighthouse, keeper’s house and timber cabin, down to panes and fittings. |
| `relics.h` | Builds planked bridges, braided ropes, pendant lamps and a weathered stone arcade with ivy. |
| `light.h` | Shades stone seams, damp patches and moss. Computes contact shadows, soft sunlight, reflections and sky fill. |
| `weather.h` | Integrates direct and indirect light in the cloud volume and disperses light in waterfall spray. |
| `render.cpp` | Rasterizes 32 visibility samples per pixel, shares material evaluations within each surface, applies lens effects and a filmic curve, then diffuses rounding error for 8-bit output. |
