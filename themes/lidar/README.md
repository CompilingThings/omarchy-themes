# Lidar

A lidar sends out thin beams of laser light and measures how long each one takes to come back. Every answer is one dot,
and millions of dots together draw the world. These six pictures show places that exist only in code, scanned that way
and coloured by height. Lidar uses the colours of Omarchy's Tokyo Night theme.

| Wallpaper | What it shows |
|---|---|
| `1-crossing` | A street as a self-driving car sees it, with someone walking a dog over the crossing. |
| `2-cathedral` | A cathedral measured from its floor, coloured from blue at the ground to red in the vault. |
| `3-forest` | A forest path between tall trees, with a deer that has just looked up. |
| `4-bridge` | A suspension bridge between rocky shores, with a ship about to pass. |
| `5-city` | A city measured from a plane, with a river, parks and tall towers. |
| `6-metro` | An underground station, drawn in ring after ring of laser light. |

## Install

```sh
./install lidar
omarchy theme set lidar
```

Use `omarchy theme bg next` to walk through the six pictures. The icons are `Yaru-magenta`.

## How the wallpapers are made

The C++ program describes each place as solid shapes, puts a virtual scanner in it and sends out millions of rays. A
ray that hits something leaves one dot of light, so the rings on the ground and the shadows behind things appear by
themselves, as in a real scan. Dots behind a wall are dimmed, which keeps the shapes easy to read.

[`src/lidar/build.sh`](../../src/lidar/build.sh) reads the colours from
`/usr/share/omarchy/themes/tokyo-night/colors.toml`. The [source notes](../../src/lidar/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build lidar
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/lidar/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Lidar screensaver](../../docs/images/screensavers/lidar.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the bridge and the ship from `4-bridge` in braille characters using the
picture's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette and the Neovim and VS Code files come from [Omarchy](https://github.com/omacom/omarchy)'s Tokyo Night theme
(MIT, copyright David Heinemeier Hansson). The stock colours pass all the contrast checks unchanged. The wallpapers use
stronger versions of them, so that single dots stay visible.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#lidar) for each picture's source.
