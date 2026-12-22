<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Tape-out

Run `src/tape-out/build.sh <outdir>` from the repository root. This creates six 3840 × 2160, 8-bit sRGB PNGs and a
1920 × 720 JPEG contact sheet. A proof of one scene can be made with
`WIDTH=960 SPP=48 SCENE=3 src/tape-out/build.sh <outdir>`. `SPP` sets the light paths for each pixel (288 by default).

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and ImageMagick 7 (only for the contact sheet, which
is skipped when `magick` is missing). It reads the stock Anduril Bluechip palette from
`/usr/share/omarchy/themes/anduril-bluechip/colors.toml`, or from the file named by `PALETTE`, and runs each render on
`RENDER_THREADS` low-priority CPU threads (six by default) holding `cpu.lock` in the output folder, or the file named
by `OMARCHY_RENDER_LOCK`. No outside pictures, shapes or data are needed.

| Picture | View |
| --- | --- |
| `1-tape-out` | Copper wires cross in many layers above the silicon, and signals light some of them up. |
| `2-via` | Bright posts carry signals from one layer of wires down to the next. |
| `3-transistor` | One switch up close: a thin glowing fin with the gate wrapped round it. |
| `4-memory` | Layers of memory cells climb in a long staircase, with a lit post on every step. |
| `5-clock` | The clock tree splits again and again, so that the beat reaches every corner at the same moment. |
| `6-bond` | Fine gold wires arc from the edge of the chip to the frame around it. |

| File | Role |
| --- | --- |
| `build.sh` | Loads the palette, compiles the renderer and draws the pictures and the contact sheet. |
| `core.h` | Vectors, noise-free random numbers, the solid shapes with bevelled edges and the tree that finds what a ray hits. |
| `scenes.h` | Maps the palette onto copper, silicon and signals and builds the six views. |
| `render.cpp` | Follows light through a scene, smooths the remaining noise on each surface, adds the glow and writes the PNG. |
