# Pipeline

A data factory at night, in fog, where every machine is a Linux command. Blocks of text ride lit belts from one
machine to the next, the way a pipe (`|`) hands one command's output to the next command. Pipeline uses the
colours of Omarchy's Lumon theme, with a window border that shades from lamp blue to the white of a floodlight.

| Wallpaper | Command | What it shows |
|---|---|---|
| `1-pipeline` | `cat` prints files, here onto the belt | The whole factory from a high deck: `cat`, `grep`, `sort`, `tee`, the `/dev/null` pit and the `cron` clock. |
| `2-grep` | `grep` keeps only the lines that match | A turning sieve drum. Matching blocks fall through its holes onto the belt below. |
| `3-sort` | `sort` puts lines in order | Looking up inside the sort tower, where a crane files each block in its place in the racks. |
| `4-tee` | `tee` passes its input on and also saves a copy | A junction: one stream of blocks goes on, its twin climbs to the `out.log` tanks. |
| `5-dev-null` | `/dev/null` swallows whatever is sent to it | A round pit at ground level. A belt drops unwanted blocks into it and they are gone. |
| `6-cron` | `cron` starts jobs on a timetable | The clock tower at three at night. Its sign reads `0 3 * * *` and the shed marked `job 0300` lights up. |

## Install

```sh
./install pipeline
omarchy theme set pipeline
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-blue`, as in Lumon.

## How the wallpapers are made

Nothing here is a photo or a downloaded model. A C++ program builds each scene from plain solids (boxes,
cylinders, spheres, domes and tubes), a few tens of thousands per picture, and then follows the light. Every lamp
casts its own shadows and glows in the fog; the strongest lamps throw shafts through it, for example through the
holes of the sieve drum. Wet ground and glass mirror the scene. The steel is computed, not painted: panel seams,
rivets, grime and hazard stripes come from formulas, and the signs and the text on the blocks use a 5 × 7 dot font
drawn in the same code. The words on the blocks are made up. Each pixel is the mean of 16 to 32 samples, and a
filter that follows the edges removes the grain that is left.

[`src/pipeline/build.sh`](../../src/pipeline/build.sh) reads the colours from
`/usr/share/omarchy/themes/lumon/colors.toml`. The [source notes](../../src/pipeline/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build pipeline
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/pipeline/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Pipeline screensaver](../../docs/images/screensavers/pipeline.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the head of the clock tower from `6-cron` in braille
characters using the theme's colours: the clock face at three o'clock and the `cron` sign under it. The installer
copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette and the icon theme come from [Omarchy](https://github.com/omacom/omarchy)'s Lumon theme, and
`neovim.lua` and `vscode.json` are Lumon's own, unchanged (MIT, copyright David Heinemeier Hansson). One colour
differs: Lumon's `red` is too dim for small text on its background (4.0:1), so `red` takes Lumon's lighter red.
CompilingThings shares the code under the [MIT licence](../../LICENSE)
and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#pipeline) for each picture's source.
