# Redrock

A river has cut a canyon into red sandstone and left an oasis at the bottom. A rock arch stands over the water, a
waterfall drops off the rim, and palms crowd the banks of a still pool. Redrock is a light theme in the colours of
Omarchy's Flexoki Light theme, with dark ink on warm paper and a window border that shades from sandstone orange to
the blue of the water.

| Wallpaper | What it shows |
|---|---|
| `1-arch-oasis` | A sandstone arch spans the river where palms crowd the banks. |
| `2-rimfall` | A waterfall drops off the canyon rim into a pool of stepping stones. |
| `3-slot-canyon` | One small tree stands in a sunbeam at the bottom of a narrow canyon. |
| `4-palm-spring` | Date palms lean over a still pool at the foot of the cliffs. |
| `5-mesa-dusk` | Mesas glow red after sunset above a hidden grove of palms. |
| `6-hanging-garden` | Water drips from an overhang onto ferns and a quiet pool. |

## Install

```sh
./install redrock
omarchy theme set redrock
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-wartybrown`.

## How the wallpapers are made

The C++ program stacks each cliff from slabs of bedded sandstone with rounded, chipped edges, then adds sand, turf,
palms, ferns and reeds. It floods the low ground with still water that mirrors the scene, and splits each waterfall
into chutes, strands and drops where it meets a ledge. Sunlight comes through haze, mist and spray. Each pixel
combines 32 samples to keep the palm fronds and falling water sharp.

[`src/redrock/build.sh`](../../src/redrock/build.sh) reads the colours from
`/usr/share/omarchy/themes/flexoki-light/colors.toml`. The [source notes](../../src/redrock/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build redrock
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/redrock/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Redrock screensaver](../../docs/images/screensavers/redrock.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the arch and its waterfall from `1-arch-oasis` in braille
characters using the picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Flexoki Light theme. The files `neovim.lua`
and `vscode.json` come from that theme unchanged (MIT, copyright David Heinemeier Hansson). The colours are
[Flexoki](https://stephango.com/flexoki) by Steph Ango (MIT).

Seven of the stock colours fall below 4.5:1 on the paper background `#FFFCF0`. Each takes the first darker shade
of the same Flexoki colour that passes:

| Colour | Stock | Used | Contrast |
|---|---|---|---|
| red | `#D14D41` (red 400) | `#AF3029` (red 600) | 6.2:1 |
| orange | `#d0772b` | `#BC5215` (orange 600) | 4.7:1 |
| yellow | `#D0A215` (yellow 400) | `#8E6B01` (yellow 700) | 4.8:1 |
| green | `#879A39` (green 400) | `#536907` (green 700) | 6.0:1 |
| cyan | `#3AA99F` (cyan 400) | `#1C6C66` (cyan 700) | 6.0:1 |
| magenta | `#CE5D97` (magenta 400) | `#A02F6F` (magenta 600) | 6.5:1 |
| bright blue | `#4385BE` (blue 400) | `#205EA6` (blue 600) | 6.4:1 |

The bright forms of red, yellow, green, cyan and magenta take the same shades. The wallpapers are drawn from the
stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#redrock) for each picture's source.
