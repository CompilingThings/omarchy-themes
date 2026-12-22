// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Segfault — the instant a bus tries to reach the other side.
static constexpr float BLOOM_PROFILE[] = {.01f, .035f, .085f, .144f, .162f, .18f, .14f, .092f, .052f};
#include "fault/common.h"
static const Axes GRID = {norm({1, 0, -.34f}), Y, norm({.34f, 0, 1})};

// Offset and width of the fault in plan view, in metres.
struct Cut {
    float z, x, r;
};
static const Cut rift[] = {{0, -36, 39},    {51, -8, 43},    {80, 6, 45},     {106, 12, 52},
                           {149, -8, 45},   {179, -23, 57},  {212, -28, 56},  {286, 50, 52},
                           {330, 45, 46},   {396, 3, 52},    {445, 17, 52},   {486, -9, 46},
                           {602, 142, 56},  {674, 92, 41},   {772, 133, 51},  {890, 92, 39},
                           {1300, 114, 61}, {1710, 235, 59}, {2300, 165, 67}, {5000, 480, 50}};
static Cut divide(float z) {
    int i = 1;
    while (i < int(sizeof(rift) / sizeof(*rift)) - 1 && z > rift[i].z)
        i++;
    Cut a = rift[i - 1], b = rift[i];
    float t = sat((z - a.z) / (b.z - a.z));
    return {z, mixf(a.x, b.x, t), mixf(a.r, b.r, t)};
}
static float gap(V3 p) {
    Cut k = divide(p.z);
    return k.r - fabsf(p.x - k.x);
}
static float gapRough(V3 p) { return gap(p) + 9 * (fbm2(p.x * .047f, p.z * .047f, 4) - .41f); }

#include "fault/night.h"
static V3 sky(V3 d) {
    V3 q = d * (cam.focal / dot(d, cam.fwd));
    return night(480 + 540 * dot(q, cam.right), 270 - 540 * dot(q, cam.up));
}

#include "fault/atmosphere.h"
#include "fault/board.h"
#include "fault/memory.h"
#include "fault/span.h"
#include "fault/terminal.h"
#include "fault/discharge.h"

static void build_scene() {
    set_camera({0, 55, 0}, {0, 23, 100}, 56.738f);
    AMB_SKY = silver * .36f;
    AMB_GND = BACKGROUND;
    SUN_ON = true;
    SUN_DIR = norm({.49f, .33f, 1.f});
    SUN_COL = ice * 3.65f;
    SUN_SOFT = .08f;
    EMIT = air;
    T_FAR = 4100;
    AO_DIST = 7;
    TOP_CALM = .38f;
    BLOOM = .91f;
    FIREFLY = 15;
    WHITE_TINT = mix(BRIGHT_CYAN * 1.18f, BRIGHT_GREEN, .32f);
    VIGN = .49f;
    banks();
    drift();
    span();
    skyline();
    rails();
    tracks();
    discharge();
}
