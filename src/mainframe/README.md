<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Mainframe

Run `src/mainframe/build.sh <outdir>` from the repository root. The six
3840 × 2160, 8-bit sRGB PNGs use 32 primary samples per pixel. The script
also writes a 1920 × 720 contact sheet named `sheet.jpg`.

Requires Bash, GNU awk, GCC with OpenMP, libpng, ImageMagick 7, flock, and the
stock `/usr/share/omarchy/themes/hackerman/colors.toml`. Each render runs
at nice 19 with up to six threads holding `cpu.lock` in the output folder (or the file named by `OMARCHY_RENDER_LOCK`).
All geometry, markings and light maps are generated locally.

| File | Role |
| --- | --- |
| `build.sh` | Decodes the palette to linear RGB, compiles each scene, schedules renders and assembles the sheet. |
| `common.h` | Provides vector arithmetic, interpolation and deterministic spatial sampling. |
| `render.c` | Integrates subpixel samples, filters optical glare at eight scales, rolls off highlights and uses ordered rounding for 8-bit colour. |
| `city.h` | Traces the skyline, rotated exchange and elevated roads with indirect light, glass reflections and layers of street-lit fog. |
| `circuit.h` | Builds the semiconductor terraces and trace beds, with a thin lens focused on the processor. |
| `hall.h` | Traces the racks and cables, integrates shafts through the skylights and renders a second view for the polished floor. |
| `globe.h` | Projects hand-plotted coastlines, relay links and orbital paths into a luminous sphere above a reflective projector. |
| `tunnel.h` | Finds the curved tunnel walls and integrates moving light packets over a finite shutter interval. |
| `monolith.h` | Etches a radial instrument and branching circuits into a ceramic pillar overlooking a lone observer in a fractured basalt basin. |
| `peaks.h` | Projects three overlapping mountain meshes, with light and terrain shadows calculated along the ridges. |

For a proof, prefix the command with `SCENE=5 WIDTH=960 SPP=4`. For a
native-scale detail, use `SCENE=5 CROP=1060,505,900,640 SPP=16`. Crop
coordinates are left, top, width and height in pixels. The widest glare
can differ at crop boundaries. `SCENE=sheet` rebuilds just the contact sheet.
