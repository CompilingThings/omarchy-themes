#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# Remakes the six Zombie wallpapers and their contact sheet.
#   build.sh <outdir>                      all six at 3840 x 2160, then sheet.jpg
#   SCENE=2 build.sh <outdir>              only picture 2
#   SCENE=2 WIDTH=960 build.sh <outdir>    a small proof, written as preview2.png
#   SCENE=2 CROP=1200,400,800,600 build.sh <outdir>   a full-size cut-out, as preview2.png
#   SPP=8 ...                              samples per pixel for a proof (finals use the list below)
#   RENDER_THREADS=16 ...                  threads to render with (default 6)
#   PALETTE=/path/colors.toml ...          the stock Last Horizon colours, if Omarchy is not installed here
# The sheet needs ImageMagick; without it the six pictures are still made.

set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd -- "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
threads=${RENDER_THREADS:-6}
palette=${PALETTE:-/usr/share/omarchy/themes/last-horizon/colors.toml}
export OMP_NUM_THREADS=$threads OMP_THREAD_LIMIT=$threads MAGICK_THREAD_LIMIT=$threads MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT
# The stock Last Horizon colours become linear-light constants.
LC_ALL=C awk -F'"' '
function hx(s,  i, v) { v = 0; s = tolower(s); for (i = 1; i <= length(s); i++) v = v * 16 + index("0123456789abcdef", substr(s, i, 1)) - 1; return v }
function lin(h,  c) { c = hx(h) / 255; return c <= 0.04045 ? c / 12.92 : ((c + 0.055) / 1.055) ^ 2.4 }
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F][0-9a-fA-F][0-9a-fA-F][0-9a-fA-F][0-9a-fA-F][0-9a-fA-F]"/ {
    split($1, a, " ")
    printf "static const V3 %s = {%.6ff, %.6ff, %.6ff};\n", toupper(a[1]),
        lin(substr($2, 2, 2)), lin(substr($2, 4, 2)), lin(substr($2, 6, 2))
}' "$palette" > "$tmp/palette.h"

names=(unused zombie defunct orphan init reap exit)
samples=(0 32 32 32 32 32 32)
pictures=()
width=${WIDTH:-3840}
if [[ -n ${SCENE:-} && ! $SCENE =~ ^[1-6]$ ]]; then
    echo "SCENE must be 1 to 6" >&2
    exit 2
fi
for i in {1..6}; do
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    flock "$lock" nice -n 19 g++ -std=c++17 -O3 -ffast-math -fno-math-errno -march=native -fopenmp -fno-strict-aliasing \
        -I"$tmp" "${names[i]}.cpp" -o "$tmp/render" -lpng
    if [[ ${COMPILE_ONLY:-0} == 1 ]]; then continue; fi
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-${samples[i]}}" "${CROP:-}"
done
if [[ ${COMPILE_ONLY:-0} != 1 && -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} ]]; then
    if command -v magick > /dev/null; then
        flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
            -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
    else
        echo "no ImageMagick here: sheet.jpg not made" >&2
    fi
fi
