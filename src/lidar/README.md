<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Lidar

Run `src/lidar/build.sh <outdir>` from the repository root. This creates six 3840 × 2160, 8-bit sRGB PNGs and a
1920 × 720 JPEG contact sheet. A proof of one scene can be made with
`WIDTH=960 SPP=100 SCENE=3 src/lidar/build.sh <outdir>`. `SPP` sets the percent of the normal brightness of a dot (100 by default).

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and ImageMagick 7 (only for the contact sheet, which
is skipped when `magick` is missing). It reads the stock Tokyo Night palette from
`/usr/share/omarchy/themes/tokyo-night/colors.toml`, or from the file named by `PALETTE`, and runs each render on
`RENDER_THREADS` low-priority CPU threads (six by default) holding `cpu.lock` in the output folder, or the file named
by `OMARCHY_RENDER_LOCK`. No outside pictures, shapes or data are needed.

| Picture | View |
| --- | --- |
| `1-crossing` | A street as a self-driving car sees it, with someone walking a dog over the crossing. |
| `2-cathedral` | A cathedral measured from its floor, coloured from blue at the ground to red in the vault. |
| `3-forest` | A forest path between tall trees, with a deer that has just looked up. |
| `4-bridge` | A suspension bridge between rocky shores, with a ship about to pass. |
| `5-city` | A city measured from a plane, with a river, parks and tall towers. |
| `6-metro` | An underground station, drawn in ring after ring of laser light. |

| File | Role |
| --- | --- |
| `build.sh` | Loads the palette, compiles the renderer and draws the pictures and the contact sheet. |
| `base.h` | Vectors, the camera, soft dots, the glow and the last steps to a PNG. |
| `shapes.h` | Distances to simple shapes, a car, a person, a dog and a deer. |
| `scenes.h` | Builds the six places, the turning scanner and the plane that flies over, and colours the dots. |
| `render.cpp` | Reads the arguments and draws one view. |
