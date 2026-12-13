# Sky Isles

A lighthouse casts its beam across a sea of clouds. A river runs off the edge of a cliff, paths cross the sky on
rope bridges and lanterns mark the islands after dark. Sky Isles uses the colours of Omarchy's Everforest theme,
with warm cream text and a window border that shades from teal to leaf green.

| Wallpaper | What it shows |
|---|---|
| `1-silverfall` | A waterfall spills over the edge of a floating cliff into mist. |
| `2-last-watch` | A lighthouse shines across the clouds above a flock of birds. |
| `3-first-light` | Smoke rises from a cabin as the sun clears the clouds. |
| `4-high-road` | Rope bridges join a chain of grassy islands above the clouds. |
| `5-the-garden` | Stone arches stand above a tangle of trailing roots. |
| `6-sky-lanterns` | Lanterns hang from a tree on a moonlit island in the sky. |

## Install

```sh
./install sky-isles
omarchy theme set sky-isles
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-sage`.

## How the wallpapers are made

The C++ program builds each island from layers of chipped rock, adds soil, grass and trees, then places the
buildings and bridges. It follows the light through clouds and spray. At the waterfall two ledges break the river
into smaller streams and drops. Each pixel combines 32 samples to keep the fine branches and ropes sharp.

[`src/sky-isles/build.sh`](../../src/sky-isles/build.sh) reads the colours from
`/usr/share/omarchy/themes/everforest/colors.toml`. The [source notes](../../src/sky-isles/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build sky-isles
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/sky-isles/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Sky Isles screensaver](../../docs/images/screensavers/sky-isles.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the cabin from `3-first-light` in braille characters using the theme's
colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Everforest theme. The files `neovim.lua`,
`vscode.json` and `icons.theme` come from that theme unchanged (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md) for each picture's source.
