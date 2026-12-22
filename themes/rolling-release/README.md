# Rolling Release

A **rolling release** is a Linux system that gets small updates as they’re ready.
On Arch and Omarchy you keep the system you have and update it as you go.
There’s no big new version to wait for.

Here the whole world lives off a sea of glowing packages. Each glass crate
holds software. Look for the little tower under the curl of the first wave,
then find it again when the boats come home.

| Wallpaper | What the word means | What to look for |
|---|---|---|
| `1-rolling-release` | In a **rolling release**, updates keep coming. | A crate marked `PKG` rides the wave into port. |
| `2-upstream` | **Upstream** is where people first make the software you use. | Streams from separate springs join under the rope bridges. |
| `3-sync` | To **sync** is to bring your list of available packages in step with the server’s. | Two whirlpools meet at the lighthouse. |
| `4-unpack` | To **unpack** is to open a downloaded package and take out its files. | A garden of clockwork flowers unfolds on the quay. |
| `5-bleeding-edge` | **Bleeding-edge** software is so new it may still have rough spots. | A ship sails along the very edge of a waterfall. |
| `6-up-to-date` | **Up to date** means you’ve installed all the latest updates. There’s nothing left to do. | The sea is calm. The city has grown overnight. |

## Install

```sh
./install rolling-release
omarchy theme set rolling-release
```

Use `omarchy theme bg next` to follow the tide. The focused window border
fades from the teal of the wave to the gold of the sun. The icons are `Yaru-sage`.

## How the wallpapers are made

The C++ programs trace light through the harbour and draw the glass crates
along the paths of the currents. The water reflects the boats and buildings.
In the first picture the crates ride a folding sheet of water. In the third
they spiral around the lighthouse.

[`src/rolling-release/build.sh`](../../src/rolling-release/build.sh) reads
`/usr/share/omarchy/themes/everforest/colors.toml`. The [source notes](../../src/rolling-release/README.md)
list the tools and explain how to draw one scene. To rebuild the set from
the repository root, run

```sh
src/build rolling-release
```

The build draws missing PNGs in `~/.cache/omarchy-themes/rolling-release/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from
[`wallpapers.json`](wallpapers.json) and saves six 3840 × 2160 JPEGs.
The first picture also supplies `preview.png`.

## Screensaver

![A ship under full sail on the lip of a waterfall](../../docs/images/screensavers/rolling-release.png)

[`src/asciiart.py`](../../src/asciiart.py) draws the ship from `5-bleeding-edge`
in braille dots using the picture’s colours. The installer copies `screensaver.txt`
with the theme. Follow the [screensaver instructions](../../extras/screensaver/README.md)
to see it animate in Omarchy.

## Credits and licences

The palette and the unchanged `neovim.lua` and `vscode.json` presets come from
[Omarchy](https://github.com/omacom/omarchy)’s Everforest theme (MIT, copyright
David Heinemeier Hansson). Two greys fall below 4.5:1 on the background.
Each uses the first lighter shade at the same hue and saturation that passes.
Muted goes from `#475258` to `#909ea5` (4.52:1) and dark foreground from
`#4f585e` to `#929da4` (4.50:1).

CompilingThings shares the code under the [MIT licence](../../LICENSE) and the
pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#rolling-release) for each picture’s source.
