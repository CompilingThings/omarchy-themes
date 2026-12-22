# Hollow

Under the forest lies a great limestone cavern with a hidden lake. Daylight falls in through holes in the roof: a
waterfall pours through one of them in a shaft of sun, roots hang in another, and glowing mushrooms light the shores
where the sun does not reach. Hollow uses the colours of Omarchy's Anduril Bluechip theme, with pale stone text on
near-black and a window border that shades from warm sunlight to the cool glow of the mushrooms.

| Wallpaper | What it shows |
|---|---|
| `1-skylight-fall` | A waterfall pours through a hole in the roof in a shaft of sun. |
| `2-mushroom-shore` | Glowing mushrooms light a mossy shore beside the cave lake. |
| `3-root-curtain` | Long roots hang in the opening where the cave meets the sky. |
| `4-still-lake` | Stone columns stand in a still lake that mirrors the cave roof. |
| `5-fern-island` | One small tree grows on an island in a pool of sunlight. |
| `6-deep-passage` | Mushroom lights line a quiet river that runs deeper into the cave. |

## Install

```sh
./install hollow
omarchy theme set hollow
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-blue-dark`.

## How the wallpapers are made

The C++ program stacks the cavern walls and roof from slabs of bedded limestone with rounded, chipped edges, hangs
dripstone from the roof and stands columns in the water. It adds moss, ferns, grass, roots and glowing toadstools,
then floods the floor with a still lake that mirrors the scene. Sunlight comes in through the openings in soft
shafts, through mist and spray, and the toadstools light the stone around them. Each pixel combines 32 samples to
keep the roots, fronds and falling water sharp.

[`src/hollow/build.sh`](../../src/hollow/build.sh) reads the colours from
`/usr/share/omarchy/themes/anduril-bluechip/colors.toml`. The [source notes](../../src/hollow/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build hollow
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/hollow/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Hollow screensaver](../../docs/images/screensavers/hollow.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the big glowing caps and the far waterfall from
`2-mushroom-shore` in braille characters using the picture's colours. The installer copies `screensaver.txt` with
the theme. Set up [extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Anduril Bluechip theme (MIT, copyright David
Heinemeier Hansson). Anduril Bluechip has no Neovim or VS Code files of its own, so, like it, Hollow lets Omarchy
generate them from the palette.

One stock colour falls just below 4.5:1 on the background `#0a0b0c`: red `#d8414f` measures 4.49:1. Hollow uses the
first lighter shade at the same hue and saturation that passes, `#d84250` (4.52:1). The foreground, the accent and
the other terminal colours pass unchanged. The wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#hollow) for each picture's source.
