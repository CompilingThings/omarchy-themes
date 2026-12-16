<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Fork

A running program forks and two processes carry on side by side. In these six night landscapes a river of light does the same thing. Each picture is rendered on the CPU from the C++ source here and a colour palette.

| Wallpaper | View |
| --- | --- |
| `1-fork.png` | A pale river splits seven times. Each daughter channel takes a smaller interval of the spectrum until 128 tributaries reach out across the plain. |
| `2-split.png` | Just above the rapids, the flow parts around a wooded point. One arm turns cyan and the other pink. |
| `3-child.png` | Two rivers seen from overhead. The second repeats the first river's bends and islands a step behind. |
| `4-zombie.png` | In the middle of the valley a whole branch has gone dark. Its bed and a few dim red pools remain. |
| `5-wait.png` | Thirty-six headwaters merge into nine streams and spill into a single swirling pool. |
| `6-bomb.png` | The river doubles nine times, spreading 512 fine channels across the plain. |

## Build

Use Bash, a C++17 compiler (`g++`) with OpenMP, libpng development files, awk and flock. Install ImageMagick with the `magick` command to make the contact sheet.

```sh
./build.sh out
SCENE=3 ./build.sh out
SCENE=2 WIDTH=960 SPP=6 ./build.sh proofs
SCENE=2 CROP=1200,400,800,600 ./build.sh proofs
```

The first command makes all six 3840 × 2160 PNGs and a 1920 × 720 JPEG sheet. The second builds just Child. A smaller width or a crop writes `previewN.png` for scene N. Crops take x, y, width and height in pixels measured from the upper left. The crop includes just the light sources in its frame for the bloom pass, so a crop from the finished wallpaper can differ around its edges.

| Setting | Default |
| --- | --- |
| `SCENE` | All six, or set a number from 1 through 6 |
| `WIDTH` | 3840, at 16∶9 |
| `SPP` | 32 samples per pixel for Split and Bomb, 24 for the other four |
| `CROP` | Full image |
| `RENDER_THREADS` | 6 |
| `OMARCHY_RENDER_LOCK` | `cpu.lock` in the output directory |
| `PALETTE` | `/usr/share/omarchy/themes/tokyo-night/colors.toml` |

Set the same lock file for builds that share a machine. Compilation, rendering and sheet assembly each take the lock. Small proofs use a coarser terrain map, so the finest ridges, trees and spray change slightly with resolution.

## Colour and light

The stock Tokyo Night palette stays unchanged. The build script converts the hexadecimal colours to linear light in a temporary header. The river moves from bright cyan through blue, magenta and red to bright yellow, which is orange in this palette. Foreground and bright blue supply the pale parent river. Bright foreground tints the crests of waves. Higher radiance, scattered light and bloom give the water its glow.

## Renderer

Each scene file sets a camera, a network of streams and local terrain controls. In `river.h`, a spatial index collects the stream segments near each terrain sample. The renderer cuts channels into the relief and records flow coordinates, water level, dye, spray and light arriving from the streams. A common water level keeps junctions continuous, with a radial slope for Wait and displaced waves for Split.

The map follows the perspective of the view except in Child, which uses an even grid. In Wait the river network grows outwards within ordered angular sectors. Its water runs down the resulting valleys towards the centre. In Bomb every split reserves space for both children and the channels narrow with the space available.

`engine.h` traces the height field and the solid geometry, integrates light through the mist, filters indirect lighting and applies bloom and a filmic response. `kit.h` draws the sky, `props.h` builds firs and boulders, `mats.h` shades their surfaces and `pass.h` connects them to the renderer.
