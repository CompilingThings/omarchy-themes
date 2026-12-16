<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Filament

Glowing glass tubes from a mad scientist's bench, in the stock Ristretto colours.

Run `src/filament/build.sh <outdir>` from the repository root. It writes five
3840 × 2160 RGB PNGs at 8 bits per channel and a 1920 × 720 contact sheet named
`sheet.jpg`. Use `SCENE=3` for just the oscilloscope,
`SCENE=3 WIDTH=960 src/filament/build.sh <outdir>` for a quick proof named
`preview3.png`, and `SCENE=3 CROP=1300,500,1100,800` (left, top, width, height in
full-size pixels) for a full-size cut-out, also written as `preview3.png`.
Widths must be multiples of 16.

The build needs Bash, GNU awk, flock, GCC with OpenMP, libpng, ImageMagick 7
and the stock palette at `/usr/share/omarchy/themes/ristretto/colors.toml`.
Nothing is downloaded and no picture or texture file is read: every shape,
numeral, wood grain and spark is computed. The script takes `cpu.lock` in the
output directory (or the file named by `OMARCHY_RENDER_LOCK`) for each render,
including proofs and the sheet, and uses six threads at nice 19. Peak memory is
under 1 GB. For identical results use the same compiler, CPU and palette.

## How the pictures are made

Every object is a signed distance function and is found by sphere tracing.
Glass is real glass: a shell about 1 mm thick with a refractive index of 1.5.
A camera ray is bent on the way in and on the way out, and at each of the four
surfaces it crosses a mirror ray is sent off with its Fresnel weight, so the
lamps of the room, the back wall of the tube and the glowing parts inside all
show in the glass. The mirror film of a valve's getter is a coating on the
inner surface. Lamps are rectangles (one is a window with glazing bars) that
are looked up exactly by mirror rays; neon and arcs are added along each ray
from its closest approach to the glowing wire. Each pixel gets 4 samples, and
16 where it or its neighbours disagree. A six-level blur gives the lens glow.

| File | What it does |
| --- | --- |
| `build.sh` | Reads the Ristretto colours into linear-light constants, compiles each scene, renders one at a time, then assembles the sheet. |
| `render.c` | Samples the pixels, adds the lens glow, applies the tone curve, vignette and dither, writes the PNG. |
| `core.h` | Vector maths, noise, distance functions, lamps, shadows, shading and the ray tracer with its glass. |
| `parts.h` | The stroke numerals 0-9, the Nixie tube, the radio valve, walnut, the bench top and the shared materials. |
| `valve.h` | Picture 1: one valve close up - anode, grids, micas, getter and heater. |
| `tesla-coil.h` | Picture 2: a Tesla coil; the arcs are branching random-midpoint bolts. |
| `oscilloscope.h` | Picture 3: a round green-phosphor screen drawing a 3:2 Lissajous knot. |
| `valve-rack.h` | Picture 4: rows of valves on a long chassis, fading into the dark. |
| `bench.h` | Picture 5: a breadboard with a valve and two Nixies, a knife switch, a coil and braided cloth wire. |
