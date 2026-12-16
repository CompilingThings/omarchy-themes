# Root

Find the little boat on the lake. From there you can see the whole Linux filesystem as a glowing
tree in a cavern. Every file and folder hangs from one top folder, called the **root**. Its name
is a single slash, `/`. You can see it cut into the trunk just above the water.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-tree` | The **tree** is the way folders branch into smaller folders and files. | Trace a line of glowing sap from the roots to the leaves. |
| `2-slash` | The **slash** at the start of `/home` tells you to start at the root. | The light in the cut spills down to the mushrooms at the waterline. |
| `3-home` | Under **`/home`**, each person has a folder for their own files. | A footbridge leads to a library. Look for the cat on the sill. |
| `4-dev` | **`/dev`** shows devices as files. `null` swallows everything you write to it, `tty` is a terminal and `sda` is a disk. | A black hole, a green screen and a stack of spinning disks hang from one branch. |
| `5-tmp` | **`/tmp`** holds temporary files. They can disappear when the computer restarts. | Seeds fall from the branch and leave rings of light on the lake. |
| `6-mount` | To **mount** a disk is to join its files to the tree. Here `sdb1`, the first partition of a second disk, joins at `/mnt`. | A copper band holds the new branch in place. Only that branch has pink blossoms. |

## Install

```sh
./install root
omarchy theme set root
```

Use `omarchy theme bg next` to move through the six views. The focused window border shades
from the blue-green of the lake to the gold of the sap.

## How the wallpapers are made

A C++ program builds the tree from curved pieces of wood. The grain follows each bend, even where a
branch joins the trunk. The program cuts letters into the bark, puts light inside the cuts and traces
the light through the mist and across the water.

[`src/root/build.sh`](../../src/root/build.sh) reads the colours from
`/usr/share/omarchy/themes/gruvbox/colors.toml`. The [source notes](../../src/root/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build root
```

The build draws missing PNGs in `~/.cache/omarchy-themes/root/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![The glowing tree from its crown down to the roots](../../docs/images/screensavers/root.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the tree from `1-tree` in braille dots in Gruvbox
colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette, `Yaru-olive` icons setting and Neovim and VS Code presets come from
[Omarchy](https://github.com/omacom/omarchy)'s Gruvbox theme (MIT, copyright David Heinemeier Hansson).
The stock colours passed all the contrast checks unchanged.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver
under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#root) for each picture's source.
