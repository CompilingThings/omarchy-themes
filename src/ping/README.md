<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Ping

Six views of a network on an ocean planet. A green pulse asks whether a station is there. The answer comes back in blue.

| File | Scene |
| --- | --- |
| `1-ping.png` | From orbit, a pulse from a split spire overtakes a field of smaller replies. |
| `2-echo.png` | A circular aerial lights up over a port as its first blue wave breaks across the incoming green one. |
| `3-hops.png` | The count falls from 64 to 63 to 62 as the signal leaps between the relays. |
| `4-flood.png` | A fortress stands in the trough between colliding signals during a lightning storm. |
| `5-timeout.png` | Under a crescent moon the last wave reaches a broken dish. The station stays dark. |
| `6-localhost.png` | Sunrise finds a station in a sheltered crater. The waves only travel as far as the shore. |

## Build

Use Bash, GCC with C++17 and OpenMP, libpng development files, awk and flock. ImageMagick with the `magick` command is optional for the contact sheet.

```sh
./build.sh out
SCENE=3 ./build.sh out
SCENE=2 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=5 CROP=2180,420,920,940 ./build.sh proofs
COMPILE_ONLY=1 ./build.sh checks
```

The first command renders all six PNGs at 3840 × 2160 and builds `sheet.jpg` at 1920 × 720 when ImageMagick is available. The second renders Hops alone. A different width or a crop writes `previewN.png` for scene N. A crop includes only the light sources inside its rectangle in the bloom pass, so the glow near the borders can differ slightly from the full picture.

| Setting | Meaning and default |
| --- | --- |
| `SCENE` | Choose 1 through 6. Leave unset for the whole set. |
| `WIDTH` | Frame width in pixels, 3840 at 16∶9. |
| `SPP` | Samples per pixel, 32. |
| `CROP` | Optional x,y,width,height in pixels from the top left of the requested frame. |
| `PALETTE` | The stock Hackerman file at `/usr/share/omarchy/themes/hackerman/colors.toml`. Set this to a copy on systems without Omarchy. |
| `RENDER_THREADS` | Thread limit for OpenMP and ImageMagick, 6. |
| `OMARCHY_RENDER_LOCK` | Shared lock for compilation, rendering and sheet assembly. Defaults to `cpu.lock` in the output directory. |
| `COMPILE_ONLY` | Set to 1 to check compilation and linking without rendering. |

## Rendering

The build script converts the palette from sRGB to linear light in a temporary header. The scene files use mixtures and channel weights to separate the green and cyan signals, tint the sky violet and warm the sunrise. All geometry, lettering, skies and surfaces are generated in the renderer.

`ping_engine.h` builds a bounding volume hierarchy for the solid geometry, traces subpixel rays, then applies multiscale bloom, tone mapping and a gentle falloff at the top of the frame. `ping_common.h` supplies the shared colours, circular fittings and light scattering.

Ping traces a curved sea with a displaced surface around the wave fronts. Echo and Timeout share a near-shore height field and reflection model in `strand.h`. The missing sectors of the Timeout dish are cut from a paraboloid. Hops combines a line of relay stations with bundles of airborne paths. Flood bends the water horizontally as it rises to form overhanging breakers. Localhost traces the surrounding crater and reverses the wave profile for returning rings.
