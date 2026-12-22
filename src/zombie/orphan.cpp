// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
static constexpr bool GROUND_PLANE = true;
static constexpr float LENS_SHIFT = (46.f / 540);
#include "radiance.h"
#include "firmament.h"

namespace sound {
constexpr float F = 612, horizon = 316;
const V3 island = {-30, 0, -95};
enum { BASALT = M_USER, ENAMEL, PHOSPHOR, STEM };
struct Normal {
    V3 a, b, c;
};
std::vector<Normal> slope;
void tri(V3 a, V3 b, V3 c, V3 na, V3 nb, V3 nc) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    p.Wv = norm(cross(p.U, p.Vv));
    p.seed = slope.size();
    slope.push_back({na, nb, nc});
    prims.push_back(p);
}
float height(float x, float z) {
    float tilt = z + .18f * x;
    float d = sqrtf(sq(x * .064f) + sq(tilt * .119f));
    float a = fbm2(x * .171f + 5.6f, z * .21f, 5);
    float lip = fbm2(.23f * x - .37f * z, z * .62f, 4);
    float fault = sm(.3, .43, n2(.42 * x + 2 * lip, .26f * z - .062 * x));
    return 3.14f - 4.9f * sm(.26, 1.18, d) + (a - .5f) * 3.96f + .87f * (fault + lip - 1);
}
void rock() {
    pen(BASALT, deep);
    const int n = 220;
    V3 points[n + 1]{}, ns[n + 1]{};
    for (int j = 0; j <= n; j++) {
        V3 prev{}, nprev{}, a{}, na{};
        for (int i = 0; i <= n; i++) {
            float x = (i - n * .5f) * .19f, z = (j - n * .5f) * .126f;
            V3 p = island + v3(x, height(x, z), z);
            V3 k = norm(
                v3(height(x - .067, z) - height(x + .067, z), .134, height(x, z - .067) - height(x, z + .067)));
            if (i && j) {
                tri(p, points[i], prev, k, ns[i], nprev);
                tri(prev, points[i], a, nprev, ns[i], na);
            }
            a = points[i];
            na = ns[i];
            points[i] = prev = p;
            ns[i] = nprev = k;
        }
    }
    Rng rnd{786};
    auto r = [&]() { return rnd.f(); };
    for (int j = 0; j < 870; j++) {
        float x = (r() - .5f) * 40, z = (r() - .5f) * 19;
        float y = height(x, z);
        V3 p = island + v3(x, y, z);
        if (y < -.75)
            continue;
        float w = .13 + 1.56 * powf(r(), 6);
        pen(BASALT, deep);
        ell(p, v3(w, w * (.19 + .61 * r()), .63 * w), r() * .8);
        if (y < 0 || r() < .47f)
            continue;
        float wind = .6 + .73 * r();
        for (int h = 0; h < 9; h++) {
            V3 b = p + v3(r() - .5f, -.23f, r() - .5f);
            float t = .34f + wind * sq(r());
            float a = (r() - .39) * t * .91;
            V3 mid = b + v3(a * .27f, t * .62f, 0);
            V3 tip = b + v3(a, t, (r() - .5) * .29);
            pen(STEM, deep * .68);
            penEmis = blue * (.01 + .09 * r());
            rcone(b, mid, .029, .02);
            rcone(mid, tip, .02, .009);
            if (r() > .891f) {
                pen(M_GLOW, {});
                penEmis = (r() < .18 ? rose : ice) * (.25f + 1.6f * sq(r()));
                rcone(tip, tip + norm(tip - mid) * .15, .063, .038);
            }
        }
    }
}
void console() {
    V3 front = norm(v3(.74, 0, 1)), left = cross(UP, front);
    V3 up = norm(UP - left * .15f);
    V3 right = cross(up, front);
    V3 base = island + v3(.35, 6.55, 0);
    auto pos = [&](float x, float y, float z) { return base + right * x + up * y + front * z; };
    auto part = [&](float x, float y, float z, float w, float h, float d) {
        boxF(pos(x, y, z), v3(w, h, d) * .5f, right, up, front);
    };
    pen(ENAMEL, deep * .56f);
    part(0, -1.75, -1.4, 8.48, 11.1, 7.61);
    part(0, .1, 1.84, 9.12, 7.93, 4.08);
    pen(ENAMEL, pitch * .41f);
    part(0, .45, 3.93, 8.27, 6.18, .45);
    pen(PHOSPHOR, pitch * .24f);
    part(0, .45, 4.18, 7.64, 5.61, .16);
    pen(ENAMEL, pitch * .34);
    part(-1.46, -3.12, 4, 5.14, .82, .37);
    for (int j = 0; j < 33; j++) {
        pen(ENAMEL, deep * .44);
        part(-3.93 + j * .152f, -3.12, 4.2, .061f, .74, .046);
    }
    for (int j = 0; j < 3; j++) {
        pen(M_GLOW, {});
        penEmis = (j == 0 ? rose : ice) * 1.8;
        cyl(pos(1.86 + j * .57, -3.11, 3.83), pos(1.86 + j * .57, -3.11, 4.14), .127);
    }
    for (int j = 0; j < 7; j++) {
        pen(ENAMEL, pitch * .22f);
        part(-4.26, .46 + j * .31, -2.19, .13, .126, 3.8);
    }
    V3 a = pos(-4, 1, -2);
    for (int j = 1; j <= 36; j++) {
        float u = j / 36.f;
        V3 b = pos(-4 - 8 * u, 1 - 12 * u * u, -2 + 8 * u);
        pen(M_PLAIN, pitch * .27);
        rcone(a, b, .14, .14);
        a = b;
    }
    lamp(pos(0, -1.8, 5.32), ice * 153, norm(front * .44 - UP), .13, .76, .18);
}
void shade(const Prim &pr, const Hit &h, V3 p, V3 d, float dist, Surf &s) {
    if (pr.mat == BASALT) {
        if (pr.type == TRI) {
            auto &q = slope[pr.seed];
            s.n = norm(q.a * (1 - h.lp.x - h.lp.y) + q.b * h.lp.x + q.c * h.lp.y);
        }
        float a = fbm3(p * v3(1, 2.43, 1), 5);
        float b = fbm3(p * v3(2.16, 4.7, 2.3), 4);
        s.n = norm(s.n + v3(a - .49f, b - .5f, a * b - .25f) * .73f);
        s.alb = mix(deep, pitch, a) * (.19 + .58 * sq(a));
        s.emis += blue * (.005 + .067 * sq(a) * sat(s.n.y));
        // Blue bounce off the wet stone extends beyond the direct light.
        V3 q = p - (island + v3(3.5f, 2.9f, 4.41f));
        s.emis += ice * (expf(-dot(q, q) / 9.f) * (.031f + .22f * sq(b)) * (.41f + .59f * sat(s.n.y)));
        s.refl = .017f;
        s.rough = .6f;
    } else if (pr.mat == PHOSPHOR && h.face == 2) {
        float x = h.lp.x / pr.h.x, y = h.lp.y / pr.h.y;
        float t = powf(sq(sq(x)) + sq(sq(y)), .25f);
        float glow = .58f * (1 - sm(.3, 1.12, t)) + .24f + .06f * gauss((y - .5f) / .11);
        float cursor = fmaxf(fabsf(x + .13f) - .193f, fabsf(y + .17f) - .068f);
        glow += .43f * gauss(cursor / .14f) + 3.65f * sm(.02, -.015, cursor);
        s.emis += mix(ice, blue, .31f) * (glow * 1.32f * (1 - sm(.92, 1, t)) * (1 + .08 * sinf(149 * y)));
        s.emis += lilac * (.18f * gauss((t - .933f) / .04f) * sat(y - .5f * x));
    } else if (pr.mat == ENAMEL) {
        float u, v, a, b;
        face_uv(pr, h, u, v, a, b);
        float lip = sm(.093, .01, fminf(a - fabsf(u), b - fabsf(v)));
        s.alb *= .4 + .76 * fbm3(p * 2, 4);
        s.emis += blue * (.013f + .11f * lip + .029f * (h.face == 2));
    }
}
void lake(V3 p, float dist, Surf &s) {
    float d = len(p - island);
    float ripples = fbm2(p.x * .21, p.z * 1.16, 5);
    float wave = fbm2(p.x * .76, p.z * 2.73, 4);
    float ring = sm(58, 15, d) * sin(2.49 * d + 1.77 * ripples);
    float k = (.30f + .38f * sm(24, 107, d)) * (.29f + .71f * sm(987, 177, dist));
    s.n = norm(v3(.0033 * (ripples - .5) + .002 * ring * (p.x - island.x) / (d + .1), 1,
                  k * (.019 * (ripples - .5) + .007 * (wave - .5) + .007 * ring)));
    s.refl = .14;
    s.rough = 0;
    s.alb = pitch * .064;
    s.emis += blue * (.002 + .021 * sq(ripples));
}
V3 air(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.4 || o.y < .1)
        return {};
    float x = 480 - F * d.x / d.z, y = horizon + F * d.y / d.z;
    float near = sm(96, 621, dist);
    float v = gauss((y - 319) / 13);
    float fog = fbm2(x * .012f, y * .137f + 1.7f * n2(x * .01f, y * .042f), 5);
    V3 col = mix(ice, lilac, .66f) * (v * near * (.038 + .18 * sq(fog)));
    col += rose * (near * .18f * gauss((x - sx) / 127) * gauss((y - 315) / 14));
    col += ice * (.08 * gauss((x - 303) / 44) * gauss((y - 357) / 38));
    // At grazing angles the rays run past the far clip plane. Continue
    // the reflected shoreline analytically through this thin bank of mist.
    float band = y - horizon;
    if (band >= 0 && band < 19 && dist > 350) {
        float blend = 1 - sm(9, 19, band);
        float wave = fbm2(x * .055f + fog, y * 1.42f, 5);
        float v = band + (wave - .5f) * sm(0, 8, band) * 2.75f;
        col += night::read(x, horizon - v) * (blend * (1 - .008f * band));
        tr = 1 - blend;
    }
    return col;
}
V3 ink(V3 c, float x, float y) {
    float water = sm(318, 372, 270 - 540 * y);
    c *= 1 - .39f * water * sm(.6, .15, lum(c));
    return c * mix(v3(.41, .55, .85), v3(1.19, 1.07, 1.12), sm(.017, .31, lum(c)));
}
} // namespace sound
static V3 sky(V3 d) {
    using namespace sound;
    if (d.z > -.47)
        return pitch;
    float x = 480 - F * d.x / d.z, y = horizon + F * d.y / d.z;
    return night::read(x, y);
}
static void build_scene() {
    using namespace sound;
    cam = {v3(0, 13, 0), -Z, X, UP, F / 540};
    T_FAR = 4300;
    FOG_S = 0;
    AMB_SKY = ice * .35f;
    AMB_GND = lilac * .11f;
    AO_DIST = 3;
    SUN_ON = true;
    SUN_COL = rose * 3.48f;
    SUN_DIR = norm(v3(.91, .25, -.64));
    SUN_SOFT = .059f;
    USER_SURF = sound::shade;
    GROUND_USER = lake;
    EMIT = air;
    FILTER = ink;
    EXPOSURE = .87;
    BLOOM = 1.53f;
    FIREFLY = 15;
    distant();
    rock();
    console();
}
