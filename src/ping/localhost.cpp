// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define PING_FOREGROUND
#include "ping_common.h"
#include <utility>

enum { BARK = LAMP + 1, GLASS, NEEDLES };
static const V3 amber = BRIGHT_MAGENTA * v3(1.95f, .595f, .071f);
static const V3 dawn = BRIGHT_MAGENTA * v3(1.84f, .78f, .33f);
static const V3 lilac = violet * v3(2.8f, 1.28f, .93f);
static const V3 sun = norm(v3(-.332f, .018f, 1));

#include "localhost_land.h"
#include "localhost_station.h"

// The same asymmetric wave profile carries the green fronts out and
// the blue fronts back. Evaluate it for both the surface and its foam.
struct Ring {
    float radius, height, strength, direction;
    V3 hue;
};
static const Ring rings[] = {{10.21f, .17f, .37f, 1, emerald},
                             {14.5f, .34f, .85f, -1, aqua},
                             {20.7f, .56f, 1.07f, 1, emerald},
                             {26.86f, .36f, .79f, -1, aqua},
                             {31.14f, .48f, .63f, 1, emerald}};
static float surge(float r) {
    float wave = 0;
    for (auto &w : rings) {
        float x = (r - w.radius) * w.direction;
        if (fabsf(x) > 2.6f)
            continue;
        wave += w.height * (bell((x + .026f) * (x < 0 ? 2.14f : 3.74f)) + .16f * bell(7 * (x + .96f)) -
                            .17f * bell(2.8f * (x - .48f)));
    }
    return wave;
}
static float wave(float x, float z) {
    float w = fbm2(x * 1.85f, z * 2.12f, 3) - .43f;
    return surge(sqrlen(x, z) + .125f * w) * (1 + .65f * w);
}
static float poolHit(V3 d) {
    if (d.y > -.16f)
        return 1e5f;
    V3 o = cam.pos;
    float t = -o.y / d.y;
    V3 p = o + d * t;
    if (sqrlen(p.x, p.z) > 36)
        return 1e5f;
    float a = (o.y - .82f) / -d.y;
    for (int i = 0; i < 56; i++) {
        V3 p = o + d * a;
        float y = p.y - wave(p.x, p.z);
        if (y <= .0004f) {
            if (y < 0) {
                float lo = a - .115f;
                for (int k = 0; k < 8; k++) {
                    float mid = (lo + a) * .5f;
                    V3 b = o + d * mid;
                    if (b.y > wave(b.x, b.z))
                        lo = mid;
                    else
                        a = mid;
                }
            }
            return a;
        }
        a += fmaxf(.006f, fminf(.115f, y * .52f));
        if (a > t + .13f)
            break;
    }
    return t;
}

static void build_scene() {
    V3 o = v3(0, 24, -57);
    set_camera(o, o + v3(-.133f, -.31f, 1), 1.09f);
    WHITE_TINT = {1, .96f, .84f};
    Land::build();
    forest();
    station();
    Rng g{7234};
    // Salt, mist and flecks of sunlight along the crests.
    for (auto &w : rings) {
        for (int i = 0; i < 271; ++i) {
            float a = g.f() * tau;
            float m = g.f();
            for (int k = 0; k < int(6 + 32 * m); ++k) {
                float theta = a + (g.f() - g.f()) * .8f / w.radius;
                float r = w.radius + (g.f() - g.f()) * .22f;
                V3 p = spoke(theta, r);
                float h = wave(p.x, p.z);
                p += up(h + w.height * m * sq(g.f()) * .79f);
                glow(mix(w.hue, BRIGHT_CYAN, g.f() * .52f) * (.69f + 4.6f * g.f()));
                sph(p, .006f + .014f * sq(g.f()));
            }
        }
    }
    for (int i = 0; i < 630; ++i) {
        V3 p = spoke(g.f() * tau, 8 + g.f() * 23);
        p.y = g.f() * g.f() * 13 + .32f;
        glow(amber * (1 + 2.8f * g.f()));
        sph(p, .008f + .024f * sq(g.f()));
    }
    flare(o + sun * 120, dawn, 1.73f, 1.34f);
}

static V3 sky(V3 d) {
    float u = d.x / d.z, v = d.y / d.z;
    float f = fbm2(6 * u, 42 * v, 6), n = fbm2(13 * u + f, 58 * v + f, 7);
    float q = len(d - sun);
    V3 c = mix(dusk * .29f, dawn * .76f, sm(.145f, -.016f, v));
    c = mix(c, dusk * .13f, sm(.23f, .68f, n) * sm(-.01f, .12f, v));
    c += dawn * (.61f * spike(q * 7) + (.5f * f + .37f * n) * sm(.14f, .022f, v));
    c += amber * (1.33f * spike(q * 16));
    c += BRIGHT_MAGENTA * (12 * sm(.024f, .023f, q));
    return c;
}
static float sunlit(V3 p) {
    if (p.y < 3)
        return 0;
    float open = 1;
    for (float t = .17f; t < 65; t = 1.17f * t + .22f) {
        V3 q = p + sun * t;
        float gap = q.y - Land::at(q.x, q.z);
        open = fminf(open, sm(-.13f, .02f, gap / t));
        if (open <= 0 || q.z > 47)
            break;
    }
    return open;
}
static V3 rimGlow(V3 p) {
    float r = sqrlen(p.x, p.z);
    return (emerald * (.18f * spike((r - 31.2f) * .61f)) + aqua * (.036f * spike((r - 28) * .71f))) *
           expf(-.43f * fabsf(p.y));
}
static V3 basalt(V3 p, V3 n, V3 d) {
    float m = fbm3(p * v3(.87f, .69f, .94f), 5);
    float grain = fbm3(p * v3(4.2f, 8, 5.7f), 4);
    float fleck = fbm3(p * v3(14.7f, 28, 15.8f), 3);
    grain += .42f * (fleck - .469f);
    float seam = (p.y + .14f * p.x - .16f * p.z) * 2 + m * 2 + .34f * grain;
    float layer = sm(.81f, .92f, fr(seam)) * .38f + .42f * n2(floorf(seam), p.x * .71f);
    float stones = .28f + .48f * m + .76f * grain - .71f * layer;
    float occlusion = 0;
    for (float s : {.19f, .67f, 2.32f}) {
        auto sample = [&](float x, float z) { return sat((Land::at(x, z) - p.y) / s); };
        occlusion +=
            sample(p.x - s, p.z) + sample(p.x + s, p.z) + sample(p.x, p.z - s) + sample(p.x, p.z + s);
    }
    stones *= 1.13f - .052f * occlusion;
    float crack = fr(seam * .48f + .19f * grain);
    stones *= .64f + .36f * sm(.005f, .066f, crack);
    float moss = sm(.23f, .81f, n.y + 2.4f * (grain - .46f)) * sm(.28f, .68f, m + .4f * (fleck - .49f));
    V3 c = mix(BLUE * .264f, GREEN * .136f, moss) * stones;
    float a = sat(.39f + .71f * n.y + .3f * n.x - .17f * n.z);
    float k = sat(dot(n, sun));
    float sunFall = sunlit(p + n * .16f);
    float side = spike((p.x + .33f * p.z + 18) * .063f);
    V3 light = BLUE * (.032f + .48f * sq(a)) + dusk * (.037f + .066f * a);
    light += dawn * (.45f * sq(a) * side + sunFall * (.4f + 3.91f * k));
    light += lilac * (.92f * sq(sat(dot(n, norm(v3(-.64f, .54f, .43f))))) * sm(2, 24, p.y));
    V3 color = light * c;
    color += rimGlow(p) * (.4f + grain) * a;
    color += BLUE * (.062f * sm(.54f, .81f, grain) * sq(.25f + .86f * a) * sq(1 - moss));
    color +=
        dawn * (.81f * sm(.67f, .89f, grain) * sq(a) * sm(36, 43, sqrlen(p.x, p.z)) * sm(.41f, .82f, n.x));
    color += dawn * (sq(sq(1 - sat(-dot(n, d)))) * .054f * side * sm(6, 24, p.y));
    return color;
}
static V3 surface(const Hit &h, V3 o, V3 d, bool mirror) {
    auto &b = prims[h.id];
    V3 p = o + d * h.t, n = h.n;
    if (b.mat == LAMP)
        return b.emis;
    if (b.mat == GLASS) {
        // Offset the silhouettes behind the glass for parallax in the reflection.
        V3 q = p + d * .64f;
        float x = .887f * q.x - .462f * q.z, y = q.y;
        float u = fbm2(x * 6, y * 1.5f, 4);
        float t = bell((y - 2.55f) * .83f) + .6f * bell((y - 5) * .83f);
        float curtain = n2(9 * x, .09f * y);
        float shade = 1;
        if (y < 1.8f || fabsf(y - 3.71f) < .19f)
            shade = .19f;
        if (x < -1.2f && y < 3.3f) {
            float shelf = (3.3f - y) * 3.4f;
            if (fr(shelf) < .14f || fr(shelf) < h2(floorf(11 * x), floorf(shelf)) * .8f)
                shade = .12f;
        }
        if (x > 1.27f && y < 2.19f)
            shade = .22f;
        if (fabsf(x) < .43f && y > 5.18f && y < 5.59f && fabsf(x) < .19f + .58f * (5.59f - y))
            shade = .13f;
        if (fabsf(x) < .024f && y > 5.5f)
            shade = .19f;
        float lamp = spike((y - 5.13f) * 5) * spike(x * 3) + spike((y - 2.32f) * 5) * spike((x - 1.58f) * 4);
        return b.col * (shade * (.12f + .54f * u + .71f * t + 3.4f * lamp + .21f * curtain));
    }
    if (b.mat == FACET)
        return basalt(p, n, d) * (.88f + .69f * b.col.z);
    if (b.mat == NEEDLES) {
        float a = sat(.38f + .58f * n.y + .22f * n.x);
        float scatter = sunlit(p);
        if (p.z < -12) {
            float texture = fbm3(p * v3(12, 16, 12), 3);
            float gleam = .26f + .91f * sq(texture);
            return b.col * (dusk * (.28f + 1.17f * sq(a)) + dawn * (scatter * sq(a) * 1.54f) + aqua * .12f) *
                   gleam;
        }
        return b.col * (dusk * (.26f + .5f * a) + dawn * (scatter * (.63f + 1.43f * a))) + rimGlow(p) * .26f;
    }
    float hemi = sat(.41f + .44f * n.y + .31f * n.x);
    V3 c = b.col * (BLUE * (.18f + .57f * hemi) + dawn * (.28f * sq(hemi)));
    float r = sqrlen(p.x, p.z);
    if (r < 15) {
        float x = .887f * p.x - .462f * p.z;
        float z = .462f * p.x + .887f * p.z;
        V3 v = v3(-.8f, 3, -3.7f) - p;
        float facing = sat(dot(n, v / (.01f + len(v))));
        // The masonry and radio cabinet shade the deck from the front windows.
        float visible = 1;
        if (!mirror && p.y < 1.62f) {
            for (float sx : {-1.53f, -.68f, .36f, 1.46f}) {
                V3 toWindow = .87f * v + v3(.887f, 0, -.462f) * sx;
                if (trace_prims(p + n * .004f, norm(toWindow), .005f, len(toWindow), nullptr, true))
                    visible -= .176f;
            }
            c *= .61f + .39f * visible;
        }
        c += b.col * amber * (visible * (.48f + .62f * facing) * 11 * spike(len(v) * .68f));
        if (p.y < 3.25f) {
            float lum = 0;
            for (float j : {-3.92f, -1.96f, 0.f, 3.92f})
                lum += spike(2.2f * len(v3(x - j, p.y - 2.26f, z + 4.31f)));
            c += amber * (.124f * lum * sm(3.25f, 2.25f, p.y));
            float nearest = fminf(fabsf(x - .57f), fabsf(x - 2.43f));
            float step = fmaxf(0, fminf(4, roundf((-z - 5.65f) / 1.58f)));
            float lamp = spike(4.3f * len(v3(nearest, p.y - 1.03f, z + 5.65f + step * 1.58f)));
            c += amber * (.185f * lamp * sm(3.25f, 1.12f, p.y) * sm(-5, -7, z));
        }
        float aerial = sqrlen(x - 4.96f, z - 1.91f);
        c += mint * (.059f * spike(2.8f * aerial) * sm(12.25f, 11.8f, p.y));
        c += b.col * emerald * (.27f * sm(2, 0, p.y));
        V3 ref = d - n * (2 * dot(n, d));
        if (b.mat == METAL)
            c += BLUE * (.11f * bell((ref.y - .32f) * 5) + .21f * sq(sq(1 - sat(-dot(n, d)))));
        if (!mirror && b.type == BOX) {
            V3 q = h.lp;
            int axis = h.face % 3;
            V3 g = b.h - v3(fabsf(q.x), fabsf(q.y), fabsf(q.z));
            float edge = axis == 0 ? fminf(g.y, g.z) : axis == 1 ? fminf(g.x, g.z) : fminf(g.x, g.y);
            c += BLUE * (.092f * sm(.024f, .004f, edge));
            c *= .72f + .56f * fbm3(p * v3(9, 6, 7), 4);
            if (b.mat == BARK)
                c *= .84f + .32f * fbm2(33 * x, 3 * z + 12 * p.y, 4);
        }
    }
    return c;
}

static V3 pool(V3 p, V3 d) {
    float x = p.x, z = p.z, r = sqrlen(x, z);
    float broad = fbm2(x * .31f, z * .62f, 5);
    float a = fbm2(x * 1.62f + broad * 3, z * 5.5f + 4 * broad, 4) - .49f;
    float b = fbm2(x * 3.7f + 2 * a, z * 13 + 2.1f * a + 5 * broad, 4) - .47f;
    float e = .021f;
    V3 n = norm(v3((wave(x - e, z) - wave(x + e, z)) / (2 * e) + a * .18f, 1,
                   (wave(x, z - e) - wave(x, z + e)) / (2 * e) + .36f * b + .21f * a));
    V3 ref = d - n * (2 * dot(n, d));
    float fresnel = .054f + .85f * sq(sq(1 - sat(-dot(d, n))));
    float f = fbm2(x * .42f + 3.1f * a, z * .83f + 2 * b, 5);
    V3 c = dusk * (.005f + .026f * f * f) + aqua * (.004f * sq(broad));
    V3 refl = dusk * (.072f + .094f * f);
    float sunrise = spike((ref.x + .31f) * 12);
    refl += dawn * (.64f * sunrise * bell((ref.y - .19f) * 3));
    refl += lilac * (.44f * sunrise * bell((ref.y - .36f) * 4));
    Hit h;
    if (ref.y > 0 && trace_prims(p + n * .037f, ref, .035f, 28, &h, false)) {
        float u = sm(28, 17, h.t);
        refl = mix(refl, surface(h, p + n * .037f, ref, true) * .81f, u);
    }
    c += refl * (.25f + fresnel);
    for (auto &w : rings) {
        float q = (r - w.radius) * w.direction;
        float wet = q + .13f * a + .16f * b;
        float foam = (.38f + sq(.44f + 1.84f * b + a)) * sm(.13f, .69f, f);
        float edge = spike((wet - .04f) * 18);
        float skin = spike(wet * 3.7f);
        float echo = .34f * spike((wet + .94f) * 29) + .16f * spike((q + 1.33f) * 58);
        float gain = (.6f + 1.64f * foam) * (.51f + broad);
        float spread = spike(q * .59f) * (.014f + .067f * sq(.49f + 1.77f * b));
        c += w.hue * w.strength * ((2.81f * edge + .23f * skin + echo) * gain + spread);
    }
    c += emerald * (.47f * spike((r - 8.83f + b * .08f) * 23));
    float plume = sqrlen(x - 24.62f, z - 13.05f);
    float spray = bell(plume * .35f) * (.24f + f) * sm(.24f, .79f, broad + .47f * b);
    c += aqua * (.52f * spray);
    return c;
}

static V3 haze(V3 p, V3 d, V3 c, float t) {
    float u = d.x / d.z + .332f, v = d.y / d.z - .018f;
    float q = sqrlen(u, v);
    float x = p.x - p.y * .11f, z = p.z;
    float mist = fbm2(x * .13f, z * .23f, 5);
    float bank = fbm2(x * .39f + mist * 2, z * .52f + mist * 3, 4);
    float low = sm(8, -1, p.y) * sm(33, 72, t) * sm(.3f, .74f, mist + .35f * (bank - .5f));
    V3 haze = BLUE * (.045f + .19f * low) + violet * .055f;
    float vapour = fbm2(.166f * p.x + mist, .791f * p.y + bank * .56f, 6);
    float veil = sm(.42f, .77f, vapour * .81f + bank * .29f) * sm(1, 10, p.y) * sm(29, 11, p.y);
    c += mix(dusk * .092f, dawn * .071f, sm(.6f, .23f, q)) * veil * sm(25, 69, t);
    float k = sm(17, 109, t);
    c = mix(c, haze, sat(.34f * k * k + .47f * low));
    float a = atan2f(u, -v);
    float shaft = n2(a * 15, 12.3f) + .39f * n2(a * 63, 4.9f);
    c += dawn * ((.009f + .088f * shaft) * k * sm(-.36f, -.065f, v) * spike(u * 3.4f));
    c += dawn * ((.63f * spike(9.73f * q) + .044f * spike(3.5f * q)) * k);
    c += amber * (.065f * sm(56, 75, t) * spike((p.x + .31f * p.z + 18) * .114f) * bell((p.y - 11) * .16f));
    return c + rimGlow(p) * .23f;
}
// Keep the original scattered light of the spray in the glare pass.
// The visible surface can then change without relighting the caldera.
#ifndef PING_WATER_PASS
static V3 sprayLight(V3 d, float limit) {
    if (d.x < .225f || d.x > .65f)
        return {};
    V3 o = cam.pos, light{};
    for (int i = 0; i < 5; i++) {
        float jitter = h1(147 + i);
        V3 r = spoke(.49f + .048f * (i - 2), 1);
        V3 s = cross(r, up(1));
        float drop = 17.2f + jitter * 3;
        float span = 8.25f + .79f * jitter;
        float along = dot(r, d);
        float t0 = (36.31f - span - dot(o, r)) / along;
        float a = drop * sq(along / span);
        float b = d.y - 2 * drop * along / span;
        float c = o.y + t0 * d.y;
        float h = b * b - 4 * a * c;
        if (h <= 0)
            continue;
        float t = t0 + 2 * c / (-b + sqrtf(h));
        if (t > limit || t < t0 || t > t0 + span / along)
            continue;
        V3 p = o + d * t;
        float x = dot(p, s), y = p.y;
        if (fabsf(x) > 3.3f)
            continue;
        float cloud = fbm2(2 * x + y * .31f, y * 1.4f, 5);
        float f = fbm2(1.66f * x + .18f * cloud + 7 * i, .17f * y, 5);
        float u = x + (f - .42f) * .34f + .18f * (cloud - .49f);
        float strands = fbm2(11 * u + 13 * i, y * .72f, 4);
        float width = .32f + .29f * jitter + .3f * sm(11, 1, y);
        float gain = sm(0, 1.62f, limit - t) * sm(drop, drop - 4.74f, y) * sm(0, .34f, y);
        float ribbons = bell(u / width) * sm(.37f, .62f, f) * (.16f + sq(strands) * 1.42f);
        float spray = fbm2(2.5f * x + f * 1.73f, 3 * y + cloud, 5);
        float mist = bell(x * 1.16f) * (.092f + .54f * sm(9, 0, y) * sm(.26f, .79f, cloud));
        mist += bell(x * .81f) * sq(sm(4.34f, 0, y)) * sm(.41f, .82f, spray);
        V3 hue = mix(BLUE, aqua, sm(8, 0, y) * .66f);
        light += hue * (gain * (ribbons + mist) * .311f);
    }
    return light;
}
#else
static V3 waterfall(V3 d, V3 c);
#endif

static V3 radiance(V3 d) {
    V3 o = cam.pos;
    float water = poolHit(d);
    float land = Land::hit(o, d, fminf(142, water));
    float t = fminf(land, water);
    V3 c;
    Hit h;
    if (trace_prims(o, d, .01f, t, &h, false)) {
        t = h.t;
        c = surface(h, o, d, false);
    } else if (t > 1000) {
        return sky(d) + scatter(d, 1e5f);
    } else if (water < land) {
        c = pool(o + d * t, d);
    } else {
        V3 p = o + d * t;
        c = basalt(p, Land::normal(p.x, p.z), d);
    }
#ifdef PING_WATER_PASS
    return waterfall(d, haze(o + d * t, d, c, t) + scatter(d, t));
#else
    return haze(o + d * t, d, c, t) + scatter(d, t) + sprayLight(d, t);
#endif
}

#ifdef PING_WATER_PASS
// Trace the spill in a plane facing the camera. Align the lip with the
// plunge pool in projection, compensating for the pitch of the lens.
static V3 waterfall(V3 d, V3 c) {
    if (d.x < .21f || d.x > .5f)
        return c;
    V3 foot = v3(24.62f, 0, 13.05f) - cam.pos;
    float scale = 2160 * cam.focal;
    float x = scale * (dot(d, cam.right) / dot(d, cam.fwd) - dot(foot, cam.right) / dot(foot, cam.fwd));
    float y = 440 - scale * dot(d, cam.up) / dot(d, cam.fwd);
    float ax = fabsf(x);
    if (ax > 190 || y < -100 || y > 650)
        return c;

    // The feeder runs between broken basalt columns before turning over
    // the rim. Wet rock catches the sky along the two shelves.
    float chip = fbm2(.116f * x, .18f * y, 4) - .46f;
    float shoal = bell((x + 31) / 6);
    float lip = -.086f * x - .0028f * x * x + 9 * shoal + 7 * (fbm2(.065f * x, 2.7f, 4) - .48f);
    float drop = y - lip;
    if (y < 150) {
        float rock = fbm2(.028f * x, .045f * y, 5) + .36f * chip;
        float mouth = sm(105, 36, ax) * sm(-66, -21, y + 24 * rock) * sm(115, 9, y);
        c *= 1 - .52f * mouth;
        float bank = x < 0 ? -37 - .16f * x : -51 + .14f * x;
        float u = x + .18f * y + 7 * (rock - .47f);
        float block = floorf((u + 9) / 34);
        float shelf = bank + 32 * (h2(block, 9) - .54f) + 14 * (rock - .44f) + 5 * chip;
        float edge = fabsf(u) - (x < 0 ? 48 : 52) + 12 * (rock - .41f);
        float ledge = sm(-1, 1, edge) * sm(shelf - .5f, shelf + .3f, y) *
                      sm(144, 80, ax) * sm(139, 39, y);
        float bevel = fabsf(fr((u + 9) / 34) - .5f);
        float cap = sm(12, 11, y - shelf + 6 * rock + 23 * sq(bevel) + 3 * chip);
        float face = .13f + .56f * h2(block, 1) + .35f * rock;
        V3 stone = c * (face + .23f) + BLUE * (.016f * rock) * (.46f + bevel);
        stone += (BLUE * .051f + dawn * .014f) *
                 (cap * (.12f + rock + chip) + (.48f + chip) * spike((y - shelf) * 2));
        c = mix(c, stone, ledge);
        float channel = sm(-20, -10, drop + chip * 5 + .17f * x) * sm(4, -2, drop) *
                        sm(53, 45, ax + 6 * rock) * (1 - ledge);
        float ripple = fbm2(.11f * x, y * .72f, 4);
        c += BLUE * (channel * (.011f + .15f * sq(ripple)) * (1 - .93f * shoal));
    }

    // A broad tongue and smaller runnels stretch as they accelerate.
    // Turbulence opens holes in the sheet and throws off fine spray.
    float base = y - 535 - .29f * x;
    float t = sat(drop / 535);
    float age = sqrtf(t + .02f);
    float eddy = fbm2(.029f * x + 15, .036f * y, 5) - .48f;
    if (drop > -9 && base < 25 && ax < 146) {
        float swirl = fbm2(.047f * x + 5, 14 * age, 4) - .47f;
        float a = x / (1 + .48f * t) + (4 + 12 * t) * swirl + (1 + 6 * t) * eddy;
        float flow = fbm2(.133f * a + 17, 13 * age + eddy * .41f, 5);
        float u = a + 3 * (flow - .47f) + chip * (.5f + 1.3f * t);
        float fine = fbm2(.53f * u, age * 56 + swirl, 4);
        float fibre = fbm2(.92f * u + 1.24f * flow, y * .14f, 3);
        float body = .89f * bell((u + 11 - 3 * t) / 22) + .64f * bell((u - 18) / 9) +
                     .5f * bell((u - 37 - 4 * age) / 4) + .57f * bell((u + 42 - 3 * t) / 4);
        float froth = fbm2(.145f * x + 3 * eddy, .083f * y + 2 * swirl, 4);
        float air = .82f * (flow - .48f) + .62f * (fine - .46f) + .64f * t * eddy;
        body *= 1 - .89f * shoal * sm(130, 9, drop);
        float density = sm(.08f, .79f, body + air - .18f * t + .3f * (fibre - .45f)) *
                        sm(54, 40, fabsf(u));
        float foam = sm(.27f, .8f, .44f * flow + .47f * fine + .24f * fibre + froth * t * .19f + .33f * swirl);
        float veil = sm(-6, 2, drop + chip * 5) * sm(18, -9, base + 13 * eddy) * sm(146, 102, ax);
        float spray = bell(a / 53) * (.04f + .39f * t * sm(.17f, .72f, froth + eddy));
        spray += t * bell(a / 46) * sm(.57f, .8f, fibre + .31f * eddy + .16f * froth);
        float crest = bell((drop + 2 * chip + 11 * swirl - 3) / (5 + 4 * fine)) * sm(52, 35, ax) * (1 - shoal);
        V3 hue = mix(BLUE, aqua, .39f * t);
        V3 water = hue * (.054f + .12f * foam) + BRIGHT_BLUE * (.13f * sq(foam) + .059f * crest);
        c *= 1 - veil * density * (.32f + .48f * t);
        c += (water * density + hue * (spray * .23f) + ice * (crest * sq(fine) * .17f)) * veil;
    }

    // Low, billowing spray and the short, broken foam line at impact.
    if (base > -166 && base < 66) {
        float cloud = fbm2(x * .022f + 2 * eddy, base * .031f, 6) + .61f * eddy;
        float extent = sm(190, 146, ax) * sm(-166, -125, base) * sm(66, 40, base);
        float mist = extent * bell(x / 94) * sm(-121, -23, base + 98 * (cloud - .47f)) *
                     sm(31, 1, base + 9 * chip) * (.34f + .66f * sm(.16f, .77f, cloud + .17f));
        float foam = fbm2(x * .098f + 3 * eddy, base * .35f, 4);
        float splash = extent * bell(x / 74) * bell((base + 30 * eddy + 5 * chip) / 16);
        float spume = sm(.55f, .81f, foam + .44f * chip + .18f * cloud);
        c *= 1 - .55f * mist;
        c += (BLUE * .22f + aqua * .059f + ice * (.078f * cloud)) * mist;
        float jet = fbm2(.074f * (ax + .92f * base) + eddy, .052f * y, 4);
        float droplets = sm(.66f, .93f, n2(x * .74f, y * .78f) + .27f * chip);
        float fan = extent * bell((ax - 39 + .49f * base) / 45) * bell((base + 15) / 31);
        c += ice * (splash * (.072f + .19f * spume + .06f * chip) +
                    fan * (.055f + .18f * droplets) * sm(.35f, .8f, jet + .39f * eddy));
    }
    return c;
}

// Resolve the water in front of the luminous spray. Only the rays
// through this part of the cliff need a second pass.
void foreground(Img &a, int width, int height, int spp, int cx, int cy) {
    build_scene();
    build_bvh();
    float px = 1.f / height;
    float scale = height / 2160.f;
    int left = std::max(0, int(2820 * scale) - cx);
    int right = std::min(a.w, int(3520 * scale) + 1 - cx);
    int top = std::max(0, int(515 * scale) - cy);
    int bottom = std::min(a.h, int(1320 * scale) + 1 - cy);
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = top; j < bottom; ++j)
        for (int i = left; i < right; ++i) {
            V3 c{};
            for (int s = 0; s < spp; ++s) {
                float u = (s + .5f) / spp, t = fr(s * .61803399f + .438f);
                float sx = (i + cx + u - width * .5f) * px;
                float sy = (height * .5f - j - cy - t) * px;
                V3 d = norm(cam.fwd * cam.focal + cam.right * sx + cam.up * sy);
                c += radiance(d);
            }
            a.p[(size_t)j * a.w + i] = c / spp;
        }
}
#endif
