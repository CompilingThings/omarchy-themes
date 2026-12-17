# Daemon

Who lights the beacon when the harbour sleeps? Follow the fine gold threads from the lamp
to the whale above it. Each of these six guardians has a job to do while nobody looks.

A **daemon** is a program that works quietly in the background. The name comes from the
helpful spirits in old Greek stories. There is nothing evil about it.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-daemon` | A **daemon** keeps working even when nobody is at the computer. | A whale lights the harbour beacon. A little ray brings the next bead of light. |
| `2-listen` | To **listen** is to wait for a call at a port, a numbered door into the computer. | An owl watches a boat approach the arch of the bridge. |
| `3-cron` | **Cron** runs jobs at set times. | On the hour, a crane touches its beak to the next lamp on the canal. |
| `4-log` | A **log** is a written record of what happened. | The tortoise keeps the night's record in the rings on its shell. |
| `5-spawn` | Programs **spawn** helpers by starting other programs. | Follow the little rays from the wings of the manta down to the rooftops. |
| `6-idle` | An **idle** program is running but has nothing to do. | A sleeping fox curls its tail around the observatory. |

## Install

```sh
./install daemon
omarchy theme set daemon
```

Use `omarchy theme bg next` to follow the night watch. The focused window border fades
from the periwinkle of the sky to the gold of the lamps. The icons are `Yaru-purple`.

## How the wallpapers are made

A C++ program traces light through the fog and follows its reflection across the waves.
It draws the guardians a thread at a time, bending bundles of fine lines around the shapes
of wings, shells and fins. Bright points along the threads give the animals their glow.

[`src/daemon/build.sh`](../../src/daemon/build.sh) reads the colours from
`/usr/share/omarchy/themes/ethereal/colors.toml`. The [source notes](../../src/daemon/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build daemon
```

The build draws missing PNGs in `~/.cache/omarchy-themes/daemon/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![The whale in gold and red braille dots](../../docs/images/screensavers/daemon.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the whale from `1-daemon` in braille dots
using Ethereal colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The colours come from [Omarchy](https://github.com/omacom/omarchy)'s Ethereal theme and pass
the contrast checks unchanged. Ethereal has no editor presets, so `neovim.lua` and `vscode.json`
come unchanged from Omarchy's Tokyo Night theme (MIT, copyright David Heinemeier Hansson).

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver
under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#daemon) for each picture's source.
