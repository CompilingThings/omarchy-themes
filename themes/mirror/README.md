# Mirror

A **mirror** is a second, exact copy of a whole software library, such as the packages of a Linux system. It is
kept in step with the original, so nothing is lost if one of them fails, and people can download from whichever is
closer.

Here the original and its copy are two worlds that always come as a pair: a jade city and a rose city that match
each other bolt for bolt. Watch the light that passes between them to keep them the same.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-mirror` | A **mirror** is an exact copy of a whole software library, kept in step with the original. | Two harbour cities, one jade and one rose, share a strip of sky. Their bridges and ferries match. |
| `2-sync` | To **sync** is to make both copies the same again. | Two lifts swap their cargo inside a spiral archive. |
| `3-delta` | A **delta** is only the part that changed. Sending it is much quicker than sending everything. | Two river mouths face each other. Only three threads of light cross the strait. |
| `4-fetch` | To **fetch** is to bring the new files across to your side. | A glass freight train crosses a sea of cloud between two mountain stations. |
| `5-checksum` | A **checksum** is a short fingerprint of a file. Two copies with the same fingerprint are exactly alike. | Two crystals, point to point, cast one set of rings on the observatory floor. |
| `6-restore` | To **restore** is to bring a lost original back from its copy. | At sunrise a stream of rose light rebuilds a waterfront tower. |

## Install

```sh
./install mirror
omarchy theme set mirror
```

Use `omarchy theme bg next` to cross from one world to the other. The focused window border fades from jade to
rose. The icons are `Yaru-prussiangreen-dark`.

## How the wallpapers are made

The C++ programs build both cities, the archive, the rivers, the viaduct, the observatory and the tower from shapes
and light, then trace each pixel through glass, water and haze. Each scene is its own program on one shared
renderer. It mixes the jade and rose light in linear light and traces the glowing trails of the packets that cross
between the two worlds.

[`src/mirror/build.sh`](../../src/mirror/build.sh) reads the colours from
`/usr/share/omarchy/themes/jade-horse/colors.toml`. The [source notes](../../src/mirror/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build mirror
```

The build draws missing PNGs in `~/.cache/omarchy-themes/mirror/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![Two crystals, point to point, over a set of rings](../../docs/images/screensavers/mirror.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the two crystals and their rings from `5-checksum` in braille
dots using the picture's colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Jade Horse theme (MIT, copyright David
Heinemeier Hansson), unchanged: the foreground, the accent and every terminal colour pass their contrast rules on
the background `#142620`. Jade Horse has no Neovim or VS Code files of its own, so, like it, Mirror lets Omarchy
generate them from the palette.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures and screensaver under
[CC BY 4.0](../../LICENSES/CC-BY-4.0.txt). See [CREDITS.md](../../CREDITS.md#mirror) for each picture's source.
