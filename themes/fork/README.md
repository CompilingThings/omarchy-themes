# Fork

Follow the pale river up the valley. At the first bend it becomes two rivers, both still flowing.
A running program can do the same thing with a call to `fork()`. It makes a copy of itself.
The original (the parent) and the copy (the child) carry on side by side.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-fork` | A **fork** makes a copy of a running program. | Seven rounds of copying turn one river into 128 streams. |
| `2-split` | After the **split**, the two can take different paths. | At the wooded point the rapids turn cyan on the left and pink on the right. |
| `3-child` | The **child** is the copy. | Look down from above and match each bend in the blue river to one in the pink river. |
| `4-zombie` | A **zombie** has finished running. Its entry stays in the list of processes until its parent collects the result. | The middle river has gone dark. A few red pools still mark its course. |
| `5-wait` | The parent can **wait** for its children to finish. | Nine streams meet in a single whirlpool. |
| `6-bomb` | A fork **bomb** keeps making copies of itself until the computer runs out of room. | Nine rounds of doubling fill the far side of the valley with 512 channels. |

## Install

```sh
./install fork
omarchy theme set fork
```

Use `omarchy theme bg next` to follow the river through all six pictures. The focused window border
shades from blue to pink.

## How the wallpapers are made

A C++ program cuts channels into a landscape and fills them with light. Each time a river forks,
its two branches share out the colours between them. The program traces the glow through the mist
and picks out the spray above the water and the fir trees along the banks.

[`src/fork/build.sh`](../../src/fork/build.sh) reads the colours from
`/usr/share/omarchy/themes/tokyo-night/colors.toml`. The [source notes](../../src/fork/README.md)
list the tools and explain how to draw one scene. To rebuild the set from the repository root, run

```sh
src/build fork
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/fork/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![A river of light splitting into many streams](../../docs/images/screensavers/fork.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the river from `1-fork` in braille dots in the theme's
colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette, `Yaru-magenta` icon choice and Neovim and VS Code presets come from
[Omarchy](https://github.com/omacom/omarchy)'s Tokyo Night theme (MIT, copyright David Heinemeier Hansson).
The stock colours passed all the contrast checks unchanged.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver
under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#fork) for each picture's source.
