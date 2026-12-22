# Icefall

Deep winter in the mountains. A waterfall hangs frozen on its cliff, daylight glows blue inside a glacier, icebergs
drift on a still lake and the northern lights move over a lone tent. Icefall uses the colours of Omarchy's Nord
theme, with a window border that shades from glacier blue to the cyan of clear ice.

| Wallpaper | What it shows |
|---|---|
| `1-frozen-fall` | A frozen waterfall on a dark cliff, snowy firs, and a stream that is still open. |
| `2-ice-cave` | A cave melted through a glacier. The brook that cut it runs out to the light. |
| `3-glacier-lake` | The front of a glacier, and the icebergs that have fallen from it into the lake. |
| `4-clear-ice` | Black ice on a mountain lake at sunrise, with cracks and bubbles frozen inside. |
| `5-snow-brook` | A brook that has not frozen yet, with round caps of snow on every stone. |
| `6-northern-lights` | Northern lights above a quiet lake, a frozen fall and one lit tent. |

## Install

```sh
./install icefall
omarchy theme set icefall
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-blue`.

## How the wallpapers are made

The C++ program grows the frozen fall from ribs and pillars of ice, melts bowls into the walls of the cave and splits
the glacier into tall blocks. Snow settles on every slope that can hold it: on the mountains, on the boughs of the
firs and in round caps on the stones. The lake ice is clear, with its cracks and bubbles lying below the surface.
Each pixel combines 32 samples to keep the needles, icicles and stars sharp.

[`src/icefall/build.sh`](../../src/icefall/build.sh) reads the colours from
`/usr/share/omarchy/themes/nord/colors.toml`. The [source notes](../../src/icefall/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build icefall
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/icefall/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Icefall screensaver](../../docs/images/screensavers/icefall.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the lit tent from `6-northern-lights` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Nord theme. The files `neovim.lua`,
`vscode.json` and `icons.theme` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
Three stock colours are hard to read on Nord's background, so Icefall uses the first lighter shade of the same hue
that passes: red goes from `#bf616a` to `#e17f87` (4.51:1), magenta from `#b48ead` to `#b690af` (4.52:1) and the
grey `dark_foreground` from `#667080` to `#737e8f` (3.04:1). Every other colour is the stock one, and the wallpapers
are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
