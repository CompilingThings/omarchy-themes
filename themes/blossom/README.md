# Blossom

High on a mountainside, stone terraces rise above a sea of cloud, and the blossom trees on them are in flower. Pools
spill from one terrace to the next, petals drift onto still water, and ridges stand out of the cloud in the first
light. Blossom is a light theme in the colours of Omarchy's Rose Pine theme, with soft violet ink on pale dawn paper
and a window border that shades from blossom pink to the blue of the pools.

| Wallpaper | What it shows |
|---|---|
| `1-spilling-pools` | Pools spill from terrace to terrace down a mountainside above the cloud. |
| `2-petal-fall` | An old tree sheds its petals over a still pool beside a stone cairn. |
| `3-mist-valley` | Stone ridges stand out of a sea of cloud in the first light. |
| `4-stone-stair` | A worn stone stair climbs between two pools under blossom boughs. |
| `5-first-sun` | A tree in flower stands on its rock against the rising sun. |
| `6-moon-pool` | A still pool holds the moon between two trees in flower. |

## Install

```sh
./install blossom
omarchy theme set blossom
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-magenta`.

## How the wallpapers are made

The C++ program stacks each terrace from slabs of bedded stone with rounded, chipped edges, then adds turf, grass,
small flowers, ferns and trailing plants. It grows windswept blossom trees from small five-petalled flowers, fills
each raised pool with still water that mirrors the scene, and splits each fall into chutes and strands where it
spills over a ledge. A sea of cloud lies below, with haze, sun shafts and drifting petals in the air. Each pixel
combines 32 samples to keep the petals, grass and falling water sharp.

[`src/blossom/build.sh`](../../src/blossom/build.sh) reads the colours from
`/usr/share/omarchy/themes/rose-pine/colors.toml`. The [source notes](../../src/blossom/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build blossom
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/blossom/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Blossom screensaver](../../docs/images/screensavers/blossom.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the tree on its rock from `5-first-sun` in braille characters
using the picture's colours. The tree stands dark against the sun in the picture, so the art is inverted: the
branches and the rock light up on black. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Rose Pine theme, the light variant that the
[Rosé Pine](https://rosepinetheme.com) project calls Dawn. The files `neovim.lua` and `vscode.json` come from that
theme unchanged (MIT, copyright David Heinemeier Hansson). The colours are Rosé Pine's (MIT, copyright Rosé Pine,
as its Neovim theme states).

On the pale background `#faf4ed`, the stock foreground measures 6.7:1 (it needs 7:1), seven other colours fall
below 4.5:1, and the dim foreground (`dark_foreground`) measures 2.7:1, where `omarchy agent look theme` asks for
3:1. Rose Pine has no darker shades of its own, so each takes the first darker shade at the same hue and
saturation that passes:

| Colour | Stock | Used | Contrast |
|---|---|---|---|
| foreground | `#575279` | `#534e74` | 7.1:1 |
| accent, blue | `#56949f` | `#467881` | 4.5:1 |
| red | `#b4637a` | `#ad546d` | 4.5:1 |
| yellow | `#ea9d34` | `#9f6310` | 4.5:1 |
| orange | `#cf8057` | `#ab5b31` | 4.5:1 |
| cyan | `#d7827e` | `#c4453f` | 4.5:1 |
| magenta | `#907aa9` | `#7f659c` | 4.5:1 |
| dim foreground | `#9893a5` | `#918b9f` | 3.0:1 |

The bright forms take the same shades, as they share the stock colours. Green `#286983` passes unchanged
(5.6:1). The wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#blossom) for each picture's source.
