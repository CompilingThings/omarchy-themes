# Filament

Glowing glass tubes from a mad scientist's bench. A radio valve warms up, a Tesla coil throws arcs across its
cage, an oscilloscope ties a green knot and two Nixie tubes count. Filament uses the colours of Omarchy's
Ristretto theme, with a window border that shades from coral to amber like a heater coming up to temperature.

| Wallpaper | What it shows |
|---|---|
| `1-valve` | A radio valve close up. The hot cathode glows through a slot in the dark anode. |
| `2-tesla-coil` | Arcs branch from the top ring of a Tesla coil to a brass ball, with three valves below. |
| `3-oscilloscope` | A round green screen draws a 3:2 Lissajous figure beside its dials and switches. |
| `4-valve-rack` | Rows of numbered valves glow on a long chassis and fade into the dark. |
| `5-bench` | Two Nixie tubes show 26 on a wooden board, with a valve, a coil and a knife switch. |

## Install

```sh
./install filament
omarchy theme set filament
```

Use `omarchy theme bg next` to move through the five pictures. The icons are `Yaru-yellow`, as in Ristretto.

## How the wallpapers are made

Nothing here is a photo or a downloaded model. A C program describes every part with a formula for its
distance from any point: the glass, the grids, the numerals of the Nixie tubes, the grain of the wood. It then
follows the light. The glass is a real shell about 1 mm thick. Each ray bends on its way in and out, and at
every surface a mirror ray picks up the lamps of the room and the glowing parts inside. The arcs of the Tesla
coil are branching bolts made by splitting a line again and again at random. Each pixel is the mean of 4
samples, or 16 where its neighbours disagree, so the pictures have no grain.

[`src/filament/build.sh`](../../src/filament/build.sh) reads the colours from
`/usr/share/omarchy/themes/ristretto/colors.toml`. The [source notes](../../src/filament/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build filament
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/filament/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves five 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Filament screensaver](../../docs/images/screensavers/filament.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the oscilloscope and its knot from `3-oscilloscope` in braille
characters using the theme's colours. The installer copies `screensaver.txt` with the theme. Set up
[extras/screensaver](../../extras/screensaver/README.md) to see the picture animate in Omarchy.

## Credits and licences

The palette and `icons.theme` come from [Omarchy](https://github.com/omacom/omarchy)'s Ristretto theme. Ristretto
ships without editor presets, so `neovim.lua` and `vscode.json` come unchanged from Omarchy's Gruvbox theme
(MIT, copyright David Heinemeier Hansson). CompilingThings shares the code under the [MIT licence](../../LICENSE)
and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#filament) for each picture's source.
