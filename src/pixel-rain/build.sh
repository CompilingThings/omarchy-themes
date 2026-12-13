#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

set -euo pipefail
if [[ $# != 1 || ! ${SCENE:-1} =~ ^[1-6]$ ]]; then
    echo "usage: [SCENE=1..6] [PREVIEW=1] $0 <outdir>" >&2
    exit 2
fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd "$(dirname -- "$0")"

export MAGICK_THREAD_LIMIT=4 MAGICK_TEMPORARY_PATH="$out" OMP_THREAD_LIMIT=4
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
tmp=$(mktemp -d "$out/.build-XXXXXX")
trap 'rm -f -- "$tmp/stock.h" "$tmp"/draw[1-6]; rmdir -- "$tmp"' EXIT
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1,key," ")
    if (key[1]=="accent") next
    printf "colors[%s] = {0x%s,0x%s,0x%s};\n", toupper(key[1]),substr($2,2,2),substr($2,4,2),substr($2,6,2)
}' /usr/share/omarchy/themes/tokyo-night/colors.toml > "$tmp/stock.h"

scenes=(unused street roofs rail port alley window)
for i in {1..6}; do
    if [[ -n ${SCENE:-} && $SCENE != "$i" ]]; then continue; fi
    nice -n 19 g++ -std=c++17 -O2 -Wall -Wextra -I"$tmp" \
        -DSCENE_FILE="\"${scenes[i]}.h\"" -DSCENE_FUNC="${scenes[i]}" render.cpp -o "$tmp/draw$i" -lpng
done

# Compile outside the lock. Run all drawing and sheet assembly in the same
# low-priority critical section, drawing only one picture at a time.
flock "$lock" nice -n 19 bash -eu -s -- "$tmp" "$out" <<'DRAW'
tmp=$1
out=$2
names=(unused rain-market high-wires night-express still-tide fire-escape lamplight)
imgs=()
for i in {1..6}; do
    [[ -x "$tmp/draw$i" ]] || continue
    if [[ ${PREVIEW:-0} == 1 ]]; then
        "$tmp/draw$i" "$out/preview$i.png" \
            "$out/crop$i.png" "${CROP_X:-320}" "${CROP_Y:-180}"
    else
        img="$out/$i-${names[i]}.png"
        "$tmp/draw$i" "$img"
        imgs+=("$img")
    fi
done
if [[ ${#imgs[@]} == 6 ]]; then
    magick \( "${imgs[@]:0:3}" -sample 640x360 +append \) \
           \( "${imgs[@]:3:3}" -sample 640x360 +append \) \
           -append -sampling-factor 4:4:4 -quality 98 "$out/sheet.jpg"
fi
DRAW
