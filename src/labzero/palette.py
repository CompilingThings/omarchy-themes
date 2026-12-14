# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

"""Derive the LabZero theme spec from the four inks in the landing page."""
import colorsys
import json
import re
import sys
from pathlib import Path

# Keep the four original inks here too, so a checkout can build offline.
inks = dict(bg='0b0d10', fg='f2efe8', accent='8fd3ff', ear='e4b1ad')
if len(sys.argv) > 1:
    css = Path(sys.argv[1]).read_text()
    inks = {key: re.search(r'--' + key + r': #([0-9a-f]{6});', css)[1] for key in inks}


def mix(x, y, t):
    return tuple(a * (1-t) + b*t for a, b in zip(x, y))


def turn(x, degrees, chroma, light):
    h, l, s = colorsys.rgb_to_hls(*x)
    return colorsys.hls_to_rgb((h+degrees/360) % 1, l*light, s*chroma)


def hexcode(rgb):
    return '#' + bytes(round(x * 255) for x in rgb).hex()


bg, fg, ice, ear = [tuple(v/255 for v in bytes.fromhex(ink)) for ink in inks.values()]
slate = mix(ice, fg, .40)
dark = tuple(x*.70 for x in bg)
colors = dict(
    accent=ice, selection=mix(bg, ice, .26), muted=mix(bg, slate, .54),
    background=bg, dark_background=dark, darker_background=mix(dark, bg, -.55),
    lighter_background=mix(bg, ice, .08),
    foreground=fg, dark_foreground=mix(bg, slate, .58), light_foreground=mix(bg, slate, .89),
    bright_foreground=turn(fg, 0, 1, 1.036),
    red=turn(ear, -4, 1.07, .905), orange=turn(ear, 21, .92, .925),
    yellow=turn(ear, 40, .91, .998), green=turn(ice, -63, .32, .905),
    cyan=turn(ice, -21, .49, .928), blue=turn(ice, 9, .82, .965),
    magenta=turn(ear, -48, .80, .974), brown=turn(ear, 21, .45, .713),
    bright_red=ear, bright_blue=ice,
)
for hue in ['yellow', 'green', 'cyan', 'magenta']:
    colors['bright_'+hue] = mix(colors[hue], fg, .365)
c = {k: hexcode(v) for k, v in colors.items()}
print(json.dumps(dict(
    about=['LabZero', 'Silkscreen, blue traces and a rabbit in the via.'], colors=c,
    border2=c['foreground'], inactive=c['lighter_background'][1:]+'cc',
    border_note='a trace fading into cream silkscreen',
    glow_note='A blue halo like the plated rim of an open via',
    alpha_note='Keep the circuit board faintly visible through the terminal',
    icons='Yaru-blue', control_border='accent'), indent=2))
