<!-- SPDX-FileCopyrightText: 2026 CompilingThings -->
<!-- SPDX-License-Identifier: MIT -->

# Root

A filesystem grows out of a lake. Its trunk bears the slash that names the root directory on Linux.
The main branches carry the names of directories under it. Smaller folders hang from the tree like
rooms in a lantern village. Each seed holds the light of a file.

| Image | View |
| --- | --- |
| `1-tree.png` | The crown in a shaft of light, with a small boat on the lake for scale. |
| `2-slash.png` | The chisel cut in the trunk, strands of glowing sap and clusters of luminous fungi at the waterline. |
| `3-home.png` | Suspended rooms, a footbridge and an open library with a cat on the sill. |
| `4-dev.png` | A dark centre swallowing light for `null`, a phosphor terminal for `tty` and a stack of disk platters for `sda`. |
| `5-tmp.png` | Seeds drift off the branch. The last light escapes in rings across the water. |
| `6-mount.png` | A copper cuff binds a flowering tree named `sdb1` to the older wood of `mnt`. |

## Build

Run `./build.sh out` to render six 3840 × 2160 PNGs and a 1920 × 720 contact sheet.
The build uses Bash, awk, flock, a C++17 compiler (`g++`) with OpenMP, and the libpng development
files. The sheet uses ImageMagick 7. Without `magick` the build still makes the six PNGs.

```bash
SCENE=1 ./build.sh out
SCENE=3 WIDTH=960 SPP=6 ./build.sh proofs
SCENE=4 CROP=1500,920,1100,900 ./build.sh proofs
```

| Setting | Effect |
| --- | --- |
| `SCENE` | Select one image by number, 1 through 6. Leave unset to make the series. |
| `WIDTH` | Set the image width in pixels. Height follows the 16∶9 aspect ratio. |
| `SPP` | Samples per pixel. Each final uses 24 by default. |
| `CROP` | Render only `x,y,width,height` in pixels, measured from the top left at the selected resolution. |
| `RENDER_THREADS` | Set the OpenMP and ImageMagick thread limits. The default is 6. |
| `PALETTE` | Select the Gruvbox palette file. The default is `/usr/share/omarchy/themes/gruvbox/colors.toml`. |
| `OMARCHY_RENDER_LOCK` | Share one lock file between builds. The default is `cpu.lock` under the output directory. |

Crops and widths other than 3840 are saved as `previewN.png`. Bloom and the noise filter use neighbouring
pixels, so leave a margin around the area of interest when rendering a crop. A full-width build without
`SCENE` or `CROP` assembles `sheet.jpg` in two rows of three.

## How the pictures are made

The only external art input is the stock Gruvbox colour file. The build converts its sRGB values to
linear light in a temporary header. Amber comes from mixing yellow with orange. The colder reflected
light uses the palette's blue and cyan. The source palette stays unchanged.

* `engine.h` traces rays through a bounding volume hierarchy, samples the lamps and shaft of light,
  and filters surface illumination and fog separately. It applies bloom, a highlight roll-off and
  dithering before writing each PNG.
* `patch.h` and `wood.h` sweep fluted cross sections along curved stems. Each section carries its
  local frame forward so the grain follows the bend. The small outer twigs use tapered capsules.
* `bark.h` follows that grain with furrows, moss and luminous veins. At a junction, short radial rays
  find the trunk underneath so the same grain continues onto the roots and boughs. `glyphs.h`
  constructs the letters from strokes and arcs. Distances to the strokes control the dark bevel
  and the glow in each cut.
* `kit.h`, `mats.h` and `grove.h` supply the geometry helpers, materials, cavern, lake, mist,
  tree and placement of the hanging rooms, instruments and seeds.
* `homes.h`, `devices.h` and `graft.h` build the detailed subjects. Each of the six C++ scene files
  sets a camera and lights and selects which parts of the tree to show.
