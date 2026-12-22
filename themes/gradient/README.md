# Gradient

A neural network learns by walking downhill: at every step it looks which way its mistakes get smaller and moves a little
that way. That slope is the gradient. Every line and dot in these six pictures comes from two small networks that really
learn while the pictures are drawn. Gradient uses the colours of Omarchy's Catppuccin theme, with a window border that
shades from the pink slopes to the blue valley.

| Wallpaper | What it shows |
|---|---|
| `1-gradient` | The mistakes of a small neural network drawn as a landscape, with bright paths running down to the best answer. |
| `2-network` | A neural network reads the number 3, and every line shows a weight at work. |
| `3-embedding` | A network has sorted 26,000 digits into ten clouds; the unsure ones float in between. |
| `4-boundary` | The border a network found between two spirals of points. |
| `5-epochs` | One slice through the mistakes, drawn 92 times while the network learns. |
| `6-descent` | Thousands of paths run downhill and join like brooks into rivers. |

## Install

```sh
./install gradient
omarchy theme set gradient
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-purple`.

## How the wallpapers are made

The C++ program first trains two small networks. One, with 267 numbers inside, learns to tell two spirals apart. The
other learns to read digits drawn in 8 x 8 dots and gets 99.5 percent of its last training digits right. The landscape
in `1-gradient` and `6-descent` is the first network's real mistake for 230,400 variations of its numbers. The heights
are squeezed so that the deep valley and the high ridges fit in one picture.

[`src/gradient/build.sh`](../../src/gradient/build.sh) reads the colours from
`/usr/share/omarchy/themes/catppuccin/colors.toml`. The [source notes](../../src/gradient/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build gradient
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/gradient/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Gradient screensaver](../../docs/images/screensavers/gradient.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the rivers of light from `6-descent` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Catppuccin theme, and `neovim.lua` and
`vscode.json` are Catppuccin's own, unchanged (MIT, copyright David Heinemeier Hansson). Every colour passes the
contrast check (4.5:1 on the background), so none was changed.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#gradient) for each picture's source.
