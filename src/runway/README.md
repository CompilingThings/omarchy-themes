<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Runway

The Linux process scheduler as an airport on a foggy night, in the stock
Catppuccin colours. Aeroplanes are processes, the runway is the CPU and the
tower is the scheduler; the pastels are the taxiway, runway and beacon lights.

Run `src/runway/build.sh <outdir>` from the repository root. It writes six
3840 × 2160 RGB PNGs at 8 bits per channel and a 1920 × 720 contact sheet named
`sheet.jpg`. Use `SCENE=3` for just the third picture,
`SCENE=3 WIDTH=960 src/runway/build.sh <outdir>` for a quick proof named
`preview3.png`, and `SCENE=3 CROP=1300,500,1100,800` (left, top, width, height in
full-size pixels) for a full-size cut-out, also written as `preview3.png`.
`SPP=8` lowers the samples per pixel for a faster proof. Widths must be
multiples of 16.

The build needs Bash, GNU awk, flock, G++ with OpenMP (C++17), libpng,
ImageMagick 7 and the stock palette at
`/usr/share/omarchy/themes/catppuccin/colors.toml`. Nothing is downloaded and
no picture, texture or font file is read: every aeroplane, lamp, letter and
raindrop is computed. The script takes `cpu.lock` in the output directory (or
the file named by `OMARCHY_RENDER_LOCK`) for each compile and render, including
proofs and the sheet, and uses six threads at nice 19. Peak memory is about
1.5 GB; one picture takes roughly 5 to 15 minutes on eight cores. For identical
results use the same compiler, CPU and palette.

## How the pictures are made

Each scene is built from plain solids placed by code and sorted into a
bounding-volume tree: boxes, cylinders, spheres, tapered capsules, ellipsoids,
domes, open tubes, and convex solids cut out by planes (wings, fins, cab
roofs). Rays are traced from the camera. Every lamp is a small light with a
range; near a surface all lamps in reach are evaluated with a shadow ray each.
Fog is integrated along each ray: lamps glow in it, and the strong lamps
(landing lamps, floodlights, the tower beacon, headlamps) cast shadowed shafts,
sampled only along the stretch of the ray that lies inside the lamp's cone.
Clear glass lets the ray pass and adds a mirror image on top, so the tower cab,
the tractor cab and the small aeroplane's cabin really have people inside.

An aeroplane is a few hundred parts: fuselage tube, nose and tail cone, wings
built from aerofoil sections with flaps that droop, tip fences, flap track
fairings, engines with an inlet ring, fan and spinner, pylons, tailplane and
fin, landing gear with legs, stays, doors and wheels, position lamps (red,
green, white), red beacons, nose and wing lamps. Its paint is computed from
where a point lies on the aeroplane: the row of lit cabin windows, doors,
flight-deck panes, panel lines, a coloured tail with a ring and a letter, a
name and a number. The names are plain process words such as `init`, `cron`
and `sleep`.

The ground is computed, not painted: asphalt with stones, repair patches and
sealed cracks, or concrete slabs with joints, broom marks and stains; yellow
and white markings with wear; tyre rubber; grass. All of it is wet. Low places
hold standing water, the rest has a thin film, and the surface is given gentle
slopes that are always wider than a pixel, so reflections wander but never
sparkle. Rain is thousands of thin streaks plus rings on the puddles.

Signs use an alphabet drawn in this code: lower-case letters, figures and a
few marks, each a handful of straight strokes and arcs with round ends, with
its own width and side bearings. It appears on lit airport signs (yellow on
black, black on yellow, white on red), on painted name panels, on the
aeroplanes and on the runway itself. All words are made up and neutral.

Each pixel gets 16 to 20 samples. The light that falls on surfaces and the
light scattered in the fog are kept apart from the surface detail and passed
through an edge-aware filter, which removes grain without blurring texture or
shadow edges. A bloom, a filmic tone curve, a vignette, a darker top edge for
the status bar and an ordered dither finish the picture.

| File | What it does |
| --- | --- |
| `build.sh` | Reads the Catppuccin colours into linear-light constants, compiles each scene, renders one at a time, then assembles the sheet. |
| `engine.h` | The renderer: solids and their ray intersections, the tree, lamps, shadows, fog and light shafts, glass, mirror bounce (lit boards can be left out of it), the noise filter, bloom, tone curve, PNG output, and a small 5 × 7 font for screens. |
| `mats.h` | Computed surfaces shared with other themes: panelled steel, dot-matrix signs, gratings, tanks, concrete, hazard stripes, louvres, name plates, screens, treads, cloth. |
| `kit.h` | Colours, the night sky with moon and clouds, mist and steam, steelwork, lamps and small parts. |
| `air.h` | The airport: the sign alphabet, lit signs and boards, the wet ground, edge and inset lights, guard and slope lights, the control tower, hangars, terminal, jet bridges, masts, windsock, tow tractor, fuel truck, carts, ground crew and controllers, rain. |
| `jet.h` | The aeroplanes: the airliner (also as a larger four-engine one and as a stripped hulk) and the small propeller plane. |
| `queue.cpp` | Picture 1: a line of aeroplanes, nose to tail on a wet taxiway, waits at the red stop bar under the board "run queue". |
| `tower.cpp` | Picture 2: the control tower from below in the fog, controllers in the lit cab, the beacon sweeping. |
| `nice.cpp` | Picture 3: a small plane holds short at "nice 19" and lets a big jet roll past. |
| `fork.cpp` | Picture 4: two identical aeroplanes lift off side by side from twin runways behind the board "fork". |
| `zombies.cpp` | Picture 5: the boneyard, dead aeroplanes tagged "defunct", and the tow tractor "reaper". |
| `kill.cpp` | Picture 6: an aeroplane stopped at the stop bar in the rain, the marshaller's wands crossed, the sign "kill -9". |
