// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/packages.h"
#include "tide/port.h"

namespace narrows {
using namespace tide;
const float distance = 1060, up = .72f, back = sqrtf(1 - up * up);
const V3 baseRock = {190, 0, 900};
const V3 coral = mix(poppy, sun, .25f);
const V3 foam = mix(jade, ice, .39f);
const V3 rose = mix(coral, amber, .36f);
static P project(P uv, float h = 0) {
    float k = distance / (distance - back * uv.y - up * h);
    return pt(480, 270) + pt(uv.x, up * uv.y - back * h) * k;
}
static P ocean(P xy) {
    float v = (xy.y - 270) / up;
    return pt(xy.x - 480, v) / (1 + back * v / distance);
}
static P radial(float angle) { return pt(cosf(angle), sinf(angle)); }

// The throat drops below sea level. The centre of each successive
// contour shifts a little towards the viewer as it descends.
struct Pool {
    int sign;
    P center;
    V3 cold, warm, crest;
    float displacement(float r) const { return 67 * gauss(r * .0109f); }
    P axis() const { return pt(-center.x / distance, .94f); }
    float turn(float r) const { return sign * 3.85f * logf(1 + r * .024f); }
    float boundary(P uv) const {
        float line = uv.x - .238f * (uv.y + 18) + 17 * sinf(uv.y * .026f);
        return sm(-38, 49, sign * line);
    }
    P point(float r, float a) const { return center + radial(a + turn(r)) * r + axis() * displacement(r); }
    float strength(float r) const { return sm(24, 73, r) * sm(326, 130, r); }
    V3 color(float r, float n) const {
        return mix(cold, warm, sat(.15f + 1.06f * n + .19f * sinf(.034f * r)));
    }
    V3 water(P uv, float coarse, float grain) const {
        float edge = boundary(uv);
        if (edge <= 0)
            return {};
        P diff = uv - center;
        float r = len(diff);
        if (r > 450)
            return {};
        P q = diff;
        for (int i = 0; i < 6; ++i) {
            q = diff - axis() * displacement(r);
            r = len(q);
        }
        float a = atan2f(q.y, q.x);
        float angular = a - turn(r);
        float w = fbm2(q.x * .043f + coarse * 2, q.y * .043f, 4) - .49f;
        float rough = .044f * w + .025f * grain + .068f * coarse;
        float phi = angular + rough + .057f * sinf(a * 3 + .032f * r) + .041f * sinf(a * 5 - .052f * r);
        // Sample along spirals. The third noise coordinate changes
        // slowly enough for a line of froth to hold for half a turn.
        P arc = radial(phi);
        float f = fbm3(arc * 3.6f + v3(17, 21, r * .019f), 4);
        float e = fbm3(arc * 13.8f + v3(71, 3, r * .024f), 5);
        float v = fbm3(radial(phi + .019f * e + .017f * f) * 57 + v3(5, 7, r * .047f), 4);
        float billow = fbm2(uv.x * .14f + 2 * e + 3 * grain, uv.y * .14f + 3 * w, 4);
        float weave = .59f * f + .31f * e + .27f * v + .18f * billow + .17f * w;
        float band = sq(sm(.46f, .88f, weave));
        float follow = sm(.69f, .92f, weave + .14f * w);
        float shade = .84f + .49f * sinf(a - .76f) + .22f * cosf(.061f * r);
        float energy = (.07f + .94f * strength(r)) * sm(14, 62, r) * sm(430, 291, r);
        V3 dye = color(r, f - .11f);
        V3 surf =
            dye * (.054f + band * (.56f + v * .53f)) + crest * (follow * follow * (.27f + billow * 1.62f));
        surf += cold * (.18f * sm(.22f, .7f, e) * sm(42, 85, r));
        surf *= energy * shade * (.32f + .81f * sm(.28f, .67f, f)) * (.71f + .34f * cosf(phi * 5));
        // Backlit inside rim, shadow on the near side.
        float lip = r + 11 * w + 6 * grain + 6 * coarse + 7 * cosf(3 * a + .021f * r);
        float light = .58f - .38f * sinf(a);
        surf += dye * (light * (.41f + .72f * v) * gauss((lip - 52) / 16));
        surf += crest * (light * (.58f + band) * gauss((lip - 64) / 5));
        // Fine falling spray picks out the depth within each throat.
        float whirl = fbm3(arc * 31 + v3(4, 3, r * .32f), 4);
        float rim = sm(9, 34, r) * sm(68, 32, r);
        surf += dye * (rim * (.02f + .24f * sq(sm(.42f, .78f, whirl + .23f * grain))));
        return surf * edge;
    }
};
const Pool pools[] = {{-1, pt(-209, 51), sea, jade, foam}, {1, pt(213, -89), poppy, coral, rose}};

static void tides() {
    init(540);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; ++j)
        for (int i = 0; i < plate.w; ++i) {
            P xy = pt((i + .5f) / scale, (j + .5f) / scale);
            P uv = ocean(xy);
            float sw = fbm2(uv.x * .012f, uv.y * .015f, 6) - .47f;
            float chop = fbm2(uv.x * .056f + sw * 3, uv.y * .113f + sw * 3, 5) - .49f;
            float d = fbm2(uv.x * .154f + chop * 4, uv.y * .261f + sw * 4, 4);
            float ripples = fbm2(uv.x * .044f + 2 * sw, uv.y * .237f + 4 * chop, 5);
            float spec = sm(.47f, .78f, ripples + .28f * sw + .19f * chop);
            V3 c = ink * .66f + sea * (.008f + .035f * sq(d));
            c += mix(sea, plum, sm(-246, 280, uv.x)) * (sq(sw + .32f) * (.24f + .31f * chop));
            c += poppy * (.056f * bell((uv.x - 300) / 285, (uv.y + 270) / 210) * (.62f + 1.54f * chop));
            c += mix(ice, rose, sm(-200, 242, uv.x)) * (.071f * sq(spec) + .006f * ripples);
            for (const auto &pool : pools) {
                P throat = uv - pool.center - pool.axis() * pool.displacement(0);
                c *= 1 - .84f * gauss(len(throat) / 49);
                c += pool.water(uv, sw, chop);
            }
            c *= 1 - .64f * gauss(len(uv) / 62);
            plate.p[j * plate.w + i] = c;
        }
}

// Follow the long threads through the troughs and lift parcels and
// droplets above the streamline as it tips over a crest.
static void curl(const Pool &pool, Rng &g) {
    for (int l = 0; l < 3; l++) {
        for (int i = 0; i < 105; i++) {
            float a = g.f() * 2 * PI;
            float r0 = 44 + 250 * sq(g.f()), distance = 43 + 142 * g.f();
            float seed = g.f() * 31;
            float power = .073f + sq(sq(g.f())) * 1.36f;
            float width = .21f + 1.83f * g.f();
            V3 dye = pool.color(r0, g.f());
            float pick = g.f();
            if (pick < .32f)
                dye = pool.crest;
            if (pick < .069f)
                dye = pool.sign < 0 ? lime : amber;
            if (pick < .029f)
                dye = amber;
            bool froth = g.f() < .21f;
            for (int m = 0; m < 6; m++) {
                float off = dust(g) * width, wiggle = dust(g) * .016f;
                float radius = .07f + .28f * sq(g.f());
                float energy = (m == 0 ? 1.25f : g.f() * .91f) * power;
                P last{};
                for (int j = 0; j <= 256; j++) {
                    float t = j / 256.f;
                    float r = r0 + t * distance;
                    float n = fbm2(seed, t * 7.3f, 4) - .48f;
                    float d = a + (.8f + .48f * sinf(t * 8 + seed)) * off * .019f + wiggle * cosf(t * 7) +
                              n * .037f;
                    P uv = pool.point(r, d);
                    P p = project(uv, 3 * n);
                    float w = sm(0, .23f, t) * sm(1, .73f, t) * pool.boundary(uv) * sm(10, 62, p.y);
                    float k = w * (.14f + pool.strength(r)) * sm(429, 312, r) * energy * (.71f + n);
                    if (j && k > .001f) {
                        silk(last, p, radius, dye * k);
                        if (m == 0 && froth)
                            silk(last, p, 1.5f, dye * (.24f * k));
                        if (froth || g.f() < .062f) {
                            P q = p + pt(dust(g), dust(g)) * (1.4f + 2.1f * n + 1.9f * t);
                            float s = g.f();
                            if (s > .998f && k > .27f)
                                gem(q, .48f, pool.crest * (k * 9), 1);
                            else
                                dotlight(q, .12f + .59f * sq(s), dye * (k * (.37f + 3 * sq(g.f()))));
                        }
                    }
                    last = p;
                }
            }
        }
        for (int i = 0; i < 126; i++) {
            float a = g.f() * 2 * PI, r0 = 35 + g.f() * 222;
            V3 dye = pool.color(r0, g.f());
            if (g.f() < .11f)
                dye = amber;
            float power = .32f + 1.86f * sq(g.f());
            float size = .68f + 4.7f * sq(sq(g.f())) + .65f * l;
            for (int j = 0; j < 22; j++) {
                float r = r0 + 3.7f * j + 2 * dust(g);
                float phi = a + .036f * dust(g);
                P uv = pool.point(r, phi);
                P p = project(uv, 2.2f * dust(g));
                float k = power * pool.boundary(uv) * (.26f + pool.strength(r)) * sm(22, 55, r) *
                          sm(356, 220, r) * sm(23, 66, p.y);
                if (k < .04f)
                    continue;
                P tail = project(pool.point(r + 2, phi));
                float s = size * (.23f + sq(g.f())) * (.95f + uv.y * .0014f);
                if (s < 1.3f)
                    dotlight(p, s * .42f, dye * k);
                else {
                    float roll = atan2f(tail.y - p.y, tail.x - p.x) + dust(g) * .46f;
                    if (s > 3) {
                        P last = p;
                        for (int n = 1; n <= 12; n++) {
                            P end = project(pool.point(r + n * .61f, phi));
                            silk(last, end, .22f, dye * (k * .61f * sq(1 - n / 12.f)));
                            last = end;
                        }
                        dotlight(p, s * .8f, dye * (.079f * k));
                    }
                    cargo(p, s, roll, dye, .84f, k, g);
                }
            }
        }
    }
}

} // namespace narrows
#include "tide/spindles.h"
namespace narrows {
static void island(Rng &g) {
    using namespace port;
    lantern();
    reef(g, baseRock, 48, 41, 29, .34f);
    // The rock rises in an outcrop, splitting the oncoming currents.
    for (int k = 0; k < 340; k++) {
        float a = g.f() * 2 * PI;
        float r = (34 + 18 * g.f()) * (1 + .21f * sinf(3 * a) - .17f * sinf(7 * a));
        V3 b = baseRock + polar(a, r);
        float w = 1.26f + 4.7f * sq(g.f());
        float h = 1.5f + 12 * sq(g.f());
        pen(ROCK, slate * (.35f + g.f()));
        Prim &p = prims[boxY(b + rise(.5f * h - 1), v3(w, h * .5f + 1, w * 1.25f), a + .48f * g.f())];
        p.cut = 1;
        p.cutA = dust(g) * .72f;
        p.cutB = dust(g) * .45f;
        P origin = pt(b.x - 190, 900 - b.z);
        V3 hue = b.x > 190 ? rose : foam;
        for (int j = 0; j < 61; j++) {
            P uv = origin + pt(dust(g) * 4, dust(g) * 11);
            P q = project(uv);
            dotlight(q, .12f + 1.16f * sq(g.f()), hue * (.035f + 1.09f * sq(sq(g.f()))));
        }
    }
    dock({156, 0, 861}, {217, 0, 850}, 4);
    dock({175, 0, 857}, {155, 0, 829}, 4);
    ferry({175, 0, 833}, .87f, 1.22f);
    for (int i = 0; i < 26; ++i) {
        float a = i * .24166f;
        V3 t = baseRock + polar(a, 18.52f);
        V3 u = baseRock + polar(a + .24166f, 18.52f);
        beam(t + rise(57), u + rise(57), .67f, 2.1f);
        if (i % 2 == 0)
            post(t + rise(58), 3, .85f, gilt * 7);
    }
}
// At this angle we see the standing seams of the copper roofs. Test
// the two luminous horizons and the sky for occlusion by adjacent houses.
static V3 outcrop(const Prim &p, Hit hit, V3 q, V3 c) {
    V3 start = q + hit.n * .012f;
    float visible = 0;
    for (V3 dir :
         {v3(.89f, .46f, -.37f), v3(-.78f, .51f, .14f), v3(.04f, .73f, .72f), v3(-.32f, .92f, -.38f)}) {
        V3 beam = norm(dir + hit.n * .71f);
        if (dot(beam, hit.n) > .02f && !trace_prims(start, beam, .005f, 12, nullptr, true))
            visible += .25f;
    }
    if (p.mat == port::ROCK) {
        float rough = fbm3(q * .71f, 4);
        c *= .18f + .72f * rough;
        c += mix(jade, coral, sm(126, 266, q.x)) * (.19f * sq(rough) * gauss(q.y / 3));
    } else if (p.type == BOX && hit.n.y > .99f && p.h.x > 1.51f && p.h.z > 1.51f) {
        float x = hit.lp.x, z = hit.lp.z;
        float u = fabsf(x) / p.h.x, v = fabsf(z) / p.h.z;
        float trim = fminf((1 - u) * p.h.x, (1 - v) * p.h.z);
        c *= .36f + .31f * n2(x * 2.3f, z * .46f);
        c += amber * (.065f * sm(.83f, .98f, fr(x * .91f)) + .15f * sm(.28f, .11f, trim));
        if (u < .35f && v < .46f && h1(p.seed) > .49f) {
            float r = fr(x * 1.61f);
            bool rail = u > .29f || v > .39f || r < .15f;
            V3 window = h2(p.seed, 12) > .28f ? amber : jade;
            c = rail ? ink * 3 : window * (.25f + .32f * r);
        }
    }
    return c * (.26f + .76f * visible) + ink * .5f;
}
static V3 frame(V3 ray) {
    P xy = pt(480 + distance * dot(ray, cam.right) / dot(ray, cam.fwd),
              270 - distance * dot(ray, cam.up) / dot(ray, cam.fwd));
    P origin = project({}, port::lens.y);
    V3 c = read(xy.x, xy.y);
    Hit h;
    if (trace_prims(cam.pos, ray, .01f, -cam.pos.y / ray.y, &h, false)) {
        const Prim &p = prims[h.id];
        V3 q = cam.pos + ray * h.t;
        c = port::shade(cam.pos, ray, h);
        if (p.mat != port::LAMP && p.mat != port::SHINE) {
            float left = sat(-h.n.x), right = sat(h.n.x);
            float lit = sat(.12f + .82f * h.n.y);
            c = c * .79f + p.col * (ice * (left * .95f) + coral * (right * 1.12f) + amber * (.47f * lit));
            c += mix(jade, coral, sm(160, 226, q.x)) * (.18f * gauss(q.y * .24f));
            c += amber * (.084f * sat(h.n.y) * gauss((q.y - 64) / 63));
            if (q.y < 63)
                c = outcrop(p, h, q, c);
        }
    }
    P d = xy - origin;
    float across = d.y + .263f * d.x;
    float width = 2 + .089f * fabsf(d.x);
    float light = gauss(d.x / 321) * sm(12, 74, xy.y);
    c += amber *
         (light * (.23f * sm(1.12f, .58f, fabsf(across) / width) + .09f * gauss(across / (width * 1.4f))));
    c += amber * (bell(d.x / 67, d.y / .44f) * 1.43f + bell(d.x / 1.13f, d.y / 27) * .73f +
                  gauss(len(d) / 16) * .78f + gauss(len(d) / 53) * .087f);
    c += mix(sea, coral, sm(310, 660, xy.x)) * (.021f * bell((xy.x - 480) / 131, (xy.y - 272) / 110));
    return c;
}
} // namespace narrows
static void build_scene() {
    using namespace narrows;
    set_camera(baseRock + v3(0, up, -back) * distance, baseRock, distance / 540);
    EXPOSURE = .694f;
    VIGN = .73f;
    TOP_CALM = .63f;
    BLOOM = 1.26f;
    scale = 6;
    tides();
    Rng g{54511};
    for (auto &pool : pools)
        curl(pool, g);
    chop();
    for (auto &pool : pools)
        whitewater(pool, g);
    crossing(g);
    island(g);
    shoals(g);
}
static V3 radiance(V3 d) { return narrows::frame(d); }
