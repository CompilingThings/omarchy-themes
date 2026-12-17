<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Daemon

Six wallpapers for the Omarchy Ethereal palette. While the harbour sleeps, creatures woven from points of light keep the city running.

| Scene | Output | Night watch | Samples per pixel |
| --- | --- | --- | ---: |
| 1 | `1-daemon.png` | A whale lights the harbour beacon. | 40 |
| 2 | `2-listen.png` | A long-eared owl watches a boat approach the gate. | 32 |
| 3 | `3-cron.png` | A crane lights the canal lamps on the hour. | 40 |
| 4 | `4-log.png` | A tortoise records the night in the rings of its shell. | 32 |
| 5 | `5-spawn.png` | A manta sends smaller rays down to the rooftops. | 32 |
| 6 | `6-idle.png` | A sleeping fox shelters the observatory until dawn. | 32 |

## Rebuild

The build uses Bash, awk, flock, g++ with C++17 and OpenMP, and libpng development files. With ImageMagick 7 installed, the full build also produces a 1920 × 720 contact sheet named `sheet.jpg`.

```sh
./build.sh out
SCENE=3 WIDTH=960 SPP=8 ./build.sh proofs
SCENE=3 CROP=2048,450,900,800 ./build.sh proofs
PALETTE=/path/to/ethereal/colors.toml RENDER_THREADS=12 ./build.sh out
```

The default palette is `/usr/share/omarchy/themes/ethereal/colors.toml`. The build reads its sRGB colours once and converts them to linear light. The pictures require no other assets.

The default frame is 3840 × 2160. `WIDTH` sets the full width at a 16∶9 aspect ratio. `CROP` takes x, y, width and height in full-frame pixels measured from the upper left. Crops and non-default widths write `previewN.png`, where N is the scene number. Leave a margin around a crop for the bloom and reflection filters. `SPP` overrides the sample count for all selected scenes.

Each build runs with six threads by default. Set `RENDER_THREADS` for a different limit. `OMARCHY_RENDER_LOCK` can point to a shared lock file. The default is `cpu.lock` in the output directory.

## Drawing the harbour

Each scene has its own C++ entry point. The camera in `engine.h` traces the buildings, lamps, shadows, water and fog. The harbour uses a bounding volume hierarchy and a spatial grid of lights. A second ray traces reflections, including the light travelling over the waves.

The animals start as curves in a 960 × 540 viewfinder. `nocturne.h` draws fine threads into a higher-resolution radiance map. `lanterns.h` sweeps bundles of these threads between paired curves and scatters pulses along them. The map can sit in the sky, cross the water at a particular depth or overlap a hill in separate layers. The renderer filters the lighting and spreads the brightest highlights across several scales before mapping the result to an eight-bit RGB PNG.
