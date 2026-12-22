<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Mirror

Six views of an archive and its distant twin. Jade Horse supplies the colours for the buildings, sky, water and emitted light. The renderer converts the palette to linear light before mixing the two districts.

From this directory, run `./build.sh out` with Bash, awk, flock, GNU coreutils, g++ with C++17 and OpenMP, and the libpng development files. The full build writes six 3840 × 2160 PNGs. If ImageMagick 7 is available it also makes a 1920 × 720 contact sheet, `sheet.jpg`.

| File | Samples per pixel | Scene |
| --- | ---: | --- |
| `1-mirror.png` | 40 | Two harbour cities share a strip of sky. A folded lens pairs their reflections, bridges and ferries. |
| `2-sync.png` | 32 | A spiral gallery winds up the inside of the archive. Two lifts exchange their cargo above the camera. |
| `3-delta.png` | 32 | A single drainage map supplies both river mouths. Only three new routes cross the strait. |
| `4-fetch.png` | 32 | A glass freight train crosses the clouds between mountain stations. |
| `5-checksum.png` | 32 | A pair of faceted crystals passes light to a single set of rings on the observatory floor. |
| `6-restore.png` | 32 | At sunrise an incoming stream of light rebuilds the bays of a waterfront tower. |

## Examples

```sh
SCENE=2 WIDTH=960 SPP=6 ./build.sh proofs
SCENE=5 CROP=1810,556,800,620 ./build.sh proofs
PALETTE=./colors.toml RENDER_THREADS=4 ./build.sh out
COMPILE_ONLY=1 ./build.sh checks
```

| Variable | Behaviour |
| --- | --- |
| `PALETTE` | An Omarchy colours file. Defaults to `/usr/share/omarchy/themes/jade-horse/colors.toml`. |
| `SCENE` | A single number from 1 to 6. Leave unset to build the series. |
| `WIDTH` | Full frame width in pixels. Height follows 16∶9. |
| `SPP` | Optional override for the sample count. |
| `CROP` | Left, top, width and height in pixels of the full frame, separated by commas. |
| `RENDER_THREADS` | Thread limit for OpenMP and ImageMagick. Defaults to six. |
| `OMARCHY_RENDER_LOCK` | Path to the advisory lock for compilation, rendering and montage. Defaults to `cpu.lock` in the output directory. |
| `COMPILE_ONLY` | Set to 1 to compile the selected scenes without rendering. |

A crop or a width other than 3840 writes `preview1.png` through `preview6.png` for the scenes selected. Leave extra room around a test crop for the glow filter. For an exact detail, take the crop from the full image.

## Source

Each scene is a separate translation unit. The build converts the palette into a temporary header and compiles each scene in turn. The shared CPU renderer in `engine.h` handles intersection, lighting, reflections, atmosphere, filtering, bloom and PNG output. `kit.h` and `mats.h` provide modelling and surface functions. `radiance.h` traces continuous light trails onto a floating-point image. All geometry, surface patterns and light are built from the source and palette.
