<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Gradient

Run `src/gradient/build.sh <outdir>` from the repository root. This creates six 3840 × 2160, 8-bit sRGB PNGs and a
1920 × 720 JPEG contact sheet. A proof of one scene can be made with
`WIDTH=960 SPP=8 SCENE=3 src/gradient/build.sh <outdir>`. `SPP` sets the samples for each pixel of a surface (160 by default).

The build uses Bash, flock, awk, GCC with C++17 and OpenMP, libpng and ImageMagick 7 (only for the contact sheet, which
is skipped when `magick` is missing). It reads the stock Catppuccin palette from
`/usr/share/omarchy/themes/catppuccin/colors.toml`, or from the file named by `PALETTE`, and runs each render on
`RENDER_THREADS` low-priority CPU threads (six by default) holding `cpu.lock` in the output folder, or the file named
by `OMARCHY_RENDER_LOCK`. No outside pictures, shapes or data are needed.

| Picture | View |
| --- | --- |
| `1-gradient` | The mistakes of a small neural network drawn as a landscape, with bright paths running down to the best answer. |
| `2-network` | A neural network reads the number 3, and every line shows a weight at work. |
| `3-embedding` | A network has sorted 26,000 digits into ten clouds; the unsure ones float in between. |
| `4-boundary` | The border a network found between two spirals of points. |
| `5-epochs` | One slice through the mistakes, drawn 92 times while the network learns. |
| `6-descent` | Thousands of paths run downhill and join like brooks into rivers. |

| File | Role |
| --- | --- |
| `build.sh` | Loads the palette, compiles the renderer and draws the pictures and the contact sheet. |
| `base.h` | Vectors, the camera, soft dots and lines, the glow and the last steps to a PNG. |
| `learn.h` | Two small neural networks and their training: one tells two spirals apart, one reads digits. |
| `scenes.h` | Turns mistakes, weights and answers into the six views. |
| `render.cpp` | Reads the arguments and draws one view. |
