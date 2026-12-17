<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Buffer

Six views of a mountain reservoir. Blue water carries data into storage, amber lights trace the machinery that controls it, and a pair of hexadecimal readings mark the two limits of a byte.

| Output | View |
| --- | --- |
| `1-buffer.png` | From the high spur, the full lake presses against a curved wall marked `0xFF`. The first spill breaks over one shoulder. |
| `2-write.png` | Outfalls high in a snowbound pass bring light into the lake. |
| `3-queue.png` | Glass cubes hold moving currents in a line on rails, waiting for the gate. |
| `4-flush.png` | The three sluices open above an inspection walk. A spectrum catches the spray. |
| `5-overflow.png` | A maintenance train stops short of a break in the crest as the lake spills over. |
| `6-empty.png` | At dawn the gauge reads `0x00`. The town below the waterline has reappeared. |

## Build

Run `./build.sh out` to make all six 3840 × 2160 PNGs at 32 samples per pixel. With ImageMagick 7 installed, the same command also writes `out/sheet.jpg`, a 1920 × 720 contact sheet.

The build needs Bash, awk, realpath, flock, nice, g++ with C++17 and OpenMP, and the libpng development files. It converts the Nord colours in `/usr/share/omarchy/themes/nord/colors.toml` to linear light. Set `PALETTE` to point to a copy of that file on another system.

```sh
SCENE=2 ./build.sh out
SCENE=3 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=5 CROP=2180,868,670,500 ./build.sh proofs
PALETTE=./colors.toml RENDER_THREADS=4 ./build.sh out
```

* `SCENE` selects a single picture by number, from 1 to 6.
* `WIDTH` sets the width in pixels. The frame stays at 16∶9. `SPP` overrides the sample count.
* `CROP` gives the left and top coordinates followed by width and height, all in pixels at the selected resolution. Leave a margin around bright subjects since lights beyond the crop cannot contribute to bloom.
* A crop or a width other than 3840 writes `preview1.png` through `preview6.png` for the selected views.
* `RENDER_THREADS` defaults to six. Compilation, rendering and assembly of the sheet take the lock at `OMARCHY_RENDER_LOCK`, which defaults to `cpu.lock` in the output directory.

## Rendering

The scenes share a subpixel sampler, a linear-light bloom pyramid, a filmic highlight curve and a dithered sRGB output stage. Each scene builds its own geometry and light fields in memory.

The mountain views use shaded relief maps. In the valley, the reflection of the ridgeline bends across the lake independently of the currents below. At the intake, separate layers carry reflections, outfalls, spray and blowing snow.

Inside the dam, rays pass through a hierarchy of beams and machinery to reach the queue. Each cube bends the light of a different current. The spillway view uses three vanishing points and carries droplets along the trajectories of the jets.

The storm and dawn views share a tiled drawing pass for small details. The breaker wraps around a curved front above the damaged railway. In the drained basin the last pools reflect the old town through a ripple field, among cracked mud and mineral deposits.

