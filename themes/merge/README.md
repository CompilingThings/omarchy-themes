# Merge

Git history as a great railway at dusk and at night. Git is the tool that records every change to a project's
code; here its branches are tracks, its commits are the small lamps beside the rails, and a merge is the place
where lines join. Merge uses the colours of Omarchy's Kanagawa theme, with a window border that shades from
platform lamp light to the blue of the main line.

| Wallpaper | Git word | What it shows |
|---|---|---|
| `1-merge` | `merge` joins two or more lines of work into one | The station from the signal tower at dusk: the lines `dev`, `main` and `feat` run together, each with a train in its own colour. |
| `2-branch` | `branch` starts a new line of work beside the main one | A train swings off the main line onto the new line `feat`, lit in green, with the pointsman at the switch lantern. |
| `3-conflict` | a `conflict` is when two lines changed the same place, and a person has to choose | Two trains nose to nose under red signals in the rain, the crew between them. |
| `4-tag` | `tag` gives one point in history a name, such as a release | The night express under the station sign `v1.0`, with the clock, the lamps and steam. |
| `5-rebase` | `rebase` moves your work from its old starting point onto a newer one | A gantry crane carries a stretch of line, little train and all, from `old base` towards `new base`. |
| `6-log` | `log` lists the whole history | The whole network from a hill at night: every lamp a commit, every colour a branch, out to the horizon. |

## Install

```sh
./install merge
omarchy theme set merge
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-blue`, as in Kanagawa.

## How the wallpapers are made

Nothing here is a photo or a downloaded model. A C++ program builds each scene from plain solids (boxes,
cylinders, spheres, capsules, domes and tubes), tens of thousands per picture, and then follows the light. Every
lamp casts its own shadows and glows in the fog; headlights and flood lamps throw shafts through it. Wet ground,
puddles, paint, glass and polished rail heads mirror the scene. A track is a centre line that shifts sideways
through smooth curves, and points are two tracks that share a stretch; locomotives and coaches are built from
several hundred parts and seated on a track by their wheels, so they follow the bends. Surfaces are computed, not
painted: rivets, grime, brick, ballast stones and the lit insides of carriage windows come from formulas, and the
signs use a 5 × 7 font drawn in the same code. The rain in `3-conflict` is about 40,000 thin streaks, each lit by
the lamps near it. The words on the boards are made up; no real railway is shown. Each pixel is the mean of 20 to
24 samples, and a filter that follows the edges removes the grain that is left.

[`src/merge/build.sh`](../../src/merge/build.sh) reads the colours from
`/usr/share/omarchy/themes/kanagawa/colors.toml`. The [source notes](../../src/merge/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build merge
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/merge/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Merge screensaver](../../docs/images/screensavers/merge.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the station sign and the clock from `4-tag` in braille
characters using the theme's colours: the board that reads `v1.0` and the clock face with its hands. The
installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette and the icon theme come from [Omarchy](https://github.com/omacom/omarchy)'s Kanagawa theme, and
`neovim.lua` and `vscode.json` are Kanagawa's own, unchanged (MIT, copyright David Heinemeier Hansson). Three
colours differ, because the stock ones are too dim for small text on Kanagawa's background (the check asks for
4.5:1): `red` (3.2:1), `bright_red` (3.7:1) and `orange` (4.49:1). Each takes the closest colour that passes from
the Kanagawa palette itself, [kanagawa.nvim](https://github.com/rebelot/kanagawa.nvim) by Tommaso Laurenzi (MIT):
`waveRed`, `peachRed` and `dragonRed`. The wallpapers are drawn with the stock colours, unchanged.
CompilingThings shares the code under the [MIT licence](../../LICENSE)
and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#merge) for each picture's source.
