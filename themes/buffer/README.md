# Buffer

A **buffer** holds data that arrives faster than we can use it. Here a giant dam
holds back a lake of light. Watch the gauge on the wall. When the water runs out,
you can see what was under the lake all along.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-buffer` | A **buffer** gives incoming data a place to wait. | The lake spills over the left side of the dam. The gauge reads `0xFF`, or 255, the highest number one unsigned byte can hold. |
| `2-write` | To **write** is to put data into the buffer. | Pipes on both sides of the pass pour blue light into the lake. |
| `3-queue` | In a **queue**, data waits in line. First in, first out. | Trace the wave through the glass cubes to the round gate. The cube nearest the gate goes first. |
| `4-flush` | To **flush** is to let everything out at once. | All three gates open. A rainbow appears in the spray above the walkway. |
| `5-overflow` | An **overflow** happens when more data comes in than fits. | A wave breaks across the railway just ahead of the train. |
| `6-empty` | An **empty** buffer has no data left. | The gauge reads `0x00`, or zero. The clock tower and the roofs of the old town catch the morning light. |

## Install

```sh
./install buffer
omarchy theme set buffer
```

Use `omarchy theme bg next` to follow the water through the dam. The focused
window border fades from blue to cyan. The icons are `Yaru-blue`.

## How the wallpapers are made

The C++ programs shade the mountain ridges and draw their reflections separately
from the currents on the lake. Inside the dam, a ray tracer bends light through
the glass cubes. In the last scene, ripples distort the reflections of the town
in the pools left on the lake bed.

[`src/buffer/build.sh`](../../src/buffer/build.sh) reads the colours from
`/usr/share/omarchy/themes/nord/colors.toml`. The [source notes](../../src/buffer/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build buffer
```

The build draws missing PNGs in `~/.cache/omarchy-themes/buffer/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![Glass cubes carrying a wave towards a round gate](../../docs/images/screensavers/buffer.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the queue from `3-queue` in braille dots
using the picture's colours. The installer copies `screensaver.txt` with the theme.
Follow the [screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Nord theme.
On Nord's background, red and magenta fall short of 4.5:1 for small text.
Both the regular and bright terminal slots use the first lighter shade of each
hue that passes. Red goes from `#bf616a` to `#e17f87` (4.51:1) and magenta from
`#b48ead` to `#b690af` (4.52:1).

The files `neovim.lua`, `vscode.json` and `icons.theme` come unchanged from Nord
(MIT, copyright David Heinemeier Hansson). CompilingThings shares the code under
the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#buffer)
for each picture's source.
