<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Segfault

A memory access goes out of bounds. Six views of a land of black lacquer and molten gold show the fault, the order it broke and the repair left behind.

| File | View |
| --- | --- |
| `1-segfault.png` | Two spans snap above a fault. A block marked `0x0` tumbles into the light. |
| `2-address.png` | A low moon and a single active cell shine on the wet avenue. |
| `3-pointer.png` | A silver compass needle hangs over an empty address. |
| `4-overflow.png` | The last plates of a stack pitch forward above the cloud deck. |
| `5-core-dump.png` | The housing of a cube opens to reveal three suspended circuit layers. |
| `6-recover.png` | The first lamps come on beside a branching gold repair at dawn. |

## Build

Use Bash, g++ with C++17 and OpenMP, libpng development files, awk and flock. The optional contact sheet uses ImageMagick's `magick` command.

```sh
./build.sh out
SCENE=3 ./build.sh out
SCENE=2 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=1 CROP=1100,1400,780,650 ./build.sh proofs
```

The full build produces six 3840 × 2160 PNGs and a 1920 × 720 `sheet.jpg`. A smaller width or a crop writes `previewN.png` for scene N. A crop samples the original camera at the chosen resolution. Bloom near the crop boundary can differ from the full render because sources outside the crop are absent.

| Setting | Default and use |
| --- | --- |
| `SCENE` | All six. Choose 1 through 6 to render a single picture. |
| `WIDTH` | 3840 pixels. Height is nine sixteenths of the width, rounded down. |
| `SPP` | 36 samples per pixel for Address and 32 for the other pictures. |
| `CROP` | Full frame. Supply `x,y,width,height` in pixels from the upper left. |
| `RENDER_THREADS` | 6 CPU threads. |
| `OMARCHY_RENDER_LOCK` | A file named `cpu.lock` in the output directory. Use the same path for builds that share a machine. |
| `PALETTE` | `/usr/share/omarchy/themes/matte-black/colors.toml`. Set this to a copy of Matte Black's colour file on other systems. |
| `COMPILE_ONLY` | Set to 1 to check the selected sources without drawing. |

## Light and materials

The build converts the palette from sRGB to linear light in a temporary C++ header. The near-blacks form the lacquer, the pale greys take on a cold blue cast in moonlight and the accent, red and bright green entries supply the range from dark copper to hot gold.

Each scene sets its own camera, geometry, surface shading and atmosphere. The shared CPU ray tracer in `fault/engine.h` builds a bounding volume hierarchy, traces shadows and ambient occlusion, then filters incident light using depth and surface normals. A multiscale bloom pass precedes tone mapping and conversion back to sRGB.

In Address a second ray follows the reflection in the paving. Pointer uses triangular facets for its hand. Each plate in Overflow has a local frame so the fittings turn with the plate as the tower bends. Core Dump arranges the cases, boards and locating pins in one coordinate system. Recover subdivides the paths of the old fractures, indexes the segments by position and evaluates the gold inlay across the rebuilt blocks.
