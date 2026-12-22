<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Rolling Release

In this harbour updates arrive with every tide. Follow the glass cargo from its mountain springs to the quay and back out to sea.

| Wallpaper | Scene |
| --- | --- |
| `1-rolling-release.png` | A wave of packages curls over the port at sunset. |
| `2-upstream.png` | Luminous springs join in a mountain gorge below two rope bridges. |
| `3-sync.png` | Two whirlpools turn in opposite directions around the lighthouse island. |
| `4-unpack.png` | A crate opens on the quay and a garden of clockwork flowers rises out of it. |
| `5-bleeding-edge.png` | A ship under full sail follows the brink of the falls. |
| `6-up-to-date.png` | A small fleet comes home to a taller city in the morning light. |

## Building the pictures

The renderer uses Bash, awk, flock, g++ with C++17 and OpenMP, and the libpng development files. Install ImageMagick with the `magick` command for the contact sheet.

```sh
./build.sh out
SCENE=3 ./build.sh out
SCENE=2 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=1 CROP=10,1660,700,500 ./build.sh proofs
```

The first command makes all six 3840 × 2160 PNGs and a 1920 × 720 JPEG contact sheet. The second renders Sync alone. A smaller width or a crop writes `previewN.png`, where N is the picture number. Crops use pixel coordinates from the top left. Light outside the crop can affect bloom in a full render.

| Variable | Default and use |
| --- | --- |
| `SCENE` | All six. Set to 1 through 6 for one picture. |
| `WIDTH` | 3840 pixels. Height follows the 16∶9 ratio. |
| `SPP` | 32 samples per pixel. |
| `CROP` | The whole picture. Set to `x,y,width,height` to render a detail. |
| `COMPILE_ONLY` | 0. Set to 1 to check compilation without rendering. |
| `PALETTE` | `/usr/share/omarchy/themes/everforest/colors.toml`. Supply a copy of that file on other systems. |
| `RENDER_THREADS` | 6. |
| `OMARCHY_RENDER_LOCK` | `cpu.lock` under the output directory. Set a shared path to serialize builds on one machine. |

## Light and water

The build converts the Everforest colours to linear light in a temporary header. Blue, cyan and green light the cold currents. Red, orange and yellow supply the warm tide, low sun and lamps. All six scenes use the same exposure pipeline, with a separate camera and lighting setup for each scene.

Each C++ file describes one picture. The shared headers in `tide/` combine two techniques.

- `engine.h` traces rays through a hierarchy of solid shapes, resolves subpixel samples and filters the bright parts of the image over multiple scales. The harbour in `port.h` is built in world coordinates so the water can reflect the underside of a ferry or bridge.
- `light.h` accumulates radiance on a fine grid in the camera plane. A thread of light deposits energy along its length, so even the thinnest strands survive reduction. `packages.h` projects each glass crate onto the grid and shades its faces, rails and fasteners. The currents place these crates on a folding sheet, down rapids, along spirals, over a waterfall or in the wakes of boats.

Unpack traces the garden, brasswork and wet quay in three dimensions. The far bank supplies the lights seen behind them and in the reflections.
