# Ping

A **ping** is a tiny “Are you there?” sent to another computer. On this dark ocean
planet, green asks and blue answers. Look for the spot where two waves cross.
In the first picture you can see it from orbit. In the second you're down in the harbour.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-ping` | A **ping** checks whether another computer will answer. | One green ring spreads from the tall spire. Smaller blue rings spread from the islands. |
| `2-echo` | The **echo** is the answer. | A blue wave breaks through the green one as the round aerial lights up. |
| `3-hops` | **Hops** are the stops a message makes at machines along the way. | The number on the towers is the time to live (TTL). It starts at 64 here and drops by one at each hop. At zero the message goes no further. |
| `4-flood` | A **flood** is far too many pings at once. | Waves rise higher than the walls on both sides of the fortress. |
| `5-timeout` | A **timeout** means no answer came before the wait ended. | A green ripple reaches the broken dish under the moon. The water behind it stays dark. |
| `6-localhost` | **Localhost** is your own computer. Try `ping 127.0.0.1`. | At sunrise both colours circle the same little house. |

## Install

```sh
./install ping
omarchy theme set ping
```

Use `omarchy theme bg next` to follow the signal home. The focused window border
fades from green to cyan. The icons are `Yaru-prussiangreen`.

## How the wallpapers are made

A C++ ray tracer raises the surface of the sea along each ring. In Flood it also
pushes the water sideways so the waves curl over. In Localhost it turns the waves
around to bring the answer back to the cabin.

[`src/ping/build.sh`](../../src/ping/build.sh) reads the colours from
`/usr/share/omarchy/themes/hackerman/colors.toml`. The [source notes](../../src/ping/README.md)
list the tools and explain how to draw a single scene. To rebuild the set from the repository root, run

```sh
src/build ping
```

The build draws missing PNGs in `~/.cache/omarchy-themes/ping/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
and saves six 3840 × 2160 JPEGs. The first picture also supplies `preview.png`.

## Screensaver

![A green ring crossing smaller waves around the islands](../../docs/images/screensavers/ping.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the rings from `1-ping` in braille dots
using the theme colours. The installer copies `screensaver.txt` with the theme. Follow the
[screensaver instructions](../../extras/screensaver/README.md) to see it animate in Omarchy.

## Credits and licences

The palette comes from [Omarchy](https://github.com/omacom/omarchy)'s Hackerman theme.
The terminal colours pass the contrast checks unchanged. The files `neovim.lua` and
`vscode.json` come unchanged from Hackerman (MIT, copyright David Heinemeier Hansson).
CompilingThings shares the code under the [MIT licence](../../LICENSE) and the pictures
and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#ping) for each picture's source.
