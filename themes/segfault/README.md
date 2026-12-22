# Segfault

A **segmentation fault**, or segfault, happens when a program reaches for a piece of memory that is not its own.
The system stops the program at once, so it cannot damage anything else.

Here memory is a land of black lacquer blocks under a cold moon, with molten light running beneath it. Follow
one program from the moment it breaks, through the clues it leaves behind, to the repair, mended with gold.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-segfault` | A **segfault** is a program reaching for memory that is not its own, and being stopped at once. | Two bridges snap over a molten crack. A block marked `0x0` tumbles into the light. |
| `2-address` | An **address** is the number of one place in memory. | One lit block stands among the dark ones on a moonlit avenue. |
| `3-pointer` | A **pointer** is a value that says where something is. | A silver compass needle points at an empty hole in the floor. |
| `4-overflow` | An **overflow** happens when a stack grows past the room it was given. | The top of a tall stack of plates tips over above the clouds. |
| `5-core-dump` | A **core dump** is the program's whole memory, saved the moment it stopped, so you can see what went wrong. | A block opens up and its layers hang in the air. |
| `6-recover` | To **recover** is to be fixed and running again. | Gold fills the cracks in the floor and the first lamps come on. |

## Install

```sh
./install segfault
omarchy theme set segfault
```

Use `omarchy theme bg next` to follow the fault to its repair. The focused window border fades from the cold
silver of the moon to molten orange. The icons are `Yaru-dark`.

## How the wallpapers are made

The C++ programs build the blocks, bridges, tower and cube from shapes and trace each pixel through moonlight,
wet stone, haze and glowing seams. Each picture is a separate program that reads the palette and draws every
shape, pattern and light itself.

[`src/segfault/build.sh`](../../src/segfault/build.sh) reads the colours from
`/usr/share/omarchy/themes/matte-black/colors.toml`. The [source notes](../../src/segfault/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build segfault
```

The build draws missing PNGs in `~/.cache/omarchy-themes/segfault/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![A compass needle pointing into an empty hole](../../docs/images/screensavers/segfault.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the compass needle and the empty address it points at from
`3-pointer` in braille dots using the picture's colours. The installer copies `screensaver.txt` with the theme.
Follow the [screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette and the unchanged `neovim.lua` and `vscode.json` presets come from
[Omarchy](https://github.com/omacom/omarchy)'s Matte Black theme (MIT, copyright David Heinemeier Hansson).
Five of Matte Black's dark reds and its two dim greys fall below 4.5:1 on the background `#121212`. Each uses
the first lighter shade at the same hue and saturation that passes:

| Colour | Matte Black | Segfault |
|---|---|---|
| orange | `#c63d3d` (3.7:1) | `#cd5656` (4.52:1) |
| yellow | `#b91c1c` (2.9:1) | `#e24141` (4.52:1) |
| bright red | `#B91C1C` (2.9:1) | `#e24141` (4.52:1) |
| bright yellow | `#b90a0a` (2.8:1) | `#f32121` (4.51:1) |
| bright magenta | `#B91C1C` (2.9:1) | `#e24141` (4.52:1) |
| muted | `#333333` (1.5:1) | `#7d7d7d` (4.55:1) |
| dark foreground | `#555555` (2.5:1) | `#7d7d7d` (4.55:1) |

The foreground, the accent and the other terminal colours pass unchanged. The wallpapers are drawn from the
stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#segfault) for each picture's source.
