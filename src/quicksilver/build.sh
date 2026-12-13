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
cd -- "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1, a, " ")
    printf "static const V %s(", toupper(a[1])
    for (i=2; i<=6; i+=2) printf "linear(0x%s/255.f)%s", substr($2,i,2), i==6?");\n":","
}' /usr/share/omarchy/themes/matte-black/colors.toml > "$tmp/palette.h"

names=(unused quicksilver refraction gyroid silk balance fission)
source=(unused knot glass gyroid ribbons rings magma)
pictures=()
width=${WIDTH:-3840}
for i in {1..6}; do
    target="$out/$i-${names[i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    if [[ $width != 3840 || -n ${CROP:-} ]]; then target="$out/preview$i.png"; fi
    nice -n 19 g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -I"$tmp" \
        -DWORLD="\"${source[i]}.h\"" -DSCENE_NS="${source[i]}" render.cpp -o "$tmp/render" -lpng
    count=32
    if [[ $i == 1 || $i == 5 ]]; then count=64; fi
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-$count}" "${CROP:-}"
done
if [[ -z ${SCENE:-} && $width == 3840 && -z ${CROP:-} ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 97 "$out/sheet.jpg"
fi
