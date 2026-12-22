#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# Build all six pictures or set SCENE to 1 through 6. WIDTH and CROP select previews.

set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
palette=$(realpath -- "${PALETTE:-/usr/share/omarchy/themes/jade-horse/colors.toml}")
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd -- "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
threads=${RENDER_THREADS:-6}
width=${WIDTH:-3840}
export WIDTH=$width
export OMP_NUM_THREADS=$threads OMP_THREAD_LIMIT=$threads MAGICK_THREAD_LIMIT=$threads MAGICK_TEMPORARY_PATH="$out"
if [[ -n ${SCENE:-} && ! $SCENE =~ ^[1-6]$ ]]; then
    echo "SCENE must be 1 through 6" >&2
    exit 2
fi
tmp=$(mktemp -d "$out/.build.XXXXXXXX")
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT
# Convert Jade Horse from sRGB to linear light.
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

names=(unused mirror sync delta fetch checksum restore)
samples=(0 40 32 32 32 32 32)
pictures=()
for i in {1..6}; do
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    flock "$lock" nice -n 19 g++ -std=c++17 -O3 -ffast-math -fno-math-errno -march=native -fopenmp \
        -I"$tmp" "${names[i]}.cpp" -o "$tmp/render" -lpng
    if [[ ${COMPILE_ONLY:-0} == 1 ]]; then continue; fi
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-${samples[i]}}" "${CROP:-}"
done

if [[ -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} && ${COMPILE_ONLY:-0} != 1 ]] && command -v magick >/dev/null; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
