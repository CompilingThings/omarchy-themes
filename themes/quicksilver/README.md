# Quicksilver

A silver knot hangs just above its reflection. On the same dark ground, glass bends the light, silk catches it in
the folds and a ball of molten rock gives off light of its own. Quicksilver uses Omarchy's Matte Black colours,
with an amber border that fades to silver.

| Wallpaper | What it shows |
|---|---|
| `1-quicksilver` | A single silver tube loops over and under itself in a trefoil knot. |
| `2-refraction` | Clear and amber glass spheres cast pools of light on the floor. |
| `3-gyroid` | A maze of curved passages runs through a metal cube. |
| `4-silk` | Gold and silver ribbons twist past each other in broad folds. |
| `5-balance` | Seven upright metal rings lean against one another to form an arch. |
| `6-fission` | Molten drops pull away from a ball with a cracked, cooling crust. |

## Install

```sh
./install quicksilver
omarchy theme set quicksilver
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-red`.

Five of Matte Black's dark reds fall below 4.5:1 contrast against the background. For the desktop, `orange` takes
the amber accent, `yellow` and `bright_yellow` take the gold from `green`, and `bright_red` and `bright_magenta`
take the lighter red from `red`. The sculptures use the original palette directly.

## How the wallpapers are made

The C++ renderer follows light bouncing off metal and bending through glass. For the knot it sweeps a tube along a
closed curve. The gyroid starts with a repeating curved surface, which the program thickens and trims to a cube. It
takes 64 samples per pixel for the knot and the rings, and 32 for the other pictures, with extra samples for the
droplets in Fission.

[`src/quicksilver/build.sh`](../../src/quicksilver/build.sh) reads the colours from
`/usr/share/omarchy/themes/matte-black/colors.toml`. The [source notes](../../src/quicksilver/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build quicksilver
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/quicksilver/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Quicksilver screensaver](../../docs/images/screensavers/quicksilver.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws `5-balance` in braille characters using the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Matte Black theme. The files `neovim.lua`,
`vscode.json` and `icons.theme` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
