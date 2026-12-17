# Compile

Look at the ship on either side of the orange rings. On the left you can see straight
through the hull. On the right you can read **ELF** on the finished metal.

To **compile** is to turn the code a person writes into a program a computer can run.
Here an orbital shipyard weaves the lines of code into a starship. ELF stands for
**Executable and Linkable Format**, the file format Linux uses for programs.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-compile` | The **compiler** translates your code into instructions for the computer. | Sparks mark the seam where the wire frame turns into solid plates. |
| `2-source` | **Source** is the code as you wrote it. | A little ship pulls glowing lines from walls of C code. |
| `3-parse` | To **parse** is to read the code into a tree of operations. | Follow the two branches up. Add on the left, subtract on the right, then multiply the results. |
| `4-error` | An **error** here stops the compiler. | One missing semicolon brings the whole yard to a halt. A tug shines its light through the gap. |
| `5-link` | To **link** is to join parts built separately. | Look down the length of the ship as the beams line up its sections. |
| `6-run` | To **run** a program is to carry out its instructions. | The rings swing open and the ship fires its engines over the sunrise. |

## Install

```sh
./install compile
omarchy theme set compile
```

Use `omarchy theme bg next` to follow the ship through the yard. The focused window
border fades from apricot to pale teal. The icons are `Yaru-wartybrown`.

## How the wallpapers are made

A C++ ray tracer draws the frame and the plates from the same cross sections of the hull.
It traces light through the haze and adds the glow of the welds, guide beams and engines.
The letters on the walls have their own alphabet of strokes. The semicolon is a hole
cut in the armour.

[`src/compile/build.sh`](../../src/compile/build.sh) reads the original colours from
`/usr/share/omarchy/themes/retro-82/colors.toml`. The [source notes](../../src/compile/README.md)
list the tools and explain how to draw one scene. To rebuild the set from the repository root, run

```sh
src/build compile
```

The build draws missing PNGs in `~/.cache/omarchy-themes/compile/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![The missing semicolon in orange and teal braille dots](../../docs/images/screensavers/compile.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the semicolon from `4-error` in braille dots
using the theme colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Retro '82 theme.
On navy, the stock `green` and `bright_green` measure 3.96:1. Both terminal slots use
the lighter teal from Retro '82's `blue` slot, which measures 4.68:1 and passes the
4.5:1 contrast check. The pictures keep the original colours.

The files `neovim.lua`, `vscode.json` and `icons.theme` come unchanged from Retro '82
(MIT, copyright David Heinemeier Hansson). CompilingThings shares the code under the
[MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#compile) for each picture's source.
