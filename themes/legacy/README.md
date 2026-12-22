# Legacy

**Legacy** code and legacy machines are the old ones that nobody dares to switch off, because everything still
depends on them. They keep running long after the people who built them have moved on.

Here a glowing forest has taken back the old data halls, and the machines live on inside it: a tape machine
between the trees, a reel turned by a waterwheel, punch cards falling like leaves, and valves still warm in a
glasshouse. Follow the light in their cables from the tape room all the way to the city.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-legacy` | **Legacy** means old code and old machines that nobody dares to switch off. | A tape machine with two turning reels still runs where the forest took back the hall. |
| `2-mount` | To **mount** is to put a disk or a tape in place so it can be read. | A waterwheel draws tape from a great reel in a sunlit clearing. |
| `3-punch-card` | **Punch cards** are paper cards with holes that once held programs and data. | Cards fall like autumn leaves, and light shines through their holes onto the path. |
| `4-vacuum-tube` | **Vacuum tubes** are the glowing glass switches of the first computers. | Moths fly among hot glass valves in a rainy glasshouse. |
| `5-patch` | A **patch** is a small repair to a program while it keeps running. | A cable is spliced beside a plank bridge over a waterfall. |
| `6-uptime` | **Uptime** is how long a machine has run without a restart. | The last lamp on a snowy ridge still feeds the city below. |

## Install

```sh
./install legacy
omarchy theme set legacy
```

Use `omarchy theme bg next` to follow the old cables through the forest. The focused window border fades from the
amber of a warm valve to moss green. The icons are `Yaru-olive-dark`.

## How the wallpapers are made

The C++ programs grow the trees, ferns, moss and flowers over the old machines, then trace each pixel through
sunbeams, haze, rain, water and snow. Each picture is a separate program that reads the palette and draws every
shape, pattern and light itself.

[`src/legacy/build.sh`](../../src/legacy/build.sh) reads the colours from
`/usr/share/omarchy/themes/miasma/colors.toml`. The [source notes](../../src/legacy/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build legacy
```

The build draws missing PNGs in `~/.cache/omarchy-themes/legacy/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![A tape machine with two reels among the leaves](../../docs/images/screensavers/legacy.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the tape machine and its two reels from `1-legacy` in braille dots
using the picture's colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Miasma theme (MIT, copyright David
Heinemeier Hansson). Miasma has no Neovim or VS Code files of its own, so, like it, Legacy lets Omarchy generate
them from the palette.

Miasma's colours are earthy and dim, and most of them fall below 4.5:1 on the background `#222222`. Each of
those uses the first lighter shade at the same hue and saturation that passes:

| Colour | Miasma | Legacy |
|---|---|---|
| accent, blue, bright blue | `#78824b` (3.9:1) | `#838e52` (4.51:1) |
| red, bright red | `#685742` (2.3:1) | `#9e8566` (4.55:1) |
| orange | `#8d6242` (3.0:1) | `#b17e58` (4.54:1) |
| yellow, bright yellow | `#b36d43` (3.9:1) | `#bd784e` (4.52:1) |
| green, bright green | `#5f875f` (3.9:1) | `#679367` (4.50:1) |
| magenta, bright magenta | `#bb7744` (4.4:1) | `#bc7946` (4.52:1) |
| muted | `#666666` (2.8:1) | `#898989` (4.55:1) |
| dark foreground | `#555555` (2.1:1) | `#898989` (4.55:1) |

The foreground and cyan pass unchanged. The wallpapers are drawn from the stock colours.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#legacy) for each picture's source.
