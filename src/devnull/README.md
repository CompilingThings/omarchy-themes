<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Devnull

In this machine city, every stream sent to `/dev/null` has somewhere to go.

| Wallpaper | View |
| --- | --- |
| `1-devnull.png` | Packets rise from rooftops into a tilted disc of fire. |
| `2-redirect.png` | A valve turns the current under a gantry and into a dark pipe. |
| `3-silence.png` | One screen in a flooded hall sends its last line of light through the roof. |
| `4-horizon.png` | A train follows the rim of the disc. The leading wagons unravel into filaments. |
| `5-discard.png` | At dusk, cranes load conveyor bridges and freight rises over the bay. |
| `6-void.png` | Seen from the other end of the journey, the city curves into a ring. |

## Rendering

The build uses Bash, awk, flock, a C++17 compiler with OpenMP (`g++`) and the libpng development files. ImageMagick 7 adds the contact sheet.

```sh
./build.sh out
SCENE=2 ./build.sh out
SCENE=3 WIDTH=960 SPP=6 ./build.sh proofs
SCENE=4 CROP=640,480,960,540 ./build.sh proofs
```

The first command makes six 3840 × 2160 PNGs and a 1920 × 720 JPEG contact sheet. The second renders Redirect alone. A smaller width or a crop writes `previewN.png` for scene N. Bloom gathers light from within the rendered area, so it can differ near the edges of a crop.

| Setting | Default and use |
| --- | --- |
| `SCENE` | All six. Set to 1 through 6 to render one picture. |
| `WIDTH` | 3840 pixels. Height follows a 16∶9 frame. |
| `SPP` | 32 samples per pixel for Redirect, 36 for Silence and 40 for the other scenes. |
| `CROP` | Full frame. Give x, y, width and height in pixels from the upper left. |
| `RENDER_THREADS` | 6 |
| `OMARCHY_RENDER_LOCK` | `cpu.lock` in the output directory. Use the same path for builds that share a machine. |
| `PALETTE` | `/usr/share/omarchy/themes/starship/colors.toml`. Set this to a copy of the Starship palette when building elsewhere. |

## Light and geometry

The build converts the palette to linear RGB in a temporary header. The skies use successive blue filters for depth, with red, magenta and orange in the dust. Hot strands turn towards yellow. The same colours supply the paint, reflections and lamps throughout the city.

Each scene constructs its own camera and geometry. The CPU renderer in `engine.h` traces the solids through a bounding volume hierarchy, samples their illumination, and follows a reflection at water level. It filters the surface and fog lighting separately before bloom, tone mapping and conversion to sRGB. The smallest strands deposit their light in a separate high resolution image with the tools in `strokes.h`.

* In Devnull, `orbit.h` integrates light paths in the plane through the observer, ray and black hole to find their crossings of the disc. `flow.h` brings packets up from the machinery in `machines.h` and `relay.h`.
* Redirect builds the diversion wheel, gantry and pipes around the curved channel. Silence traces the gallery and its reflection, including the shafts of light under the opening.
* Horizon spaces the wagons of `freight.h` by distance along a spline. Both the train and the separating strands follow this track.
* Discard combines a distant sky in `ebb.h` with solid cargo, harbour equipment and ships. Wave normals break up their reflections.
* Void projects the districts in `annulus.h` through an inclined elliptical field of view. The towers face inwards and bands of light follow the distorted skyline.
