<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Wall of Fire

A firewall becomes a burning wall across a city of data towers. Allowed traffic follows cyan and green lanes through gate 443. Rejected traffic lights up the fire with violet shock waves.

| Wallpaper | Scene |
| --- | --- |
| `1-wall.png` | A wet avenue leads to the open gate. Through it, a beacon marks the protected city. |
| `2-dropped.png` | A train of packets breaks up above port 23. Two fronts of hot gas carry the impact across the fire. |
| `3-allowed.png` | Seen from the safe side, four lanes converge in the opening and sweep past the viewer. |
| `4-rules.png` | An illuminated rule board overlooks the gate. A cable of light connects the matching row to the portal. |
| `5-scan.png` | A scanner high above the roofs fans out across eight ports. Another pulse is still in flight. |
| `6-inside.png` | Curving lanes bring the traffic home to an orbital relay above a green city. The fire lights the underside of distant clouds. |

## Build

Run `./build.sh backgrounds` to make all six 3840 × 2160 PNGs and a 1920 × 720 contact sheet in `backgrounds`. Each scene has a fixed seed and uses 34 samples per pixel by default. The build needs Bash, a C++17 compiler named `g++` with OpenMP, libpng, awk and flock. ImageMagick 7 supplies `magick` for the optional sheet.

```sh
# Single full-size image
SCENE=3 ./build.sh backgrounds

# Quick proof in proofs/preview3.png
SCENE=3 WIDTH=960 SPP=8 ./build.sh proofs

# Crop in full-resolution coordinates, ordered x,y,width,height
SCENE=3 CROP=1300,200,920,620 ./build.sh proofs

# Palette and CPU settings
PALETTE=./colors.toml RENDER_THREADS=4 ./build.sh backgrounds
```

Set `PALETTE` to an absolute path or a path relative to this source directory. It defaults to `/usr/share/omarchy/themes/ristretto/colors.toml`. The script uses six threads by default and runs each compile, render and montage at low priority under a file lock. Set `OMARCHY_RENDER_LOCK` to the same absolute path in each build to share a machine. Otherwise the lock lives in the output directory.

## Light and colour

The script reads the stock Ristretto colours without changing them and converts sRGB to linear light. Products of the palette colours deepen the red, orange and yellow fire. Bright yellow and foreground provide the hottest highlights. Green and cyan light the gate and the inner city. Magenta supplies the cool lavender in the other city and its traffic. All geometry, surfaces, skies and letterforms come from this source tree.

* `engine.h` traces rays through a bounding volume hierarchy, samples lights and shadows, and traces a reflection bounce. It integrates haze, filters illumination using the surface geometry, and adds bloom before tone mapping.
* `kit.h` defines the sky and construction helpers. `mats.h` shades the masonry, panels, pipes, grilles and vents. `pass.h` builds a rounded stroke alphabet and measures the distance from the viewing ray's hit point to the lettering.
* `city.h` builds towers, burners, the gate and the avenue. Three layers of flame sit at different depths, with warped noise fields for the folds, glowing filaments and smoke. The same layers contribute to reflected rays.
* `impacts.h` shades pressure fronts disturbed by rising heat and builds curved sprays of fragments. The six C++ files set the cameras, arrange the buildings and lights, and define scene-specific details such as the rule display and the relay beacon.
