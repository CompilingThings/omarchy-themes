// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/light.h"

static inline float crest(float x) {
    float u = (x - 545) / 465;
    return 203 + u * u * (102 + 42 * u * u);
}
static inline float foot(float x) {
    float u = (x - 536) / 465;
    return 369 + u * u * (108 + 24 * u * u);
}
static float stream(float y) {
    if (y < 413) return 566 - 74 * sm(369, 413, y);
    if (y < 477) return 492 + 153 * sm(413, 477, y);
    return 645 - 166 * sm(477, 563, y);
}
static float widthAt(float y) {
    float rate = (stream(y + .5f) - stream(y - .5f));
    return 24 + .135f * (y - 367) + 37 * sm(401, 370, y) + 3 * fabsf(rate);
}
#include "buffer/range.h"

#include "buffer/town.h"

#include "buffer/water.h"
#include "buffer/wall.h"
#include "buffer/spray.h"
#include "buffer/headlands.h"
static void build_scene() {
    alps::init();
    town::init();
    gorge::init();
    spray::init();
}
static V3 valley(float x, float y) {
    float c = crest(x), b = foot(x);
    V3 col;
    if (y < c) {
        float l = alps::shore(x);
        col = y < l ? alps::sky(x, y) : lake(x, y, l, c);
    } else if (y < b)
        col = wall(x, y, c, b);
    else
        col = river(x, y);
    col = crestline(x, y, c, col);
    col = pylon(x, y, col);
    col = falls(x, y, b, col);
    col = overflow(x, y, c, col);
    col = spray::paint(x, y, col);
    if (y > 335) col = town::paint(x, y, col);
    return gorge::paint(x, y, col);
}
