# Sundown Drive

In the first picture the sun is still high enough to light a path between the mountains. By the last, the road
climbs into a sky with two moons. Sundown Drive is a set of six evening landscapes in the navy, orange and teal of
Omarchy's Retro '82 theme.

| Wallpaper | What it shows |
|---|---|
| `1-neon-grid-valley` | A blue grid stretches between dark peaks to a striped sun. |
| `2-sunset-sea` | Palm trees lean over the sea beside a long reflection of the sun. |
| `3-chrome-mountains` | Peaks of polished metal catch the last light on their slopes. |
| `4-night-highway` | Red and white light trails wind through the desert at dusk. |
| `5-city-on-the-horizon` | A suspension bridge leads across the water to a city at dusk. |
| `6-road-into-the-stars` | An empty road climbs towards two crescent moons under an aurora. |

## Install

```sh
./install sundown-drive
omarchy theme set sundown-drive
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-wartybrown`.

The desktop uses the stock colours. For contrast against navy, `green` and `bright_green` both use the lighter teal
from Retro '82's `blue` slot. The landscapes use the original palette directly.

## How the wallpapers are made

The C++ renderer traces 32 rays per pixel. It follows the reflection of the sky in the sea and in the mirrored
faces of the mountains. For the highway it adds up the light of the cars as they travel round the bends, like a
camera with its shutter held open.

[`src/sundown-drive/build.sh`](../../src/sundown-drive/build.sh) reads the colours from
`/usr/share/omarchy/themes/retro-82/colors.toml`. The [source notes](../../src/sundown-drive/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build sundown-drive
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/sundown-drive/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Sundown Drive screensaver](../../docs/images/screensavers/sundown-drive.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws `1-neon-grid-valley` in braille characters using the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Retro '82 theme. The files `neovim.lua`,
`vscode.json` and `icons.theme` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
