#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 CompilingThings
# SPDX-License-Identifier: MIT

set -euo pipefail
if [[ $# != 1 ]]; then echo "usage: $0 <outdir>" >&2; exit 2; fi
mkdir -p -- "$1"
out=$(realpath -- "$1")
cd "$(dirname -- "$0")"
lock=${OMARCHY_RENDER_LOCK:-$out/cpu.lock}
export OMP_NUM_THREADS=6 OMP_THREAD_LIMIT=6 MAGICK_THREAD_LIMIT=6 MAGICK_TEMPORARY_PATH="$out"
tmp=$(mktemp -d)
trap 'rm -f -- "$tmp/palette.h" "$tmp/islands"; rmdir -- "$tmp"' EXIT
LC_ALL=C awk -F'"' '
BEGIN {
    print "// SPDX-FileCopyrightText: 2026 CompilingThings"
    print "// SPDX-License-Identifier: MIT"
}
/= "#[0-9a-fA-F]{6}"/ {
    split($1,a," ")
    printf "static const V %s=lin(V{",toupper(a[1])
    for (i=2;i<=6;i+=2) printf "0x%s/255.f,",substr($2,i,2)
    print "});"
}' /usr/share/omarchy/themes/everforest/colors.toml > "$tmp/palette.h"
nice -n 19 g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp -I"$tmp" render.cpp -lpng -o "$tmp/islands"
names=(unused silverfall last-watch first-light high-road the-garden sky-lanterns)
pictures=()
if [[ -n ${REVIEW_DIR:-} ]]; then
    mkdir -p -- "$REVIEW_DIR"
    export REVIEW_DIR
fi
for i in {1..6}; do
    target="$out/$i-${names[$i]}.png"
    pictures+=("$target")
    if [[ -n ${SCENE:-} && " $SCENE " != *" $i "* ]]; then continue; fi
    if [[ ${WIDTH:-3840} != 3840 ]]; then target="$out/preview$i.png"; fi
    # Keep optional review crops outside the distribution. ImageMagick
    # reads the finished image once and never modifies its pixels.
    # shellcheck disable=SC2016  # The inner shell expands its own arguments.
    flock "$lock" nice -n 19 bash -eu -c '
        "$@"
        if [[ -n ${REVIEW_DIR:-} && $4 == 3840 ]]; then
            case $3 in
                1) origins="2260+422 2570+890 1490+481 2150+1373";;
                2) origins="717+255 699+945 796+1340 2290+700";;
                3) origins="2130+460 2220+866 2788+610 75+245";;
                4) origins="399+1304 1118+886 2083+1124 2211+308";;
                5) origins="2074+251 2330+742 2291+1342 151+600";;
                6) origins="311+530 516+1080 2500+177 2562+1011";;
            esac
            args=()
            k=0
            for xy in $origins; do
                args+=( "(" +clone -crop "640x464+$xy" +repage -write "$REVIEW_DIR/snip$3-$k.png" +delete ")" )
                k=$((k+1))
            done
            magick "$2" "${args[@]}" -resize 1280x720 "$REVIEW_DIR/view$3.png"
        fi
    ' proof "$tmp/islands" "$target" "$i" "${WIDTH:-3840}" "${SPP:-32}"
done
if [[ -z ${SCENE:-} && ${WIDTH:-3840} == 3840 ]]; then
    flock "$lock" nice -n 19 magick montage "${pictures[@]}" -tile 3x2 -geometry 640x360+0+0 \
        -sampling-factor 4:4:4 -quality 96 "$out/sheet.jpg"
fi
