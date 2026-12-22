# Zombie

The terminals in this valley have all stopped working. Somebody forgot to tell
the cursors. A long-legged machine picks its way through the mist with a lantern
to collect the last little lights.

A running program is called a **process**. The program that started it is its
**parent**. When the child finishes, it leaves a result for its parent to pick up.
Until then, it keeps a place in the process list. That’s a zombie.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-zombie` | A **zombie** has finished but still has a place on the list. | The screen on the left says `Z`. It’s the code for a zombie. It also looks fast asleep. |
| `2-defunct` | **Defunct** means no longer running. The process list prints `<defunct>` beside a zombie. | One last cursor glows among the frost flowers. |
| `3-orphan` | An **orphan** is a program whose parent is gone. | The little terminal on the rock has only its reflection for company. A light comes on across the lake. |
| `4-init` | **Init** is process number 1. It adopts orphans when no other program takes them in. | Follow the lights up the hill to the open door under the big `1`. |
| `5-reap` | To **reap** is to collect a finished child’s result. Its entry can now leave the list. | The machine lowers its lantern to gather the lights. |
| `6-exit` | To **exit** is to end a program and leave a result. | The lights take wing above the clouds. Can you spot the machine on the ridge? |

## Install

```sh
./install zombie
omarchy theme set zombie
```

Use `omarchy theme bg next` to follow the lights out of the valley.
The focused window border fades from lantern pink to cursor blue.
The icons are `Yaru-wartybrown`.

## How the wallpapers are made

The same C++ model walks across the valley, leans over us in `5-reap` and
stands on the ridge at dawn. A ray tracer follows light through the mist.
In the meadow, the distance to the curved glass sets the focus. On the lake,
the water reflects the sky and the lone terminal.

[`src/zombie/build.sh`](../../src/zombie/build.sh) reads Last Horizon’s colours
from `/usr/share/omarchy/themes/last-horizon/colors.toml`. The
[source notes](../../src/zombie/README.md) list the tools and explain how to
render one scene. To rebuild the set from the repository root, run

```sh
src/build zombie
```

The build draws missing PNGs in `~/.cache/omarchy-themes/zombie/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from
[`wallpapers.json`](wallpapers.json) and saves six 3840 × 2160 JPEGs.
The first picture also supplies `preview.png`.

## Screensaver

![Init holding two lanterns, with a bright 1 above the door](../../docs/images/screensavers/zombie.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the mother machine from
`4-init` in braille dots using the picture’s colours. The installer copies
`screensaver.txt` with the theme. Follow the [screensaver instructions](../../extras/screensaver/README.md)
to see it move in Omarchy.

## Credits and licences

The palette and the unchanged Ship at Sea preset in `vscode.json` come from
[Omarchy](https://github.com/omacom/omarchy)’s Last Horizon theme (MIT,
copyright David Heinemeier Hansson). Like Last Horizon, Zombie lets Omarchy
generate Neovim’s Aether colours from the palette.

Two text colours fall below 4.5:1 on the near-black background. Each uses
the first lighter shade at the same hue and saturation that passes.
The violet in yellow, bright yellow and Omarchy’s matching orange goes from
`#6b5e73` to `#83748d` (4.54:1). Muted and dark foreground go from
`#584e51` to `#85757a` (4.51:1). The selection background keeps the original
rose grey.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and
the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#zombie) for each picture’s source.
