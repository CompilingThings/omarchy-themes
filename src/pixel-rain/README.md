<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Pixel Rain

Run `src/pixel-rain/build.sh <outdir>` from the repository root for six
3840 × 2160 indexed PNGs and a 1920 × 720 contact sheet. The build uses Bash,
GNU awk, a C++17 compiler (g++), libpng, util-linux flock, and ImageMagick 7.
It reads `/usr/share/omarchy/themes/tokyo-night/colors.toml` and takes
`cpu.lock` in the output folder (or the file named by `OMARCHY_RENDER_LOCK`) while it draws.

The art is drawn once on a 640 × 360 grid. Each cell becomes exactly 6 × 6
identical pixels. The palette consists of the 24 unique stock colours and 16
fixed blends of those colours. No filtering, imported assets or fonts are used.

For a single native-size proof and a 100% crop, run
`SCENE=1 PREVIEW=1 CROP_X=424 CROP_Y=208 src/pixel-rain/build.sh <outdir>`.
Crop centres are in grid coordinates. Omit `PREVIEW` for a single full-size PNG.

| File | Role |
| --- | --- |
| `build.sh` | Read the stock colours, compile, lock the CPU queue and assemble the sheet |
| `render.cpp` | Mix the secondary inks, time the drawing and write exact pixel blocks |
| `pixels.h` | Drawing primitives, palette indices and deterministic number sequence |
| `skyline.h` | Cloud banks, atmospheric layers and building façades |
| `tide.h` | Reflections, wave facets and glints for both waterfronts |
| `street.h` | Rain Market, a lantern-lit shopping street |
| `roofs.h` | High Wires, laundry between moonlit water towers |
| `rail.h` | Night Express, a commuter train on an iron bridge |
| `port.h` | Still Tide, moorings and cargo cranes |
| `alley.h` | Fire Escape, a cat watching a moth in the steam |
| `window.h` | Lamplight, a writing desk overlooking the city |
