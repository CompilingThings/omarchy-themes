# Tape-out

Tape-out is the day a chip design is finished and leaves for the factory. These six pictures go inside such a chip and
look around: wires in many layers, the posts between them, a single switch, stacked memory, the clock and the gold wires
at the edge. Tape-out uses the colours of Omarchy's Anduril Bluechip theme, with a window border that shades from copper
to the light of a signal.

| Wallpaper | What it shows |
|---|---|
| `1-tape-out` | Copper wires cross in many layers above the silicon, and signals light some of them up. |
| `2-via` | Bright posts carry signals from one layer of wires down to the next. |
| `3-transistor` | One switch up close: a thin glowing fin with the gate wrapped round it. |
| `4-memory` | Layers of memory cells climb in a long staircase, with a lit post on every step. |
| `5-clock` | The clock tree splits again and again, so that the beat reaches every corner at the same moment. |
| `6-bond` | Fine gold wires arc from the edge of the chip to the frame around it. |

## Install

```sh
./install tape-out
omarchy theme set tape-out
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-blue-dark`.

## How the wallpapers are made

The C++ program places every wire, post, fin and memory layer as a solid shape with slightly rounded edges and
follows light through the scene, 288 paths for each pixel. Signals are lit wires with a bright head and a fading tail,
and they light the copper around them. A last step smooths the remaining noise on each surface without touching the
edges.

[`src/tape-out/build.sh`](../../src/tape-out/build.sh) reads the colours from
`/usr/share/omarchy/themes/anduril-bluechip/colors.toml`. The [source notes](../../src/tape-out/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build tape-out
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/tape-out/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Tape-out screensaver](../../docs/images/screensavers/tape-out.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the wires and signals from `1-tape-out` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Anduril Bluechip theme (MIT, copyright David
Heinemeier Hansson). Anduril Bluechip has no Neovim or VS Code files of its own, so, like it, Tape-out lets Omarchy
generate them from the palette.

One stock colour falls just below 4.5:1 on the background `#0a0b0c`: red `#d8414f` measures 4.49:1. Tape-out uses the
first lighter shade at the same hue and saturation that passes, `#d84250` (4.52:1). The foreground, the accent and
the other terminal colours pass unchanged. The wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#tape-out) for each picture's source.
