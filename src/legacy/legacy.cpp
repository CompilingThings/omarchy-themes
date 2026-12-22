// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Legacy, the last tape.
#include "forest.h"
static V3 sky(V3 d) {
    float n = fbm2(d.x * 7, d.y * 20, 5);
    return mix(AMBER * 4, SUN * 5, n) * (.7 + 3 * sq(sat(dot(d, toSun))));
}
static void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    common_surface(pr, h, p, rd, dist, s);
}
#include "aisle.h"
#include "mainframe.h"
#include "hall.h"
#include "spring.h"
static void build_scene() {
    set_camera({0, 2.67, 0}, {0, 5.56f, 20}, 56);
    AMB_SKY = GREEN * v3(1.19, 1.38, 3.28);
    AMB_GND = GREEN * v3(.31, .42, 1.1);
    FOG_AMB = GREEN * v3(.049, .14, .43);
    FOG_S = .010f;
    FOG_H = 80;
    T_FAR = 90;
    AO_DIST = 2.7;
    LIGHT_CUT = .046;
    DENOISE = 1.4;
    EXPOSURE = .98;
    BLOOM = .81;
    VIGN = .62;
    mainframe();
    hall();
    grove();
    undergrowth();
    stream();
    grasses();
    lines();
    epiphytes();
    lamp({-4, 5, 11}, SUN * 17, .6);
    lamp({4.6, 4, 11}, SUN * 16, .7);
    lamp({3, 8, 17}, SUN * 34, .63f);
    lamp({-10, 5, 15}, JADE * 13, .8f);
}
