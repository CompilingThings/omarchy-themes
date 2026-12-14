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
tmp=$(mktemp -d "$out/.labzero.XXXXXXXX")
trap 'rm -f -- "$tmp"/{palette.h,palette.json,draw}; rmdir -- "$tmp"' EXIT
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
palette=${PALETTE:-}
if [[ -z $palette || ! -f $palette ]]; then
    palette="$tmp/palette.json"
    python3 palette.py > "$palette"
fi
python3 - "$palette" <<'PY' > "$tmp/palette.h"
import json,sys
print('// SPDX-FileCopyrightText: 2026 CompilingThings')
print('// SPDX-License-Identifier: MIT')
for name,value in json.load(open(sys.argv[1]))['colors'].items():
    print('constexpr C',name.upper(),'{' + ','.join(f'{v}/255.' for v in bytes.fromhex(value[1:])) + '};')
PY
names=(unused chase rabbit-hole down-the-hole warren lab from-zero)
crops=(unused 960x1000+800+520 900x800+1500+450 800x1160+1950+400 560x700+2440+540 1000x1250+2050+150 560x820+600+830)
pictures=()
flags=$(pkg-config --cflags --libs cairo libpng)
read -r -a pkg_flags <<< "$flags"
for i in {1..6}; do
    file="$out/$i-${names[$i]}.png"
    pictures+=("$file")
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    width=${WIDTH:-3840}
    samples=7
    if [[ $i == 5 ]]; then samples=8; fi
    if [[ $i == 6 ]]; then samples=6; fi
    if [[ $width != 3840 ]]; then file="$out/preview$i.png"; samples=2; fi
    if [[ -n ${CROP:-} ]]; then file="$out/crop$i.png"; samples=3; fi
    nice -n 19 g++ -std=c++20 -O"${OPT:-3}" -fopenmp -I"$tmp" -DSCENE_ID="$i" \
        -DSOURCE="\"${names[$i]}.h\"" render.cpp -o "$tmp/draw" "${pkg_flags[@]}"
    flock "$lock" nice -n 19 "$tmp/draw" "$file" "$width" "${SS:-$samples}" "${CROP:-}"
    if [[ -z ${CROP:-} && $width == 3840 ]]; then
        mkdir -p -- "$out/crops"
        flock "$lock" nice -n 19 magick "$file" -crop "${crops[$i]}" +repage \
            -define png:exclude-chunks=date,time "$out/crops/${file##*/}"
    fi
done
if [[ -z ${CROP:-} && ${WIDTH:-3840} == 3840 && ( -z ${SCENE:-} || $SCENE == sheet ) ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
