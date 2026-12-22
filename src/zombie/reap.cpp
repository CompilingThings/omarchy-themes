// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

static constexpr bool GROUND_PLANE = false;
static constexpr float LENS_SHIFT = (-32.f / 540);
#include "walker.h"
#include "radiance.h"

namespace lift {
using night::gauss;
const V3 blue = MAGENTA * v3(.17, .66, 1.41), ice = GREEN * v3(.78, 1.94, 2.71),
         lilac = CYAN * v3(1.18, 1.07, 2.14), deep = YELLOW * v3(.41, .53, 1.35),
         rose = RED * v3(1.65, .54, .80), honey = RED * v3(1.83, 1.39, .75);
constexpr float F = 352;
V3 film(V3 d) {
    float f = 2 * F / (len(d) + dot(d, cam.fwd));
    return night::pt(480 + dot(d, cam.right) * f, 270 + LENS_SHIFT * 540 - dot(d, cam.up) * f);
}
V3 heavens(float x, float y) {
    float u = x * .005f, v = y * .006f + u * .49f;
    float a = fbm2(u, v, 6), b = fbm2(2.6f * u + 1.9f * a, 2.6f * v + 2.3f * a, 6);
    float flow = fbm2(u * 2 + 2.1f * b, v * 2.1f + 2.3f * a + b, 8);
    float haze = sm(.16f, .83f, .64f * flow + .36f * b);
    float base = sm(80, 650, y + 115 * (a - .5f));
    float edge = gauss((x - 662) / 205) * gauss((y - 268) / 121);
    V3 col = deep * (.054f + .42f * sq(base));
    col += mix(blue * .126f, lilac * .36f, base) * sq(haze);
    col += blue * (edge * (.13f + .23f * haze));
    col += lilac * (gauss((x - 90) / 267) * gauss((y - 346) / 211) * (.13 + .22 * haze));
    col += rose * (gauss((x - 272) / 223) * gauss((y - 293) / 161) * (.061 + .16 * haze));
    for (float n : {.07f, .16f}) {
        float s = x * n, t = y * n;
        int i = floorf(s), j = floorf(t);
        float z = h2(i, j);
        if (z < .81f)
            continue;
        float dx = fr(s) - .1f - .8f * h2(i, j + 73), dy = fr(t) - .1f - .8f * h2(i + 36, j);
        float m = h2(i + 19, j - 34);
        float rad = (.094f + .49f * sq(m)) * n;
        col += mix(ice, FG, z) * ((.24f + 1.3f * m) * expf(-(dx * dx + dy * dy) / sq(rad)) * sm(452, 202, y));
    }
    return col;
}

void burnish(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    walker::shade(pr, h, p, rd, s);
    float width = len(walker::bulb - p);
    float a = atan2f(p.z - walker::bulb.z, p.x - walker::bulb.x);
    if (pr.mat == walker::GLASS) {
        float h0 = h.lp.y;
        float n = fbm3(h.lp * v3(4.1, 1.6, 4.1), 5);
        float centre = sat(dot(-rd, h.n));
        float curl = fbm2(a * 12 + 3 * n, h0 * 4 + 1.1 * n, 6);
        float heat = gauss((h0 + .12) / .49) * powf(centre, 5);
        float high = powf(.5f + .5f * sinf(49 * h0 + 13 * curl + 7 * a), 5);
        s.emis = s.emis * (.14f + .18f * curl) + honey * (heat * sm(.08, .74, curl) * 4.6f);
        s.emis += rose * (.15f + .7f * sq(curl) + .33f * high) * (.61f + centre);
        float rib = powf(.5f + .5f * cosf(a * 34), 13);
        s.emis += FG * (rib * sat(n + .1f) * .58f);
        // Hot, spiralling threads behind the fluted wall.
        for (int j = 0; j < 5; j++) {
            float u = 5.23f * h0 + 2.37f * a + .28f * n + .32f * j + .13f * sinf(11 * h0 + 3 * j);
            float line = fr(u) - .5f;
            s.emis += honey * (gauss(line / .019f) * sq(n) * centre * (1 + 4 * sq(curl)));
        }
        float glint = powf(.5f + .5f * cosf(a * 34 + .24f), 62);
        s.emis += ice * (glint * .48f * sat(2 * n));
        return;
    }
    float wear = fbm3(p * v3(1.78f, 3.21f, 2.31f), 4);
    float oxide = sm(.54, .77, wear);
    s.alb *= .57 + .81 * wear;
    s.emis *= .74 + .48 * wear;
    s.emis = mix(s.emis, s.emis * blue, oxide * .43);
    // The exposed pistons and link covers reflect the approaching stream.
    if (pr.type == RCONE && pr.h.x > 2 && pr.h.y > 9) {
        float v = h.lp.y / pr.h.y;
        float angle = atan2f(dot(h.n, pr.Vv), dot(h.n, pr.Wv)) / PI;
        float joint = gauss((v - .14f) / .006f) + gauss((v - .82f) / .007f);
        float seam = gauss((fr(angle * 3 + .26f) - .5f) / .015f);
        float lip = gauss((fr(angle * 3 + .275f) - .5f) / .013f);
        if (v > .14 && v < .82) {
            s.emis *= 1 - .87f * seam;
            s.emis += honey * (.22f * lip);
            if (v < .28f && fabsf(fr(angle * 3 + .26f) - .24f) < .13f) {
                float vent = sm(.29, .19, fabsf(fr(v * 32) - .5f));
                s.emis *= 1 - .82f * vent;
            }
        }
        s.emis *= 1 - .82f * joint;
        s.emis += honey * (.21f * gauss((v - .157f) / .004f));
    }
    // Grazing sky reflections on the rolled lips of the machined rings.
    float edge = 0;
    if (pr.type == CYL) {
        float r = pr.h.x;
        float inset = h.face == 1 ? r - sqrtf(sq(h.lp.x) + sq(h.lp.z)) : fminf(h.lp.y, pr.h.y - h.lp.y);
        edge = gauss(inset / fminf(r * .05f, .083f));
        if (r > 3) {
            float u = (h.face == 1 ? atan2f(h.lp.x, h.lp.z) : h.lp.x / r) * r;
            float v = h.face == 1 ? inset : h.lp.y;
            float cuts = sm(.069, .025, fabsf(fr(u / 3.f) - .5f));
            float seam = 1 - sm(.012, .043, fabsf(v - .26f));
            float patina = fbm2(u * .74f, v * 1.92f, 4);
            s.alb *= .62f + .66f * patina;
            s.emis *= .75f + .49f * patina;
            s.emis *= 1 - .64f * seam;
            if (v < .25f)
                s.emis *= 1 - .73f * cuts;
            if (h.face == 1 && r > 6 && fabsf(v - .47f) < .21f) {
                float u1 = (fr(u / 3.f) - .5f) * 3.f;
                float d = sqrtf(sq(u1) + sq(v - .47f));
                s.emis *= sm(.1, .18, d);
                s.emis += honey * (gauss((d - .14f) / .034f) * sat(.67f + u1 * 4));
            }
        }
    }
    float frost = sq(1 - sat(dot(-rd, s.n))) * sat(dot(s.n, norm(v3(.6f, -.31f, -1))));
    s.emis *= width < 36 ? .32f : .59f;
    s.emis += mix(honey, blue, sm(31, 66, width)) * (edge * (.16f + frost) + .43f * frost);
    float iceLight = sat(dot(h.n, norm(v3(-.13, -.81, -.64))));
    float line = powf(sat(dot(h.n, norm(v3(-.21, -.77, -.56) - rd))), 55);
    s.emis += blue * (.039f * iceLight + (.13f * sq(iceLight) + .29f * line) * sm(144, 57, p.y));
}
} // namespace lift
#include "current.h"
namespace lift {
V3 air(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    V3 p = film(d), rel = p - film(walker::bulb - cam.pos);
    float r2 = dot(rel, rel);
    V3 col = rose * (.04f * expf(-r2 / sq(193)) + .17f * expf(-r2 / sq(84)));
    col += honey * (.098f * gauss(rel.x / 231) * gauss(rel.y / 1.84));
    col += night::sample(farLights, p.x, p.y) * sm(171, 182, dist) + night::read(p.x, p.y) * sm(23, 41, dist);
    return col;
}
V3 grade(V3 a, float x, float y) {
    return a * mix(v3(.39, .57, .85), v3(1.14, 1.03, 1.06), sm(.019, .242, lum(a)));
}
} // namespace lift
static V3 sky(V3 d) {
    V3 p = lift::film(d);
    return lift::heavens(p.x, p.y);
}
static void build_scene() {
    cam.pos = {0, 32, 0};
    walker::build(0, true, true);
    float yaw = .19f, pitch = .947f, roll = .009f;
    V3 fwd = {cosf(pitch) * sinf(yaw), sinf(pitch), -cosf(pitch) * cosf(yaw)};
    V3 right = norm(cross(fwd, UP)), up = cross(right, fwd);
    cam = {v3(-6, 38, -640), fwd, right * cosf(roll) + up * sinf(roll), up * cosf(roll) - right * sinf(roll),
           lift::F / 540};
    LENS = [](float x, float y) {
        V3 delta = (cam.right * x + cam.up * (y + LENS_SHIFT)) / (2 * cam.focal);
        float r2 = dot(delta, delta);
        return (cam.fwd * (1 - r2) + delta * 2) / (1 + r2);
    };
    lift::collect();
    FOG_S = .0013f;
    FOG_H = 160;
    FOG_AMB = lift::lilac * .097f;
    AMB_SKY = lift::blue * .26f;
    AMB_GND = lift::lilac * .23f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.61, .38, -1));
    SUN_COL = lift::ice * 2.47f;
    SUN_SOFT = .097f;
    AO_DIST = 7;
    USER_SURF = lift::burnish;
    EMIT = lift::air;
    FILTER = lift::grade;
    FIREFLY = 18;
    BLOOM = 1.16;
    EXPOSURE = .95;
}
