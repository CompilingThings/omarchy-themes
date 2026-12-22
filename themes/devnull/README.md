# Devnull

Every Linux system has a file called `/dev/null`. Anything you send there
disappears for good. In Devnull a whole city of machines feeds one black hole.
Follow the blue streams up from the rooftops and watch them turn to fire.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-devnull` | **Devnull** is how people say `/dev/null`, the file that swallows everything you write to it. | The building on the left has the address on its wall. A band of light crosses the dark centre of the disc. |
| `2-redirect` | To **redirect** is to send a program’s output somewhere else. In a shell, `> /dev/null` sends it down the drain. | The `>` on the valve points towards the pipe that takes the stream away. |
| `3-silence` | **Silence** means nothing you sent ever comes back. | One screen still glows in the flooded hall. Its last line of light goes straight up through the roof. |
| `4-horizon` | The event **horizon** is the last line anything can cross. Once inside, even light can’t get out. | Follow the rails to the bend where the first wagons come apart in threads of light. |
| `5-discard` | To **discard** something is to throw it away on purpose. | Cranes load the bridges at dusk. The cargo rises from three points on the bay. |
| `6-void` | A **void** is an empty space. Read from `/dev/null` and you get nothing, without waiting. | The city forms a ring. Every tower points into the empty middle. |

## Install

```sh
./install devnull
omarchy theme set devnull
```

Use `omarchy theme bg next` to follow the journey. The focused window border
runs from the orange of the disc to the pale blue of the streams. The icon
theme is `Yaru-dark`.

## How the wallpapers are made

The first scene traces the paths of light as they bend around the hole.
That’s why you can see the far side of the flat disc arching over the top.
The train and the threads that peel away from it follow the same curve.
In the last view the renderer wraps whole city districts around an ellipse.

The [C++ source notes](../../src/devnull/README.md) cover each scene and its
build tools. [The build script](../../src/devnull/build.sh) reads Starship’s
colours from `/usr/share/omarchy/themes/starship/colors.toml`. From the
repository root, run

```sh
src/build devnull
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/devnull/src/`.
[photowall.py](../../src/photowall.py) adds the labels from
[wallpapers.json](wallpapers.json) and saves six 3840 × 2160 JPEGs.
The first picture also supplies `preview.png`.

## Screensaver

![A burning disc wraps around a black hole](../../docs/images/screensavers/devnull.png)

[asciiart.py](../../src/asciiart.py) draws the disc from `1-devnull` in
braille dots using the picture’s colours. The installer copies
`screensaver.txt` with the theme. Follow the [screensaver instructions](../../extras/screensaver/README.md)
to see it move in Omarchy.

## Credits and licences

The colours come unchanged from [Omarchy](https://github.com/omacom/omarchy)’s
Starship theme (MIT, copyright David Heinemeier Hansson). All terminal colours
and the accent exceed 4.5:1 contrast against the background. Like Starship,
Devnull lets Omarchy generate the Neovim and VS Code themes from the palette.

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the
pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#devnull) for each picture’s source.
