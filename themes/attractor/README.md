# Attractor

Take a point and a short rule that says where it goes next. Follow it for a very long time. It never repeats itself, yet it
keeps to one shape: an attractor. Each of these six pictures is one such rule, and nothing else was drawn.
Attractor uses the colours of Omarchy's Ethereal theme, with a window border that shades from mauve to gold.

| Wallpaper | What it shows |
|---|---|
| `1-silk` | Rings of silk, from one short rule with four sines and cosines. |
| `2-butterfly` | The butterfly that Edward Lorenz found in a simple model of the weather. |
| `3-bloom` | Chaos that repeats itself seven times round a ring. |
| `4-coil` | One long thread winds itself into a ball and runs back through the middle. |
| `5-veil` | Thin veils of light, folded over each other like a shell. |
| `6-propeller` | Three equal wings: a flow that treats left, up and forward the same. |

## Install

```sh
./install attractor
omarchy theme set attractor
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-purple`.

## How the wallpapers are made

Three pictures (`1-silk`, `3-bloom`, `5-veil`) follow 256 points for 3.6 billion steps in all and count how often each
pixel is visited; the brightness follows the logarithm of that count. In `3-bloom` each point starts
afresh every 20,000 steps, because a point can fall into a small loop after a very long time. `4-coil` does the same in space, with 2 billion
steps. `2-butterfly` and `6-propeller` draw the paths of a few dozen points as fine threads. The rules in the pictures
were found by Edward Lorenz (2), Clifford Pickover (1), Michael Field and Martin Golubitsky (3), Yoji Aizawa (4), Peter
de Jong (5) and Arne Dehli Halvorsen (6).

[`src/attractor/build.sh`](../../src/attractor/build.sh) reads the colours from
`/usr/share/omarchy/themes/ethereal/colors.toml`. The [source notes](../../src/attractor/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build attractor
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/attractor/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Attractor screensaver](../../docs/images/screensavers/attractor.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the wings from `2-butterfly` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Ethereal theme and passes the contrast checks
unchanged. Ethereal has no editor presets, so `neovim.lua` and `vscode.json` come unchanged from Omarchy's Tokyo Night
theme (MIT, copyright David Heinemeier Hansson).

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#attractor) for each picture's source.
