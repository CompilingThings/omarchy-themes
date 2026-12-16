#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# Remakes the six Runway wallpapers and their contact sheet.
#   build.sh <outdir>                      all six at 3840 x 2160, then sheet.jpg
#   SCENE=2 build.sh <outdir>              only picture 2
#   SCENE=2 WIDTH=960 build.sh <outdir>    a small proof, written as preview2.png
#   SCENE=2 CROP=1200,400,800,600 build.sh <outdir>   a full-size cut-out, as preview2.png
#   SPP=8 ...                              samples per pixel for a proof (finals use the list below)

set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd -- "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT
# The stock Catppuccin colours become linear-light constants.
LC_ALL=C awk -F'"' '
function lin(h,  c) { c = strtonum("0x" h) / 255; return c <= 0.04045 ? c / 12.92 : ((c + 0.055) / 1.055) ^ 2.4 }
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1, a, " ")
    printf "static const V3 %s = {%.6ff, %.6ff, %.6ff};\n", toupper(a[1]),
        lin(substr($2, 2, 2)), lin(substr($2, 4, 2)), lin(substr($2, 6, 2))
}' /usr/share/omarchy/themes/catppuccin/colors.toml > "$tmp/palette.h"

names=(unused queue tower nice fork zombies kill)
samples=(0 20 20 20 20 20 16)
pictures=()
width=${WIDTH:-3840}
for i in {1..6}; do
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    flock "$lock" nice -n 19 g++ -std=c++17 -O3 -ffast-math -fno-math-errno -march=native -fopenmp -w \
        -I"$tmp" "${names[i]}.cpp" -o "$tmp/render" -lpng
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-${samples[i]}}" "${CROP:-}"
done
if [[ -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
