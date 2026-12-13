<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Alien Worlds

Run `src/alien-worlds/build.sh <outdir>` from the repository root. It writes six
3840 × 2160 RGB PNGs at 8 bits per channel and a 1920 × 720 contact sheet named
`sheet.jpg`. Each final uses 32 subpixel samples. Use `SCENE=6` for just the
ocean or `SCENE=6 WIDTH=960 SPP=4 src/alien-worlds/build.sh <outdir>` for a
quick proof named `preview6.png`. Widths must be multiples of 32.

The build needs Bash, GNU awk, flock, GCC with OpenMP, libpng, ImageMagick 7
and the stock palette at `/usr/share/omarchy/themes/ethereal/colors.toml`.
Each scene is computed locally from geometry, light and procedural materials.
The script takes `cpu.lock` in the output directory (or the file named by
`OMARCHY_RENDER_LOCK`) for each render, including proofs and the sheet. Run the script directly so it can
take the lock itself. Allow several GB of RAM for subpixel geometry.
For identical results use the same compiler, CPU and palette.

| File | What it does |
| --- | --- |
| `build.sh` | Reads the Ethereal colours, compiles each scene, renders one at a time with six threads at nice 19, then assembles the sheet. |
| `render.c` | Averages linear radiance, applies a filmic curve and a gentle vignette, protects the status bar and dithers the conversion to 8 bits. |
| `common.h` | Supplies sample positions, colour conversions, vector maths, interpolation and star fields. |
| `profile.h` | Finds visible surfaces along camera slices and interpolates their slopes for lighting. |
| `giant.h` | Projects two ring systems, eclipses and cyclones above dunes lit by the sky and setting sun. |
| `canyon.h` | Models translucent glacier faces, snow shelves, icicles, mist and air trapped under fractured river ice. |
| `crystal.h` | Traces internal reflections, refractions and growth layers in quartz under two cratered moons. |
| `desert.h` | Projects eroded sandstone and chipped stones from the camera and both suns to cast soft shadows on the sand and into the dust. |
| `forest.h` | Builds gills, dew beads, stalks and ferns, then lights the spores, mist and reflections in a stream. |
| `swell.h` | Synthesizes wind waves in four frequency bands with an inverse Fourier transform and shapes the breaking swell. |
| `ocean.h` | Models the storm and basalt stacks, then shades the sea with Fresnel reflections, moon glitter, crest foam and spray. |
