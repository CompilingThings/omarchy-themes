# Oldwood

An ancient forest of giant trees on a quiet morning. Roots arch over a brook, small falls step down between mossy
stones, ferns catch the light on the forest floor and a stag stands still in the fog. Oldwood uses the colours of
Omarchy's Everforest theme, with warm cream text and a window border that shades from leaf green to morning gold.

| Wallpaper | What it shows |
|---|---|
| `1-root-bridge` | The roots of a giant tree arch over a small waterfall in the forest. |
| `2-stream-steps` | A brook comes down a stair of little falls between two old trees. |
| `3-cathedral` | Morning light pours down through the crowns of the giant trees. |
| `4-fern-floor` | Shelf fungus grows on a mossy log above ferns and a little stream. |
| `5-fog-glade` | A stag stands in a clearing as the low sun cuts through the fog. |
| `6-fallen-giant` | A fallen trunk bridges a ravine at dusk, with young trees on its back. |

## Install

```sh
./install oldwood
omarchy theme set oldwood
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-sage`.

## How the wallpapers are made

The C++ program cuts the furrows, plates and cracks of the bark into the trunks themselves and lets their roots fork
and creep over the ground. It lays the brook over slabs of split stone, then plants moss, ferns, sorrel, fungi and
young trees. A roof of leaves far overhead has gaps where the sun comes through in shafts. Each pixel combines 32
samples to keep the fronds, lichen and falling water sharp.

[`src/oldwood/build.sh`](../../src/oldwood/build.sh) reads the colours from
`/usr/share/omarchy/themes/everforest/colors.toml`. The [source notes](../../src/oldwood/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build oldwood
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/oldwood/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Oldwood screensaver](../../docs/images/screensavers/oldwood.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the stag from `5-fog-glade` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Everforest theme. The files `neovim.lua`,
`vscode.json` and `icons.theme` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
One stock grey, `dark_foreground`, is hard to read on the background: `#4f585e` measures 1.72:1. Oldwood
uses the first lighter shade at the same hue and saturation that passes 3:1, `#727f87` (3.03:1). Every other
colour is the stock one, and the wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
