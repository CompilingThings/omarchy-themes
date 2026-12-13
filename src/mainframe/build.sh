#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

set -euo pipefail
if [[ $# -ne 1 ]]; then
    echo "usage: $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd "$(dirname -- "$0")"
export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
tmp=$(mktemp -d "$out/.build-XXXXXXXX")
trap 'rm -f -- "$tmp/palette.h" "$tmp/render" "$tmp/frame.png" "$tmp/sheet.jpg"; rmdir -- "$tmp"' EXIT

# Decode the stock swatches to scene-linear RGB before doing any mixing.
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9A-Fa-f]{6}"/ {
    split($1,key," ")
    printf "static const V %s = {", toupper(key[1])
    for (i=2; i<=6; i+=2) {
        x = strtonum("0x" substr($2,i,2))/255
        printf "%.12g, ", x<=0.04045 ? x/12.92 : ((x+0.055)/1.055)^2.4
    }
    print "0};"
}' /usr/share/omarchy/themes/hackerman/colors.toml > "$tmp/palette.h"

headers=(_ city circuit hall globe tunnel monolith)
names=(_ data-city circuit-valley server-hall orbital-network data-tunnel terminal-monolith)
images=()
width=${WIDTH:-3840}
case ${SCENE:-} in
    ''|[1-6]|sheet) ;;
    *) echo "SCENE must be 1 to 6 or sheet" >&2; exit 2 ;;
esac
for n in {1..6}; do
    path="$out/$n-${names[n]}.png"
    images+=("$path")
    if [[ -n ${SCENE:-} && $SCENE != "$n" ]]; then continue; fi
    if [[ $width != 3840 ]]; then path="$out/preview$n.png"; fi
    if [[ -n ${CROP:-} ]]; then path="$out/crop$n.png"; fi
    nice -n 19 gcc -std=gnu11 -O3 -ffast-math -fno-math-errno -march=native -fopenmp -I"$tmp" \
        -DWORLD="\"${headers[n]}.h\"" render.c -o "$tmp/render" -lm -lpng
    # Keep the previous picture intact until its replacement is complete.
    echo "Rendering $path" >&2
    flock "$lock" nice -n 19 "$tmp/render" "$tmp/frame.png" "$width" "${SPP:-32}" "${CROP:-}"
    mv -f -- "$tmp/frame.png" "$path"
done
if [[ ( -z ${SCENE:-} || $SCENE == sheet ) && $width == 3840 && -z ${CROP:-} ]]; then
    flock "$lock" nice -n 19 magick montage "${images[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -strip -sampling-factor 4:4:4 -quality 97 "$tmp/sheet.jpg"
    mv -f -- "$tmp/sheet.jpg" "$out/sheet.jpg"
fi
