#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# Build the six Buffer wallpapers, or set SCENE to a number from 1 to 6.
# For a proof use WIDTH=960 SPP=4 or CROP=1200,400,800,600.
set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
palette=$(realpath -- "${PALETTE:-/usr/share/omarchy/themes/nord/colors.toml}")
cd -- "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
threads=${RENDER_THREADS:-6}
case ${SCENE:-} in
    ""|[1-6]) ;;
    *) echo "SCENE must be a number from 1 to 6" >&2; exit 2 ;;
esac
export OMP_NUM_THREADS=$threads OMP_THREAD_LIMIT=$threads
width=${WIDTH:-3840}
if ! [[ $width =~ ^[1-9][0-9]*$ && ${SPP:-32} =~ ^[1-9][0-9]*$ && $threads =~ ^[1-9][0-9]*$ ]] || ((width < 2)); then
    echo "Use a width of at least 2 and positive integer counts for samples and threads" >&2
    exit 2
fi
if [[ -n ${CROP:-} ]]; then
    if ! [[ $CROP =~ ^([0-9]+),([0-9]+),([0-9]+),([0-9]+)$ ]]; then
        echo "Expected CROP=x,y,width,height" >&2
        exit 2
    fi
    x=$((10#${BASH_REMATCH[1]}))
    y=$((10#${BASH_REMATCH[2]}))
    w=$((10#${BASH_REMATCH[3]}))
    h=$((10#${BASH_REMATCH[4]}))
    if ((w == 0 || h == 0 || x + w > width || y + h > width * 9 / 16)); then
        echo "Crop must be inside the picture" >&2
        exit 2
    fi
fi
tmp=$(mktemp -d "$out/.build.XXXXXXXX")
export TMPDIR="$tmp" MAGICK_TEMPORARY_PATH="$out" MAGICK_THREAD_LIMIT=$threads
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT

# Convert the Nord palette to linear light.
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

names=(unused buffer write queue flush overflow empty)
samples=(0 32 32 32 32 32 32)
pictures=()
for i in {1..6}; do
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    flock "$lock" nice -n 19 g++ -std=c++17 -O3 -ffast-math -fno-math-errno -march=native -fopenmp -fno-strict-aliasing \
        -I"$tmp" "${names[i]}.cpp" -o "$tmp/render" -lpng
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-${samples[i]}}" "${CROP:-}"
done

if [[ -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} ]]; then
    if command -v magick > /dev/null; then
        flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
            -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
    else
        echo "no ImageMagick here: sheet.jpg not made" >&2
    fi
fi
