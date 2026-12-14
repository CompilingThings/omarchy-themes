# LabZero

LabZero is my lab. In this theme, a robot rabbit in a cream lab coat checks the datasets.
Follow the scientist along the blue trace across the circuit board. The hole at the end is a via,
a passage between layers of the board. In these six pictures it leads to an underground archive.

| Wallpaper | What it shows |
|---|---|
| `1-chase` | The rabbit races along a glowing trace, coat tails flying. |
| `2-rabbit-hole` | Seen from above, the rabbit dives through the copper rim of the via. |
| `3-down-the-hole` | Rows of data spiral past as the rabbit holds on to a clipboard. |
| `4-warren` | The rabbit stands on glass plate C-20 and checks a dataset on a tablet. |
| `5-lab` | At the workbench, the rabbit types a command to verify the same records. |
| `6-from-zero` | The rabbit stands on a ring of light, hands in pockets, watching the stars climb above the lake. |

## Install

```sh
./install labzero
omarchy theme set labzero
```

Use `omarchy theme bg next` to follow the rabbit to the next scene.

## Colours

The [LabZero palette](../../src/labzero/palette.py) starts with four colours from the lab's website.
The terminal uses cream text (`#f2efe8`) on near black (`#0b0d10`). The blue of the traces (`#8fd3ff`) lights
the active window border, and the pink inside the rabbit's ears (`#e4b1ad`) doubles as bright red.
The icons are Yaru-blue.

## How the wallpapers are made

The same 3D robot appears in all six scenes. A C++ program cuts it from hard, chamfered panels over a
graphite frame with separate hinges and pistons, poses it, and traces the light of each scene onto it.
The renderer averages 36 to 64 samples per pixel in linear light.

The [source notes](../../src/labzero/README.md) list the tools for drawing the scenes. The
[wallpaper build](../../src/README.md#what-they-need) also needs Python with Pillow and Nimbus Sans.
From the repository root, run

```sh
src/build labzero
```

[`src/labzero/build.sh`](../../src/labzero/build.sh) draws missing PNGs in `~/.cache/omarchy-themes/labzero/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json) and saves
six 3840 × 2160 JPEGs in `backgrounds/`. A smaller copy of The Chase becomes `preview.png`.

## Screensaver

![The rabbit at the terminal in braille](../../docs/images/screensavers/labzero.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the rabbit and terminal from `5-lab` in braille using the
theme colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The pictures and palette are original to this theme. No LabZero logo artwork is used.
Only the two editor presets, `neovim.lua` and `vscode.json`, come from [Omarchy](https://github.com/omacom/omarchy)'s
Nord theme, unchanged (MIT, copyright David Heinemeier Hansson). CompilingThings shares the code under the
[MIT licence](../../LICENSE) and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#labzero) for each picture's source.
