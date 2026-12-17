// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "strand.h"
#include "timeout_reef.h"

static const V3 orchid = violet * v3(1.34f, .53f, 1.21f), pale = BRIGHT_MAGENTA * v3(.82f, .71f, 1);
static const V3 moon = norm(v3(-.299f, .267f, 1));
static float line(float x, float z) { return sqrlen(x - 1, z + 50) - 49; }
static float power(float x, float z) {
    return sm(-40, -2, x) * sm(42, 23, x) * (.29f + .71f * sm(.29f, .64f, fbm2(x * .18f, z * .23f, 4)));
}
static float surface(float x, float z) {
    float n = .29f * seaNoise(x, z), q = line(x, z);
    if (fabsf(q) > 8)
        return n;
    float rough = fbm2(x * 1.3f, z * 1.6f, 4);
    float offset = q + 1.82f * n + .71f * (rough - .5f);
    float lip = spike(sq(offset * 2.13f));
    return n + power(x, z) * (.36f + rough * 1.35f) *
                   (lip + .21f * bell((offset - 1.72f) * 2.1f) + .16f * bell((offset + 1.91f) * 2));
}
static void build_scene() {
    set_camera(v3(0, 5.78f, -65), v3(0, 14.9f, 0), 1.21f);
    tide();
    brokenDish();
    derelict();
    reef();
    Rng g{602};
    for (int i = 0; i < 6800; i++) {
        float x = g.f() * 66 - 34;
        float z = sqrtf(sq(49) - sq(x - 1)) - 50 + (g.f() - g.f()) * .9f;
        float k = power(x, z);
        float h = height(x, z) + sq(g.f()) * k * .82f;
        glow(mix(emerald, ice, .58f * g.f()) * (k * (.65f + g.f() * 3.6f)));
        sph(v3(x, h, z), .006f + .021f * sq(g.f()));
    }
}
// A diagonal lane of dust seen edge-on. Small knots and long filaments are
// sampled in the plane of the galaxy, with two scales of intervening clouds.
static V3 galaxy(float x, float y) {
    float u = .84f * x - .55f * y, v = .55f * x + .84f * y - .29f;
    float n = fbm2(4 * u, 7 * v, 6);
    float w = fbm2(9 * u + n, 22 * v + 3 * n, 7);
    float f = fbm2(29 * u + 2.6f * w, 54 * v + 3 * w, 7);
    float grain = fbm2(92 * u + 6 * f, 149 * v + 2 * w, 5);
    float field = .36f * w + .34f * f + .3f * grain;
    float arm = v + (n - .49f) * .24f + .073f * (w - .5f) + .027f * (f - .5f);
    float core = bell(arm * 16) * bell((u + .052f) * 3.6f);
    float lane = bell(arm * 7.8f) * (.28f + 1.03f * bell(u * 2.3f));
    float dust = sm(.7f, .27f, field) * bell((arm + .017f + .065f * (f - .5f)) * 38);
    float vein = sm(.12f, .69f, field);
    V3 nebula = mix(dusk, orchid, sm(.21f, .73f, w)) * (.074f + .43f * vein) * lane;
    nebula += pale * (core * (.054f + .79f * sq(sq(vein))));
    nebula += violet * (.077f * bell(v * 4) * w);
    nebula *= 1 - .92f * dust;
    nebula += stars(x, y, 285, .49f, 1.28f) * lane;
    nebula += stars(u, v, 379, .76f, 1.43f) * (core + lane * .46f);
    nebula += stars(x + .32f, y, 144, .86f, .78f) + stars(x, y, 62, .964f, 1.44f);
    return nebula;
}
static V3 sky(V3 d) {
    float x = d.x / d.z, y = d.y / d.z;
    float fall = sm(.7f, -.03f, y), east = bell((x - .29f) * 4);
    V3 c = BACKGROUND * .62f + dusk * (.078f * fall) + orchid * (.19f * bell((y - .089f) * 8) * (.29f + east));
    float r = len(d - moon) / .116f;
    if (r >= 1)
        c += galaxy(x, y) * (sm(.019f, .15f, y) * sm(1, 1.08f, r));
    else {
        V3 p = (d - moon) / .116f;
        p = p - moon * dot(p, moon) - moon * sqrtf(sat(1 - r * r));
        float l = dot(p, norm(v3(.46f, -.72f, 1.36f)));
        float large = fbm3(p * 7, 6);
        float terrain = fbm3(p * 35 + up(large * 4), 6);
        float lunar = .39f + .96f * terrain + .57f * sm(.38f, .53f, large);
        // Intersect small pockets in three-dimensional rock with the
        // surface of the moon. Their rims follow the curvature of the limb.
        for (int i = 0; i < 4; ++i) {
            V3 q = norm(p) * (4.8f * (1 << i)) + v3(3.34f * i, 2.63f, -5.46f * i);
            float seed = h3(floorf(q.x), floorf(q.y), floorf(q.z));
            V3 delta = v3(fr(q.x), fr(q.y), fr(q.z)) -
                       v3(h1(8283 * seed), h1(5562 * seed), h1(4471 * seed)) * .34f - v3(.33f, .33f, .33f);
            float size = .083f + .17f * sq(seed);
            float depth = dot(delta, p);
            float scale = sm(.25f, .06f, fabsf(depth));
            if (scale <= 0)
                continue;
            V3 radial = (delta - p * depth) / size;
            float edge = len(radial) + .25f * (terrain - .5f);
            float relief = .29f * bell(6 * (edge - 1)) * dot(radial, norm(v3(.46f, -.72f, 1.36f))) -
                           .16f * sm(1, .34f, edge);
            lunar *= 1 + relief * scale * sm(.334f, .258f, len(delta));
        }
        l += (terrain - .5f) * .081f;
        c = ink * 4 + dusk * (.027f + .056f * sq(r) * lunar);
        c += pale * ((powf(sat(l), .8f) * 1.67f + .16f * sm(.93f, 1, r) * sm(-.65f, .14f, l)) * lunar);
    }
    float bottom = sat(.51f + 1.9f * (d.x - moon.x) - 2.7f * (d.y - moon.y));
    c += violet * (.135f * bell((r - 1) * 2.1f) * bottom);
    c += pale * (.27f * spike((r - 1) * 61) * bottom);
    float bankHeight = y + .016f * (fbm2(x * 5, y * 12, 6) - .45f);
    float low = fbm2(x * 5 + 13, bankHeight * 61 + 17.4f, 6);
    float cloud = fbm2(x * 23 + low, bankHeight * 104 + 8.7f + 1.12f * low, 7);
    float bank = sm(.29f, .76f, low * .57f + .43f * cloud) * bell((y - .027f) * 15);
    V3 light = orchid * (.34f + .58f * east) + pale * (.085f + .21f * east);
    c = mix(c, light * (.12f + .85f * cloud), bank);
    float shroud = fbm2(14 * x + 1.6f * cloud, 231 * y + 3 * low, 6);
    c += light * ((.11f + .26f * cloud) * bell(y * 31) + .39f * sq(shroud) * bell(y * 95));
    return c;
}
static V3 solid(const Hit &h, V3 o, V3 d, bool mirror) {
    auto &b = prims[h.id];
    if (b.mat == LAMP)
        return b.emis * (mirror ? .096f : 1.f);
    V3 n = h.n, p = o + d * h.t;
    float rim = rimLight(d, n);
    float key = sat(dot(n, moon));
    if (!mirror && key > 0 && trace_prims(p + n * .003f, moon, .003f, 31, nullptr, true))
        key *= .13f;
    float spark = powf(sat(dot(moon, d - n * (2 * dot(n, d)))), 19);
    V3 l = orchid * (.043f + .09f * sat(n.y)) + dusk * (.144f + .54f * rim) +
           pale * (key * (.41f + 3.9f * spark + 1.82f * rim));
    float g = spike((p.y - .43f) * 1.06f) * spike(line(p.x, p.z) * .34f);
    l += emerald * (g * 2.84f * sat(.28f - n.z * .73f));
    V3 c = l * b.col;
    if (b.mat == FACET)
        return rock(p, n, d, c, orchid * .23f + emerald * g * .56f);
    float mottling = fbm3(p * 3, 4);
    c *= .6f + .7f * mottling;
    if (b.type == BOX)
        c += l * (.12f * sm(.045f, 0, seam(b, h)));
    if (b.type == CYL && b.h.x > .8f) {
        float u = h.lp.x * 1.82f, v = (h.face == 1 ? h.lp.z : h.lp.y) * 2.41f;
        c *= .55f + .68f * h3(floorf(u), floorf(v), b.seed);
        if (fr(u) < .052f || fr(v) < .062f)
            c *= .47f;
    }
    return c;
}
static V3 bowl(V3 n, V3 p, V3 d) {
    float a = p.x, r = p.y * 1.1f;
    float v = fbm2(a * 7, r * 3, 4);
    float panel = h2(int(a), int(r));
    float strut = sm(.12f, .015f, fr(a)) + .72f * sm(.26f, .015f, fr(r));
    float radial = sm(0, .28f, fr(a * 5));
    V3 light = dusk * (.074f + .103f * rimLight(d, n)) + pale * (.085f * sat(dot(n, moon)));
    light += BRIGHT_BLUE * (.52f * sm(7.79f, 8.76f, p.y) * (.21f + sat(dot(n, moon))) * (.4f + panel));
    return light * ((.23f + .39f * v + .31f * panel) * (.38f + .62f * radial) * (1 - .48f * strut));
}
static V3 water(V3 p, V3 d, float t) {
    Sea s(p, d, t, .27f);
    V3 v = s.refl;
    float path = spike((v.x - moon.x) * 17), sun = bell((v.y - .145f) * 12);
    float f = s.fresnel;
    V3 c = ink * 3 + dusk * (.017f + .036f * s.flow);
    c += orchid * ((.058f + .41f * bell((v.x - .24f) * 4)) * bell((v.y - .055f) * 8) * f);
    c += pale * ((.043f + path * sun * 1.54f) * f);
    c += violet * (.37f * path * sun);
    c = mix(c, violet * .066f + pale * .033f, sm(91, 329, t));
    V3 o = p + s.normal * .006f;
    Hit h;
    if (v.y > 0) {
        bool hit = trace_prims(o, v, .017f, 98, &h, false);
        V3 n, q;
        float limit = hit ? h.t : 98;
        float b = collector(o, v, limit, n, q);
        if (b < limit || hit) {
            V3 reflection = b < limit ? bowl(n, q, v) : solid(h, o, v, true);
            c = mix(c, reflection * (.39f + f), sm(98, 63, b) * sm(0, .048f, v.y));
        }
    }
    float q = line(p.x, p.z), x = p.x, z = p.z;
    if (fabsf(q) < 16) {
        float k = power(x, z);
        float u = q + .64f * (s.flow - .49f) + .39f * (s.rough - .5f);
        float foam = sm(.12f, .91f, p.y) * (.56f + 2.14f * sq(s.rough));
        float rim = spike(u * 8) + .22f * spike((u - 1.66f) * 14) + .14f * spike((u + 1.72f) * 10);
        float wake = spike((q + .5f) * .47f) * (.1f + .32f * sq(s.flow));
        c += emerald * (k * sm(16, 7, fabsf(q)) * ((1.47f * foam + 2.07f * rim) * (.42f + s.wide) + wake));
        float tail = sm(0, -3, q) * sm(-16, -9, q);
        float radio = spike((u + 3.91f) * 17) + .47f * spike((u + 4.45f) * 23);
        c +=
            emerald * (k * (tail * (.015f + .2f * sq(s.flow)) * sq(.5f + .5f * sinf(u * 2.8f)) + .45f * radio));
        c += ice * (k * foam * sm(.45f, .81f, s.rough) * .39f);
    }
    return c;
}
static V3 radiance(V3 d) {
    float t = hitSea(d, 2.44f, .32f);
    Hit h;
    bool geo = trace_prims(cam.pos, d, .015f, fminf(t, 128), &h, false);
    if (geo)
        t = h.t;
    V3 n, p;
    float k = collector(cam.pos, d, t, n, p);
    if (k < t)
        return bowl(n, p, d);
    if (!geo && d.y >= 0)
        return sky(d);
    p = cam.pos + d * t;
    V3 c = geo ? solid(h, cam.pos, d, false) : water(p, d, t);
    float m = fbm2(p.x * .24f, p.z * .4f, 4);
    c += emerald * (.11f * bell(line(p.x, p.z) * .28f) * sm(3, .08f, p.y) * m * power(p.x, p.z));
    float haze = sm(80, 234, t);
    if (haze > 0) {
        V3 horizon = sky(v3(d.x, -d.y * .64f, d.z));
        float ripple = fbm2(d.x * 51, d.y * 1432, 4);
        float mist = .55f + .45f * fbm2(d.x * 5, d.y * 139 + 7, 6);
        float reflection = (.24f + .38f * ripple) * sm(-.062f, -.021f, d.y);
        c = mix(c, horizon, haze * mixf(reflection * mist, 1, sm(-.036f, 0, d.y)));
        float filaments = fbm2(d.x * 29, d.y * 738 + 2 * ripple, 5);
        c *= 1 + sm(0, -.011f, d.y) * haze * (.18f * (ripple - .46f) + .24f * (filaments - .45f));
        c += violet * (.094f * bell((d.y + .018f) * 42) * sq(mist) * haze);
    }
    return c;
}
