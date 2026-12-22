# Tidewall

On a wild coast, tall stacks and arches of layered stone stand in the sea on a bright morning. Surf pours through a
great arch, a wave bursts on dark slabs, a tide pool lies still on the rock shelf, and by evening the stacks stand
dark against the last light. Tidewall is a light theme in the colours of Omarchy's Catppuccin Latte theme, with
slate-blue ink on pale morning paper and a window border that shades from the teal of the swell to the warm stone
of the stacks.

| Wallpaper | What it shows |
|---|---|
| `1-the-arch` | Surf pours through a great rock arch beside a tall sea stack. |
| `2-needle-stack` | A tall stack with a small tree on its top stands alone in the swell. |
| `3-surf-burst` | A wave bursts white on dark slabs and runs back off the ledges. |
| `4-tide-pool` | A still pool in the rock shelf mirrors the stack beyond it. |
| `5-cliff-top` | The view down from the cliff top, over sea pinks, to the stacks below. |
| `6-last-light` | The stacks stand dark against the setting sun across the wet sand. |

## Install

```sh
./install tidewall
omarchy theme set tidewall
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-blue`.

## How the wallpapers are made

The C++ program stacks each sea stack, arch, reef and cliff from slabs of bedded stone with rounded, chipped edges,
with a dark wet foot, weed and barnacles between the tides and lichen, grass and sea pinks higher up. The open sea is
a mesh of swell that bends round the rocks and breaks on them; every pixel of it works out its own slope to mirror
the coast and the sky, to let light through a wave face and to lay down foam, from solid white to torn lace. Bursts
of spray are drawn as bundles of fine streaks. Clouds, haze and the low sun finish each view. Each pixel combines 32
samples to keep the spray, grass and foam sharp.

[`src/tidewall/build.sh`](../../src/tidewall/build.sh) reads the colours from
`/usr/share/omarchy/themes/catppuccin-latte/colors.toml`. The [source notes](../../src/tidewall/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build tidewall
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/tidewall/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Tidewall screensaver](../../docs/images/screensavers/tidewall.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the great arch and the stack beside it from `1-the-arch` in
braille characters using the picture's colours. The rock stands darker than the bright sky and surf in the picture,
so the art is inverted: the stack and the arch light up on black, with the opening of the arch dark between them.
The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Catppuccin Latte theme. The files
`neovim.lua` and `vscode.json` come from that theme unchanged (MIT, copyright David Heinemeier Hansson). The colours
are [Catppuccin](https://catppuccin.com)'s Latte flavour (MIT, copyright Catppuccin).

On the pale background `#eff1f5`, six stock colours fall below 4.5:1, and the dim foreground (`dark_foreground`)
measures 2.3:1, where `omarchy agent look theme` asks for 3:1. Latte already holds Catppuccin's darkest form of
each colour, so there is no darker shade of its own; each takes the first darker shade at the same hue and saturation that passes:

| Colour | Stock | Used | Contrast |
|---|---|---|---|
| accent, blue | `#1e66f5` | `#1962f5` | 4.5:1 |
| yellow | `#df8e1d` | `#996214` | 4.5:1 |
| orange | `#d84e2b` | `#c14324` | 4.5:1 |
| green | `#40a02b` | `#327d22` | 4.5:1 |
| cyan | `#179299` | `#137a80` | 4.5:1 |
| magenta | `#ea76cb` | `#c81f9b` | 4.5:1 |
| dim foreground | `#9ca0b0` | `#868a9e` | 3.0:1 |

The bright forms take the same shades, as they share the stock colours. The foreground `#4c4f69` (7.1:1) and red
`#d20f39` (4.8:1) pass unchanged. The wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#tidewall) for each picture's source.
