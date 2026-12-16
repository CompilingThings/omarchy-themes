# Wall of Fire

A firewall is the part of a computer that decides which network traffic may come in. Here it burns right
across a city. Look down the wet avenue and you can see the green lights of the other side through a single
open gate. Its number is **443**, the port (numbered door) for secure web pages.

| Wallpaper | What the word means | What happens in the city |
|---|---|---|
| `1-wall` | The **wall** separates the network outside from the one it protects. | Violet lights burst against the flames above the rooftops. Gate 443 stays open. |
| `2-dropped` | **Dropped** means the firewall throws away a packet of data without replying. | A streak of light breaks into sparks above door 23. |
| `3-allowed` | **Allowed** means the traffic can pass. | Seen from the far side, four lanes of light rush through gate 443 and fan out over the water. |
| `4-rules` | **Rules** tell the firewall what to let through and what to drop. The first match on this board wins. | Follow the green line from the top rule to the gate it opens. |
| `5-scan` | A port **scan** knocks on every numbered door in turn to see which ones open. | A tower sends a fan of light across the roofs. Each flash marks a knock. |
| `6-inside` | **Inside** is the protected side of the wall. | The green lanes wind towards a sphere high above the city. Only the clouds still catch the firelight. |

## Install

```sh
./install wall-of-fire
omarchy theme set wall-of-fire
```

Use `omarchy theme bg next` to move through the six pictures. The focused window border fades from the
coral of the flames to the cyan of the gate.

## How the wallpapers are made

A C++ program builds the towers, gates and streets and draws the lettering on the signs. It puts three
layers of fire at different distances, twisting each one into folds of flame and smoke. When a packet hits
the wall, the heat bends the ripples spreading out from the impact. The program traces light through the
haze and back off the wet street, taking 34 samples for each pixel.

[`src/wall-of-fire/build.sh`](../../src/wall-of-fire/build.sh) reads the colours from
`/usr/share/omarchy/themes/ristretto/colors.toml`. The [source notes](../../src/wall-of-fire/README.md)
list the tools and explain how to draw a single picture. To rebuild the theme from the repository root, run

```sh
src/build wall-of-fire
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/wall-of-fire/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![Gate 443 between the flames](../../docs/images/screensavers/wall-of-fire.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the gate from `3-allowed` in braille characters in the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette and `Yaru-yellow` icons come from [Omarchy](https://github.com/omacom/omarchy)'s Ristretto theme.
All its colours passed the repository's contrast checks, so the palette is unchanged. Ristretto ships without
editor presets. As in [Filament](../filament/README.md), `neovim.lua` and `vscode.json` come unchanged from
Omarchy's Gruvbox theme (MIT, copyright David Heinemeier Hansson).

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver
under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#wall-of-fire) for each
picture's source.
