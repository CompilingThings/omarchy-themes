#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# build.sh <outdir> renders the six Ping wallpapers. Set SCENE=1 through 6 to select one.
# WIDTH, SPP, CROP=x,y,w,h, RENDER_THREADS and OMARCHY_RENDER_LOCK are optional.
# PALETTE overrides the location of the stock Hackerman colours.

set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
if [[ -n ${SCENE:-} && ! $SCENE =~ ^[1-6]$ ]]; then
    echo "SCENE must be between 1 and 6" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
lock=$(realpath -m -- "${OMARCHY_RENDER_LOCK:-$out/cpu.lock}")
palette=$(realpath -- "${PALETTE:-/usr/share/omarchy/themes/hackerman/colors.toml}")
cd -- "$(dirname -- "$0")"
threads=${RENDER_THREADS:-6}
export OMP_NUM_THREADS=$threads OMP_THREAD_LIMIT=$threads
tmp=$(mktemp -d "$out/.build-XXXXXXXX")
export TMPDIR=$tmp MAGICK_THREAD_LIMIT=$threads MAGICK_TEMPORARY_PATH="$out"
trap 'rm -f -- "$tmp/palette.h" "$tmp/render" "$tmp/water.o"; rmdir -- "$tmp"' EXIT
names=(unused ping echo hops flood timeout localhost)
samples=(0 32 32 32 32 32 32)
pictures=()
width=${WIDTH:-3840}

# Convert the stock colours to linear light.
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

for i in {1..6}; do
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    compiler=(g++ -std=c++17 -O3 -ffast-math -fno-math-errno -march=native -fopenmp -fno-strict-aliasing -I"$tmp")
    sources=("${names[i]}.cpp")
    if [[ $i == 6 ]]; then
        # Compile the foreground separately to preserve the lighting pass's floating-point evaluation order.
        flock "$lock" nice -n 19 "${compiler[@]}" -DPING_WATER_PASS -c localhost.cpp -o "$tmp/water.o"
        sources+=("$tmp/water.o")
    fi
    flock "$lock" nice -n 19 "${compiler[@]}" "${sources[@]}" -o "$tmp/render" -lpng
    if [[ ${COMPILE_ONLY:-0} == 1 ]]; then continue; fi
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-${samples[i]}}" "${CROP:-}"
done
if [[ -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} && ${COMPILE_ONLY:-0} != 1 ]]; then
    if command -v magick >/dev/null; then
        flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
            -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
    else
        echo "ImageMagick unavailable, skipped sheet.jpg" >&2
    fi
fi
