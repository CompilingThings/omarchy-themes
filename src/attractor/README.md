<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Attractor

Run `src/attractor/build.sh <outdir>` from the repository root. This creates six 3840 × 2160, 8-bit sRGB PNGs and a
1920 × 720 JPEG contact sheet. A proof of one scene can be made with
`WIDTH=960 SPP=20 SCENE=3 src/attractor/build.sh <outdir>`. `SPP` sets the millions of steps, the measure for how long each rule is followed (400 by default).

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and ImageMagick 7 (only for the contact sheet, which
is skipped when `magick` is missing). It reads the stock Ethereal palette from
`/usr/share/omarchy/themes/ethereal/colors.toml`, or from the file named by `PALETTE`, and runs each render on
`RENDER_THREADS` low-priority CPU threads (six by default) holding `cpu.lock` in the output folder, or the file named
by `OMARCHY_RENDER_LOCK`. No outside pictures, shapes or data are needed.

| Picture | View |
| --- | --- |
| `1-silk` | Rings of silk, from one short rule with four sines and cosines. |
| `2-butterfly` | The butterfly that Edward Lorenz found in a simple model of the weather. |
| `3-bloom` | Chaos that repeats itself seven times round a ring. |
| `4-coil` | One long thread winds itself into a ball and runs back through the middle. |
| `5-veil` | Thin veils of light, folded over each other like a shell. |
| `6-propeller` | Three equal wings: a flow that treats left, up and forward the same. |

| File | Role |
| --- | --- |
| `build.sh` | Loads the palette, compiles the renderer and draws the pictures and the contact sheet. |
| `base.h` | Vectors, the camera, soft dots and lines, the glow and the last steps to a PNG. |
| `maps.h` | Counts how often each pixel is visited and turns the counts into light without grain. |
| `scenes.h` | The six rules, their colours and the threads in space. |
| `render.cpp` | Reads the arguments and draws one view. |
