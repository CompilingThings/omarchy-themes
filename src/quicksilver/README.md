<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Quicksilver

Run `src/quicksilver/build.sh <outdir>` from the repo root to render six
3840 × 2160, 8-bit sRGB PNGs and a 1920 × 720 JPEG contact sheet. The build
uses Bash, GNU awk, g++ with C++17 and OpenMP, libpng, flock, ImageMagick 7
and the stock `/usr/share/omarchy/themes/matte-black/colors.toml`. Each
render takes the lock `cpu.lock` in the output folder (or the file named by `OMARCHY_RENDER_LOCK`) separately and runs at nice 19 on at most six threads.
The knot and arch use 64 samples per pixel. The other scenes use 32. Fission
refines the lens integration over projected droplets to 128 or 512
samples, depending on their size and distance from the focal plane.
Sampling is deterministic. For byte comparisons, use the same machine,
compiler, palette and image libraries. The build targets the host CPU.

For a quick proof use `SCENE=4 WIDTH=960 SPP=4 src/quicksilver/build.sh <outdir>`.
For a detail at native density use `SCENE=3 CROP=1200,700,640,480 src/quicksilver/build.sh <outdir>`.
Crop coordinates start at the upper left and give x, y, width and height.
Both modes write a numbered preview PNG. Bloom near the outside of a crop
is computed from the available pixels.

| File | Purpose |
| --- | --- |
| `build.sh` | Reads the palette, compiles and runs the scenes, assembles the sheet. |
| `common.h` | Linear colour conversion, vector arithmetic and interpolation. |
| `geometry.h` | Parametric grids, bounds hierarchy and ray intersections. |
| `render.cpp` | Subpixel integration, lens scatter, vignette, film curve and ordered rounding for 8-bit output. |
| `knot.h` | Swept trefoil, curved diffuser, reflected panels, area shadows and a rough floor mirror. |
| `glass.h` | Dielectric optics, absorption along internal chords, shaped softboxes, forward caustics and rough reflections. |
| `gyroid.h` | Implicit thickened gyroid, rounded cuts, layer lines and area-light visibility. |
| `ribbons.h` | Spline-driven folds, thread shading, woven edges and soft shadows in fabric coordinates. |
| `rings.h` | A compression arch of seven upright rings in two seats, with turned profiles, contact shadows and brushed reflections. |
| `magma.h` | Fluid necks, hot droplets and incandescent fissures in plates of cooling crust. |
