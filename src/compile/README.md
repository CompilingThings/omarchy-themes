<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Compile

An orbital shipyard turns source code into a running program. The ship carries the letters ELF for Executable and Linkable Format. Six C++ scenes share one Retro-82 palette.

| Wallpaper | View |
| --- | --- |
| `1-compile.png` | Two circular dies weave the ship around a bright seam of welds. |
| `2-source.png` | A collector dives between walls of C and pulls lines of light towards the yard. |
| `3-parse.png` | Cranes fit an expression tree together. Its two smaller clutches add and subtract. The large one multiplies the results. |
| `4-error.png` | An inspection tug finds a missing semicolon in the hull. |
| `5-link.png` | From the aft section, look through the middle module towards the bow as the guides engage. |
| `6-run.png` | Four engines fire as the ship clears the open rings at dawn. |

## Build

Run `./build.sh out` from this directory to make all six 3840 × 2160 PNGs at 32 samples per pixel. ImageMagick 7 adds a 1920 × 720 contact sheet called `sheet.jpg` when installed. The build needs Bash, awk, flock, g++ with C++17 and OpenMP, and the libpng development files.

```sh
./build.sh out
SCENE=2 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=4 CROP=1900,520,1100,900 ./build.sh proofs
PALETTE=colors.toml RENDER_THREADS=12 SCENE=6 ./build.sh out
```

The default palette is `/usr/share/omarchy/themes/retro-82/colors.toml`. On other systems set `PALETTE` to a copy of that file. The build converts its sRGB values to linear light before compiling the scenes.

Set `SCENE` to a number from 1 through 6 to build one picture. `WIDTH` sets the width of the full 16∶9 frame and `SPP` sets the number of samples per pixel. `CROP` takes x, y, width and height in pixels from the top left. Allow a margin for the glow filter. Crops and widths other than 3840 write `preview1.png` through `preview6.png`. The default thread limit is six. Set `OMARCHY_RENDER_LOCK` to share a lock with other builds, or the build will use `cpu.lock` in the output directory.

## Drawing the yard

The CPU ray tracer in `engine.h` traces the metalwork, shadows and local lights, then filters surface lighting and fog separately. Scene functions add light along each sightline for the exhaust, welding flares and alignment beams. A multiscale bloom filter spreads the strongest highlights.

The wireframe and the plating use the same hull stations. In Link the forward decks are separate from the open coupling frame. Run fills in the aft decks and adds the keel hardware visible from below. Source draws its own stroke alphabet, and Error cuts both parts of the punctuation into the armour. No external meshes, textures or fonts are required.
