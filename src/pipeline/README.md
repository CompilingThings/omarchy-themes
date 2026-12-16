<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Pipeline

A data factory at night in fog, where every machine is a Linux command, in the
stock Lumon colours. Blocks of text ride lit belts from `cat` through `grep`,
`sort` and `tee`; the rejects fall into `/dev/null`, and `cron` keeps the time.

Run `src/pipeline/build.sh <outdir>` from the repository root. It writes six
3840 × 2160 RGB PNGs at 8 bits per channel and a 1920 × 720 contact sheet named
`sheet.jpg`. Use `SCENE=3` for just the sort tower,
`SCENE=3 WIDTH=960 src/pipeline/build.sh <outdir>` for a quick proof named
`preview3.png`, and `SCENE=3 CROP=1300,500,1100,800` (left, top, width, height in
full-size pixels) for a full-size cut-out, also written as `preview3.png`.
`SPP=8` lowers the samples per pixel for a faster proof. Widths must be
multiples of 16.

The build needs Bash, GNU awk, flock, G++ with OpenMP (C++17), libpng,
ImageMagick 7 and the stock palette at
`/usr/share/omarchy/themes/lumon/colors.toml`. Nothing is downloaded and no
picture, texture or font file is read: every shape, rivet, letter and wisp of
steam is computed. The script takes `cpu.lock` in the output directory (or the
file named by `OMARCHY_RENDER_LOCK`) for each compile and render, including
proofs and the sheet, and uses six threads at nice 19. Peak memory is about
1.5 GB; one picture takes roughly 5 to 15 minutes on eight cores. For identical
results use the same compiler, CPU and palette.

## How the pictures are made

Each scene is built from plain solids (boxes, cylinders, spheres, tapered
capsules, ellipsoids, domes and open tubes that can be perforated) placed by
code, a few tens of thousands per picture, and sorted into a bounding-volume
tree. Rays are traced from the camera. Every lamp is a small light with a
range; near a surface all lamps in reach are evaluated with a shadow ray each,
so shadows are stable, and only crowded places fall back to sampling. Fog is
integrated along each ray: lamps glow in it, and the strong "hero" lamps cast
shadowed shafts (through the holes of the sieve drum, for example). Steam and
ground mist are noise fields in the same fog. Wet ground and glass mirror the
scene with one bounce.

Surfaces are computed, not painted: panel seams, rivet rows, grime streaks,
rub marks, hazard stripes, louvres, gratings, a 5 × 7 dot font drawn in this
code for the signs, name plates, screens and the lines on the text blocks
(made-up neutral words). Box edges get a small bevel so they catch the light.

Each pixel gets 16 to 32 samples. The light that falls on surfaces and the
light scattered in the fog are kept apart from the surface detail and passed
through an edge-aware filter (it follows surface, depth and the measured noise
of each pixel), which removes grain without blurring texture or shadow edges.
A bloom, a filmic tone curve, a vignette, a darker top edge for the status bar
and an ordered dither finish the picture.

| File | What it does |
| --- | --- |
| `build.sh` | Reads the Lumon colours into linear-light constants, compiles each scene, renders one at a time, then assembles the sheet. |
| `engine.h` | The renderer: solids and their ray intersections, the tree, lamps, shadows, fog and light shafts, mirror bounce, the noise filter, bloom, tone curve, PNG output, and the 5 × 7 font. |
| `mats.h` | Computed surfaces: panelled steel, text blocks, dot-matrix signs, belts, gratings, tanks, concrete, hazard stripes, louvres, name plates, screens, the drum skin, treads, cloth. |
| `kit.h` | The factory kit: colours, sky, wet ground, steam, and builders for belts, blocks, signs, railings, ladders, stairs, catwalks, pipes, valves, tanks, lamps, the pit, the clock face, workers, robots, a tug and the distant plant. |
| `pipeline.cpp` | Picture 1: the whole factory from the high deck. |
| `grep.cpp` | Picture 2: the sieve drum close up, matches dropping through, rejects down the chute. |
| `sort.cpp` | Picture 3: inside the sort tower, looking up at the stacker crane and the racks. |
| `tee.cpp` | Picture 4: the T-junction, one stream on, its twin up to the `out.log` tanks. |
| `dev-null.cpp` | Picture 5: the pit at ground level, the belt dropping blocks into it. |
| `cron.cpp` | Picture 6: the clock tower at three at night, one machine waking, the watcher on the walkway. |
