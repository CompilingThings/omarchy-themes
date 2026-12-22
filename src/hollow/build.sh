#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

# Hollow: six views of a limestone cavern and its hidden lake in Omarchy's
# Anduril Bluechip colours.
# Usage: build.sh <outdir>   (SCENE="1 3", WIDTH=960, SPP=4 for proofs)
set -euo pipefail
if [[ $# != 1 ]]; then echo "usage: $0 <outdir>" >&2; exit 2; fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
threads=${RENDER_THREADS:-6}
palette=${PALETTE:-/usr/share/omarchy/themes/anduril-bluechip/colors.toml}
export OMP_NUM_THREADS=$threads OMP_THREAD_LIMIT=$threads MAGICK_THREAD_LIMIT=$threads MAGICK_TEMPORARY_PATH="$out"
names=(unused skylight-fall mushroom-shore root-curtain still-lake fern-island deep-passage)
tmp=$(mktemp -d -p "$out")
trap 'rm -f -- "$tmp/palette.h" "$tmp/hollow"; rmdir -- "$tmp"' EXIT
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
    print "namespace stock {"
}
/^[a-z_]+ = "#[0-9a-fA-F]{6}"/ {
    split($1,a," ")
    printf "static const V %s=lin(V{",toupper(a[1])
    for (i=2;i<=6;i+=2) printf "0x%s/255.f,",substr($2,i,2)
    print "});"
}
END { print "}" }' "$palette" > "$tmp/palette.h"
flock "$lock" nice -n 19 g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -I"$tmp" render.cpp -lpng -o "$tmp/hollow"
pictures=()
for i in {1..6}; do
    target="$out/$i-${names[$i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && " $SCENE " != *" $i "* ]]; then continue; fi
    if [[ ${WIDTH:-3840} != 3840 ]]; then target="$out/preview$i.png"; fi
    flock "$lock" nice -n 19 "$tmp/hollow" "$target" "$i" "${WIDTH:-3840}" "${SPP:-32}"
done
if [[ -z ${SCENE:-} && ${WIDTH:-3840} == 3840 ]] && command -v magick >/dev/null; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
