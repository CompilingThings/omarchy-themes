# Pixel Rain

A train crosses the river under a crescent moon. Down by the harbour a trawler sits at its mooring. From a desk by
the window you can see the skyline through the rain. Pixel Rain shows six views of the same city at night, in the
blues and violets of Omarchy's Tokyo Night theme. The focused window has a blue border that fades to violet.

| Wallpaper | What it shows |
|---|---|
| `1-rain-market` | A red umbrella passes a row of lanterns reflected in the wet street. |
| `2-high-wires` | Laundry hangs between the rooftops under a full moon. |
| `3-night-express` | A train crosses the river above a little boat with lighted windows. |
| `4-still-tide` | A trawler lies moored across the harbour from the cranes. |
| `5-fire-escape` | A cat on the railing watches a moth above a plume of steam. |
| `6-lamplight` | A desk lamp lights an open book beside a rain-streaked window. |

## Install

```sh
./install pixel-rain
omarchy theme set pixel-rain
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-purple`.

## How the wallpapers are made

A C++ program draws each scene on a 640 × 360 grid. It fills a 6 × 6 square with each pixel's colour to make the 4K
picture. The lamps, shop signs and even the little ripples in the puddles are drawn on that grid. Sixteen blends of
the Tokyo Night colours fill the gaps between light and shade.

[`src/pixel-rain/build.sh`](../../src/pixel-rain/build.sh) reads the colours from
`/usr/share/omarchy/themes/tokyo-night/colors.toml`. The [source notes](../../src/pixel-rain/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build pixel-rain
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/pixel-rain/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Pixel Rain screensaver](../../docs/images/screensavers/pixel-rain.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws `1-rain-market` in braille characters using the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Tokyo Night theme. The files `neovim.lua` and
`vscode.json` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
