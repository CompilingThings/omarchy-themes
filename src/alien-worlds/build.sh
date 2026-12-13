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

export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/render"; rmdir -- "$tmp"' EXIT
# Turn the stock sRGB hex triplets into named vector constants.
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1, a, " ")
    printf "static const V %s = {", toupper(a[1])
    for (i = 2; i <= 6; i += 2) printf "0x%s / 255.f, ", substr($2, i, 2)
    print "0};"
}' /usr/share/omarchy/themes/ethereal/colors.toml > "$tmp/palette.h"

files=(unused ringed-giant ice-canyon crystal-field two-sun-desert mushroom-forest ocean-world)
sources=(unused giant canyon crystal desert forest ocean)
pictures=()
# Share the CPU with the other theme builds, including for small proofs.
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
for i in {1..6}; do
    target="$out/$i-${files[$i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    width=${WIDTH:-3840}
    if [[ $width != 3840 ]]; then target="$out/preview$i.png"; fi
    nice -n 19 gcc -std=gnu11 -O3 -ffast-math -march=native -fopenmp -I"$tmp" \
        -DWORLD="\"${sources[$i]}.h\"" render.c -o "$tmp/render" -lm -lpng
    flock "$lock" nice -n 19 "$tmp/render" "$target" "$width" "${SPP:-32}"
done

if [[ -z ${SCENE:-} && ${WIDTH:-3840} == 3840 ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
