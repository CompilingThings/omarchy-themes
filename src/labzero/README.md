<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# LabZero

Run `src/labzero/build.sh <outdir>` to draw the six desktop wallpapers,
a 1920 × 720 JPEG contact sheet and a native crop from each finished PNG
in `<outdir>/crops/`. All six wallpapers are 3840 × 2160, 16-bit sRGB.

The build uses Bash, Python 3, GCC with C++20 and OpenMP, pkg-config, Cairo
1.18 with floating-point surfaces, libpng, JetBrainsMono Nerd Font, flock
and ImageMagick 7. It runs offline on the CPU. Use the same toolchain,
libraries, fonts and palette to reproduce the files exactly. The script
derives the palette from the four site colours with `palette.py`; set
`PALETTE` to a palette JSON file to use another one.

Every render runs at nice 19 and uses at most six threads. `src/build`
passes the lock file in `OMARCHY_RENDER_LOCK`. When run directly, the
script uses `cpu.lock` in the output directory.

For a quick proof, run `SCENE=3 WIDTH=960 src/labzero/build.sh <outdir>`.
For a native framing test use `SCENE=3 CROP=1920,415,994,1006` with the
same command. The coordinates are left, top, width and height. Proofs
trace the robot at half the pixel density and skip its mirror bounce. Use `SCENE=sheet` to rebuild just the
sheet from existing finals.

| File | Role |
| --- | --- |
| `build.sh` | Loads the palette, compiles and runs the six scenes, extracts crops and assembles the sheet. |
| `palette.py` | Derives the Omarchy palette. Accepts the landing page CSS as an optional argument. |
| `art.h` | Defines the drawing interface and names the inks. |
| `render.cpp` | Integrates linear light in strips, adds bloom and highlight roll-off, and encodes the output. Sampling is 7 × 7 for scenes 1–4, 8 × 8 for the lab close-up and 6 × 6 for the lake. |
| `sdf.h` | Vectors, frames, chamfered distance primitives and the bounded sphere tracer for the robot. |
| `trace.h` | Lights the traced robot per pixel: scene lamps with soft shadows, occlusion, GGX highlights, one mirror bounce, glowing optics. Keeps the result as a sprite. |
| `rabbit.h` | Traces the scene's robot once and places the sprite into the current view or a reflected view. |
| `scientist.h` | Solves the skeleton from a pose (bone directions, arm reach targets, camera) and assembles the model. |
| `poses.h` | The six poses and the light rig each scene throws on the robot. |
| `head.h` | Faceted helmet plates over a graphite skull, optics, jaw, whisker sensors, segmented ears, neck. |
| `body.h` | Chest, waist and pelvis blocks, plated limbs with hinge barrels and pistons, feet and four-finger hands. |
| `coat.h` | The open lab coat: shell, lapels, pockets, belt, vent, rolled sleeves, collar, buttons and pens. |
| `notebook.h` | The clipboard with its record sheet and the tablet with a lit table. |
| `chase.h` | Projects the board, leads, traces, aperture and running reflection. |
| `rabbit-hole.h` | Lights the machined rim and nested barrel walls below the leap. |
| `down-the-hole.h` | Shades the helical glass tunnel and typesets the falling records. |
| `warren.h` | Builds the archive chambers, transport shafts and glass table stacks. |
| `lab.h` | Draws the night bench, keyboard, instruments and verification terminal. |
| `from-zero.h` | Lights the ridges, reflects the sky and ring in moving water and plots the rising stars. |
