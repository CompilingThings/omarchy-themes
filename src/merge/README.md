<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Merge

Git history as a great railway at dusk and at night, in the stock Kanagawa
colours. Branches are lines that leave the main line and come back, commits
are the small lamps beside the rails (one colour per branch), a merge is where
two lines run together, and a tag is a station sign.

Run `src/merge/build.sh <outdir>` from the repository root. It writes six
3840 × 2160 RGB PNGs at 8 bits per channel and a 1920 × 720 contact sheet named
`sheet.jpg`. Use `SCENE=3` for just the third picture,
`SCENE=3 WIDTH=960 src/merge/build.sh <outdir>` for a quick proof named
`preview3.png`, and `SCENE=3 CROP=1300,500,1100,800` (left, top, width, height in
full-size pixels) for a full-size cut-out, also written as `preview3.png`.
`SPP=8` lowers the samples per pixel for a faster proof. Widths must be
multiples of 16.

The build needs Bash, GNU awk, flock, G++ with OpenMP (C++17), libpng,
ImageMagick 7 and the stock palette at
`/usr/share/omarchy/themes/kanagawa/colors.toml`. Nothing is downloaded and no
picture, texture or font file is read: every rail, rivet, letter and raindrop
is computed. The script takes `cpu.lock` in the output directory (or the file
named by `OMARCHY_RENDER_LOCK`) for each compile and render, including proofs
and the sheet, and uses six threads at nice 19. Peak memory is about 1.5 GB;
one picture takes roughly 5 to 15 minutes on eight cores. For identical
results use the same compiler, CPU and palette.

## How the pictures are made

Each scene is built from plain solids (boxes, cylinders, spheres, tapered
capsules, ellipsoids, domes and open tubes) placed by code, tens of thousands
per picture, and sorted into a bounding-volume tree. Rays are traced from the
camera. Every lamp is a small light with a range; near a surface all lamps in
reach are evaluated with a shadow ray each, so shadows are stable. Fog is
integrated along each ray: lamps glow in it, and the strong lamps (headlights,
flood lamps, work lights) cast shadowed shafts. Steam and ground mist are noise
fields in the same fog. Wet ground, puddles, paint, glass and polished rail
heads mirror the scene with one bounce.

A line is a centre line that runs along one axis and shifts sideways through
smooth ramps; points are simply two lines that share a stretch. Rails are laid
in short pieces along it, sleepers and clips are real solids near the camera
and painted on the ballast far away. Vehicles are built around the origin and
then seated on a line by their two bogie centres, so they follow the curves.

Surfaces are computed, not painted: panel seams, rivet rows, grime, brick
courses with lit windows, ballast stones, paving slabs, the lit insides of
carriage windows with seats and heads, and a 5 × 7 font drawn in this code,
used as dots on the indicator boards and with rounded corners on the name
boards (made-up neutral words only). Rain is thousands of thin streaks that
catch whatever lamp is near, plus rings on the puddles.

Each pixel gets 20 to 24 samples. The light that falls on surfaces and the
light scattered in the fog are kept apart from the surface detail and passed
through an edge-aware filter, which removes grain without blurring texture or
shadow edges. A bloom, a filmic tone curve, a vignette, a darker top edge for
the status bar and an ordered dither finish the picture.

| File | What it does |
| --- | --- |
| `build.sh` | Reads the Kanagawa colours into linear-light constants, compiles each scene, renders one at a time, then assembles the sheet. |
| `engine.h` | The renderer: solids and their ray intersections, the tree, lamps, shadows, fog and light shafts, mirror bounce, the noise filter, bloom, tone curve, PNG output, and the 5 × 7 font. |
| `mats.h` | Computed surfaces shared with other themes: panelled steel, dot-matrix signs, gratings, tanks, concrete, hazard stripes, louvres, name plates, screens, treads, cloth. |
| `kit.h` | Colours, the dusk and night sky with moon, clouds and hills, the ground (ballast, cinders, puddles, rain rings), mist and steam, steelwork, lamps, sheds, chimneys, the clock face and the track workers. |
| `rail.h` | The railway: rails, sleepers, line lamps, point machines, switch lanterns, signals, masts and wires, platforms, canopies, brick buildings, the signal box, the electric locomotive, coaches, goods wagons, the shunter, travellers, name boards and rain. |
| `merge.cpp` | Picture 1: the station throat from the signal tower at dusk; dev, main and feat run into one. |
| `branch.cpp` | Picture 2: a train swings off the main line onto the new line lit in green, the pointsman at the switch lantern. |
| `conflict.cpp` | Picture 3: two trains nose to nose under red signals in the rain, the crew between them. |
| `tag.cpp` | Picture 4: the night express under the station sign "v1.0", clock, lamps and steam. |
| `rebase.cpp` | Picture 5: a gantry crane carries a stretch of line, little train and all, from the old points to the new. |
| `log.cpp` | Picture 6: the whole network from a hill at night, lamps in every branch colour out to the horizon. |
