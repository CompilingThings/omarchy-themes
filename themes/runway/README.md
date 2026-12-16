# Runway

The Linux process scheduler as an airport on a foggy night. The scheduler is the part of the system that decides
which program runs next on the CPU, the chip that does the work. Here every aeroplane is a process (a running
program), the runway is the CPU, and the control tower is the scheduler. Runway uses the colours of Omarchy's
Catppuccin theme, unchanged: its pastels are the taxiway, runway and beacon lights. The window border shades
from taxiway blue to the green of the centre line lamps.

| Wallpaper | Linux word | What it shows |
|---|---|---|
| `1-queue` | the `run queue` is the line of programs that are ready and wait for their turn on the CPU | Aeroplanes nose to tail on a wet taxiway, waiting for the one runway under the board `run queue`. |
| `2-tower` | the scheduler decides which program runs next, and for how long | The control tower from below in the fog: controllers in the lit cab, the beacon sweeping over the field. |
| `3-nice` | `nice` sets how polite a program is: at `nice 19`, the most polite, it lets every other one go first | A small plane holds short at the sign `nice 19` while the big jet `init` rolls past. |
| `4-fork` | `fork` makes a copy of a running program, so one process becomes two | Two identical aeroplanes lift off side by side from twin runways, `cpu 0` and `cpu 1`. |
| `5-zombies` | a zombie is a program that has ended but stays on the list (as `defunct`) until its parent collects it | The boneyard under the moon: dead aeroplanes tagged `defunct`, and the tow tractor `reaper` coming for them. |
| `6-kill` | `kill -9` stops a program at once: it is not asked and cannot refuse | An aeroplane stopped at the red stop bar in the rain, the marshaller's wands crossed, the sign `kill -9`. |

## Install

```sh
./install runway
omarchy theme set runway
```

Use `omarchy theme bg next` to move through the six pictures. The icons are `Yaru-purple`, as in Catppuccin.

## How the wallpapers are made

Nothing here is a photo or a downloaded model. A C++ program builds each scene from plain solids (boxes,
cylinders, spheres, capsules, domes, tubes and shapes cut out by flat planes for wings and fins), and then
follows the light. Every lamp casts its own shadows and glows in the fog; landing lamps, floodlights, headlamps
and the tower beacon throw shafts through it. An aeroplane is a few hundred parts: fuselage, wings with drooping
flaps, engines with fan blades, landing gear, red, green and white position lamps. Its windows, doors, panel
lines and coloured tail are computed from where a point lies on it. The ground is computed too: asphalt and
concrete with cracks, joints, worn paint and tyre rubber, all of it wet, with standing water in the low places.
The glass is real glass, so the tower cab and the tractor cab have people inside. The signs use an alphabet drawn
in the same code and follow airport custom: yellow on black, black on yellow, white on red. The rain in `6-kill`
is thousands of thin streaks plus rings on the puddles. All words on the signs and aeroplanes are made up; no
real airport or airline is shown. Each pixel is the mean of 16 to 20 samples, and a filter that follows the edges
removes the grain that is left.

[`src/runway/build.sh`](../../src/runway/build.sh) reads the colours from
`/usr/share/omarchy/themes/catppuccin/colors.toml`. The [source notes](../../src/runway/README.md)
list the tools and explain each file. To rebuild from the repository root, run

```sh
src/build runway
```

The build draws any missing PNGs in `~/.cache/omarchy-themes/runway/src/`.
[`src/photowall.py`](../../src/photowall.py) adds the labels from [`wallpapers.json`](wallpapers.json)
in the bottom right corner and saves six 3840 × 2160 JPEGs. The first picture also becomes `preview.png`.

## Screensaver

![The Runway screensaver](../../docs/images/screensavers/runway.png)

[`src/asciiart.py`](../../src/asciiart.py) redraws the small plane from `3-nice` in braille characters using the
theme's colours: the plane with its green tail, waiting beside the lit sign `nice 19`. The installer copies
`screensaver.txt` with the theme. Set up [extras/screensaver](../../extras/screensaver/README.md) to see the
picture animate in Omarchy.

## Credits and licences

The palette and the icon theme come from [Omarchy](https://github.com/omacom/omarchy)'s Catppuccin theme, and
`neovim.lua` and `vscode.json` are Catppuccin's own, unchanged (MIT, copyright David Heinemeier Hansson). Every colour
passes the contrast check (4.5:1 on the background), so none was changed.
CompilingThings shares the code under the [MIT licence](../../LICENSE)
and the pictures and screensaver under [CC BY 4.0](../../LICENSES/CC-BY-4.0.txt).
See [CREDITS.md](../../CREDITS.md#runway) for each picture's source.
