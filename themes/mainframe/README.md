# Mainframe

Seen from the height of a pin, the tracks on a circuit board look like roads into a city. Mainframe moves between
those two scales, from the streets of a glowing skyline to the pins of a chip. The bar, terminal and menus use
Omarchy's Hackerman colours. The window border runs from green to cyan.

| Wallpaper | What it shows |
|---|---|
| `1-data-city` | Two rings of light hang above a green tower in the mist. |
| `2-circuit-valley` | Glowing tracks on a circuit board lead to the pins of a chip. |
| `3-server-hall` | Shafts of light cross the aisle between two rows of server racks. |
| `4-orbital-network` | Arcs link bright points on a globe floating above a projector. |
| `5-data-tunnel` | Streaks of green light follow the bend in a dark tunnel. |
| `6-terminal-monolith` | A lone figure stands at the foot of a pillar lit with green lines. |

## Install

```sh
./install mainframe
omarchy theme set mainframe
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-prussiangreen`.

## How the wallpapers are made

Each scene has its own C header. The globe starts with coastlines plotted by hand, then the program projects the
lines and the links between sites onto a sphere. For the server hall it draws a second view for the reflection in
the floor. The renderer averages 32 samples per pixel and spreads a little light around the brightest parts.

[`src/mainframe/build.sh`](../../src/mainframe/build.sh) reads the colours from
`/usr/share/omarchy/themes/hackerman/colors.toml`. The [source notes](../../src/mainframe/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build mainframe
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/mainframe/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Mainframe screensaver](../../docs/images/screensavers/mainframe.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws `4-orbital-network` in braille characters using the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Hackerman theme. The files `neovim.lua` and
`vscode.json` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
