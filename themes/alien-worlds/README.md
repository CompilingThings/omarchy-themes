# Alien Worlds

Two rings cross in the sky above the dunes. A few worlds away, a sandstone arch frames one of two suns.
These six imaginary landscapes share the colours of Omarchy's Ethereal theme, with peach text on midnight
blue and a window border that fades from periwinkle to mauve.

| Wallpaper | What it shows |
|---|---|
| `1-ringed-giant` | Two sets of rings cross above wind-rippled dunes. |
| `2-ice-canyon` | A frozen river winds between walls of blue ice. |
| `3-crystal-field` | Two moons hang above spires of quartz. |
| `4-two-sun-desert` | A sandstone arch frames the paler of two suns. |
| `5-mushroom-forest` | Giant mushrooms light the banks of a winding stream. |
| `6-ocean-world` | Moonlight catches the waves between dark sea stacks. |

## Install

```sh
./install alien-worlds
omarchy theme set alien-worlds
```

Use `omarchy theme bg next` to visit the next world. The icons are `Yaru-purple`.

## How the wallpapers are made

A C program draws each landscape from scratch. It casts the shadows of moons across the giant's cloud bands,
follows light through facets of quartz and combines waves of different lengths to make the ocean swell.
Each pixel averages 32 samples to keep narrow rings, icicles and mushroom gills sharp.

[`src/alien-worlds/build.sh`](../../src/alien-worlds/build.sh) reads the palette from
`/usr/share/omarchy/themes/ethereal/colors.toml`. The [source notes](../../src/alien-worlds/README.md)
list the tools and describe each scene. The [wallpaper build](../../src/README.md#what-they-need) also
needs Python with Pillow and the Nimbus Sans fonts. From the repository root, run

```sh
src/build alien-worlds
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/alien-worlds/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. A smaller copy of Ringed Giant becomes `preview.png`.

## Screensaver

![The ringed giant and its crossing rings in braille](../../docs/images/screensavers/alien-worlds.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the planet and its rings from `1-ringed-giant` in braille
characters using the theme's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Ethereal theme. Ethereal ships without
editor presets, so `neovim.lua` and `vscode.json` come unchanged from Omarchy's Tokyo Night theme
(MIT, copyright David Heinemeier Hansson). CompilingThings shares the code under the [MIT licence](../../LICENSE)
and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#alien-worlds) for each picture's source.
