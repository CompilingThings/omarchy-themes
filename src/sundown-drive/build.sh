#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

set -euo pipefail
if [[ $# != 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd "$(dirname -- "$0")"

lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT

# Decode the stock palette into linear radiance before shading.
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
function linear(c) {
    c=strtonum("0x" c)/255
    return c<=0.04045 ? c/12.92 : ((c+0.055)/1.055)^2.4
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1, a, " ")
    printf "constexpr V %s(%.12g,%.12g,%.12g);\n", toupper(a[1]), linear(substr($2,2,2)), linear(substr($2,4,2)), linear(substr($2,6,2))
}' /usr/share/omarchy/themes/retro-82/colors.toml > "$tmp/palette.h"

names=(unused neon-grid-valley sunset-sea chrome-mountains night-highway city-on-the-horizon road-into-the-stars)
sources=(unused valley sea chrome highway city orbit)
pictures=()
for i in {1..6}; do
    target="$out/$i-${names[$i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    w=${WIDTH:-3840}
    if [[ $w != 3840 ]]; then target="$out/preview$i.png"; fi
    nice -n 19 g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -I"$tmp" \
        -DSCENE_FILE="\"${sources[$i]}.h\"" render.cpp -o "$tmp/render" -lpng
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$w" "${SPP:-32}"
done
if [[ -z ${SCENE:-} && ${WIDTH:-3840} == 3840 || ${SCENE:-} == sheet ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -depth 8 -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
