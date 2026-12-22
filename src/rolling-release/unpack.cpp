// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/port.h"
#include "tide/packages.h"

namespace garden {
using namespace tide;
using port::polar;
using port::rise;
constexpr float focal = 784, horizonLine = 252;
static const V3 up = {0, 1, 0}, front = {0, 0, -1};
static const V3 brass = YELLOW * v3(.95f, .65f, .41f), copper = ORANGE * v3(.74f, .43f, .38f);
static const V3 steel = BLUE * v3(.16f, .19f, .22f), glass = BLUE * v3(.09f, .46f, .41f);
static const V3 honey = mix(amber, sun, .34f), scarlet = mix(poppy, sun, .22f);
enum { ALLOY, POLISHED, WOOD, FACE, LUMEN, FILAMENT, LEAF, TOOTH, ROPE };
static const V3 move = {-108, 0, 0};
static Img mist;
static const V3 crate = {45, 0, 900};
static const V3 mainBud = {71, 308, 858};
static V3 project(V3 d) { return pt(480 + focal * d.x / d.z, horizonLine - focal * d.y / d.z); }
static V3 ray(float x, float y) { return norm(v3(x - 480, horizonLine - y, focal)); }
static void plank(V3 c, V3 u, V3 v, V3 h) {
    int id = boxY(c, h, 0);
    Prim &p = prims[id];
    p.U = u;
    p.Vv = v;
    p.Wv = cross(u, v);
}
template <class F> static void tube(F curve, int n, float r) {
    V3 p = curve(0.f);
    for (int i = 1; i <= n; ++i) {
        V3 q = curve(float(i) / n);
        rcone(p, q, r, r);
        p = q;
    }
}
static V3 bow(V3 a, V3 b, V3 c, V3 d, float t) {
    return mix(mix(a, b, t), mix(b, c, t), t) * (1 - t) + mix(mix(b, c, t), mix(c, d, t), t) * t;
}
static void ring(V3 o, V3 u, V3 v, float r, float thick, int n) {
    tube([&](float t) { return o + (u * cosf(t * 2 * PI) + v * sinf(t * 2 * PI)) * r; }, n, thick);
}

// Straps and corner hardware are in the lid's own frame. Each board turns
// about the same pin as the stationary end of its hinges.
static void panel(V3 c, V3 u, V3 v, float w, float h, bool lid) {
    V3 n = cross(u, v);
    auto at = [&](float x, float y, float z) { return c + u * x + v * y + n * z; };
    auto rail = [&](float x, float y, float z, float a, float b, float d, int m, V3 col) {
        pen(m, col);
        plank(at(x, y, z), u, v, {a, b, d});
    };
    auto screw = [&](float x, float y, float z, float r) {
        pen(POLISHED, copper);
        cyl(at(x, y, z - .5f), at(x, y, z + .63f), r);
        rail(x, y, z + .65f, r * .72f, r * .12f, .05f, ALLOY, steel);
    };
    rail(0, 0, 0, w, h, 3.6f, FACE, glass);
    for (int s : {-1, 1}) {
        rail(0, s * (h - 3), 0, w, 3, 5, ALLOY, steel);
        rail(s * (w - 3), 0, 0, 3, h, 5, ALLOY, steel);
        rail(0, s * (h - 2.2f), 0, w, 1.03f, 5.3f, LUMEN, ice * 2.9f);
        rail(s * (w - 2.2f), 0, 0, 1.03f, h, 5.3f, LUMEN, ice * 2.9f);
        rail(s * .61f * w, 0, 0, 8, h, 5, ALLOY, copper);
        rail(s * .61f * w, 0, 0, 4, h - 4, 5.24f, ALLOY, steel);
        rail(s * .61f * w, 0, 0, .72f, h - 4, 5.36f, LUMEN, jade * .77f);
        for (int i = 0; i < 14; ++i) {
            float y = (i - 6.5f) * 6;
            rail(s * .61f * w, y, 5.28f, 2.76f, .65f, .24f, POLISHED, i % 2 ? copper : brass);
        }
        rail(s * .61f * w, 0, 5.88f, 9, 11, 1.5f, ALLOY, steel);
        rail(s * .61f * w, 0, 7.35f, 7.9f, 8.7f, .96f, POLISHED, copper);
        rail(s * .61f * w, 0, 8.33f, 6, 7, .45f, ALLOY, steel);
        for (int i = -1; i <= 1; ++i)
            rail(s * .61f * w, i * 4.1f, 8.84f, 3.4f, .48f, .08f, LUMEN, honey * 1.8f);
        if (lid) {
            rail(0, s * h, 0, w - 17, .68f, 3.85f, POLISHED, brass);
            rail(0, s * h, 0, w - 18, .79f, .71f, LUMEN, jade * 2.73f);
            rail(s * w, 0, 0, .79f, h - 13, .71f, LUMEN, jade * 2.73f);
        } else {
            for (int i : {-1, 1}) {
                rail(s * 52, i * 21, 0, 18, .51f, 4.1f, POLISHED, copper);
                rail(s * 49, i * 23, 0, 15, .29f, 4.1f, LUMEN, honey * .92f);
            }
            rail(s * 32, 0, 0, 6.1f, 14, 4.1f, ALLOY, steel);
            rail(s * 32, 0, 0, 4.5f, 12, 4.42f, POLISHED, copper);
            for (int i : {-1, 1})
                screw(s * 32, i * 7, 4.47f, 1.68f);
        }
        rail(0, s * (h - 6.1f), 4.32f, w - 6, .55f, .42f, POLISHED, brass);
        rail(s * (w - 6.1f), 0, 4.32f, .55f, h - 6, .42f, POLISHED, brass);
        for (int t : {-1, 1}) {
            rail(s * .61f * w + 5.8f * t, 0, 0, .7f, h, 5.6f, POLISHED, brass);
            rail(s * (w - 11), t * (h - 10), 0, 11, 10, 5.8f, ALLOY, copper);
            rail(s * (w - 10), t * (h - 9), 0, 8, 7, 6.1f, ALLOY, steel);
            rail(s * (w - 10), t * (h - 9), 0, 5.3f, 4.7f, 6.35f, POLISHED, brass);

            screw(s * .61f * w, t * (h - 8), 5, 1.8f);
            pen(POLISHED, copper);
            cyl(at(s * (w - 10), t * (h - 9), 6.42f), at(s * (w - 10), t * (h - 9), 7.6f), 4.85f);
            pen(LUMEN, honey * 1.69f);
            cyl(at(s * (w - 10), t * (h - 9), 7.59f), at(s * (w - 10), t * (h - 9), 7.74f), 3.8f);
            screw(s * (w - 10), t * (h - 9), 7.76f, 3.11f);
            if (lid) {
                rail(s * (w - 10), t * (h + .6f), 0, 9, 1.11f, 3.61f, POLISHED, copper);
                rail(s * (w - 10), t * (h + 1.7f), 0, 5, .37f, .77f, LUMEN, honey * 1.4f);
            }
        }
        for (int i = 0; i < 9; ++i)
            rail(s * (w - 29 - i * 2.14f), -h + 10, 0, .5f, 1.9f, 3.8f, LUMEN, honey * (.47f + h2(i, s)));
    }
    rail(0, 0, 0, 26, 11, 4.7f, ALLOY, steel);
    if (!lid) {
        for (int i : {-1, 1}) {
            rail(0, i * 12, 0, 23, .6f, 4.51f, POLISHED, brass);
            rail(0, i * 13.7f, 0, 21, .32f, 4.58f, LUMEN, honey * 1.31f);
        }
    }
    rail(0, 0, 0, 23, 9, 5.21f, POLISHED, brass);
    rail(0, 0, 0, 22, 8, 5.37f, ALLOY, steel);
    for (int s : {-1, 1}) {
        rail(s * 16, 0, 0, 4, .51f, 5.6f, LUMEN, honey);
        for (int i = 0; i < 3; ++i)
            rail(s * (6.5f + 1.53f * i), 0, 0, .29f, 4.51f, 5.61f, LUMEN, honey * .5f);
    }
    rail(0, 0, 0, 4.6f, 4.6f, 5.65f, LUMEN, honey * 1.74f);
    rail(0, 0, 0, 3.6f, 3.6f, 5.8f, ALLOY, copper);
    if (!lid)
        for (int s : {-1, 1}) {
            rail(s * (w - 14), -h + 1, 0, 16, 7, 7, ALLOY, steel);
            rail(s * (w - 14), -h + 1, 0, 16.3f, 1, 7.3f, POLISHED, brass);
            for (int i = -1; i <= 1; ++i)
                rail(s * (w - 14) + i * 5, -h + 1, 7.37f, 1, 1.1f, .32f, LUMEN, scarlet);
        }
}

static void box() {
    constexpr float yaw = -.424f, width = 145, height = 126;
    float fold[4] = {-.29f, .47f, 1.07f, .33f};
    for (int i = 0; i < 4; ++i) {
        float a = yaw + i * .5f * PI;
        V3 n = polar(a - PI * .5f, 1), u = polar(a, 1), o = crate + n * width + rise(12);
        panel(o + rise(height * .5f), -u, up, width, height * .5f, false);
        V3 pin = o + rise(height + 7);
        float ang = fold[i];
        V3 v = n * cosf(ang) + rise(sinf(ang));
        panel(pin + v * 55, u, v, width, 54, true);
        for (int s : {-1, 1}) {
            V3 p = pin + u * (s * .61f * width);
            pen(ALLOY, steel);
            cyl(p - 11 * u, p + 11 * u, 5.5f);
            plank(p - rise(6), u, up, {7, 6, 4});
            for (int j = -2; j <= 2; ++j) {
                V3 q = p + u * (j * 4);
                pen(POLISHED, j % 2 ? copper : brass);
                cyl(q - u * 1.78f, q + u * 1.78f, 6.23f);
            }
            pen(LUMEN, honey * 1.5f);
            cyl(p - 11.43f * u, p + 11.43f * u, 2.78f);
        }
    }
    pen(ALLOY, steel);
    boxY(crate + rise(7), {145, 8, 145}, yaw);
    pen(POLISHED, copper);
    boxY(crate + rise(4), {146, 1, 146}, yaw);
    pen(LUMEN, jade * 4);
    boxY(crate + rise(129), {141, 1, 141}, yaw);
}

// A shallow curved leaf is clipped in its tangent frame. A narrow spine and
// pairs of finer branching veins catch the light from the lamp at its tip.
static void leaf(V3 p, V3 tip, float width, V3 normal, V3 dye, float energy) {
    V3 u = norm(tip - p), v = norm(cross(u, normal));
    pen(LEAF, dye);
    plank((p + tip) * .5f, u, v, {len(tip - p) * .51f, width, .22f});
    prims.back().cutA = energy;
}
static void wheel(V3 o, float r, float yaw, float pitch, V3 hue, int teeth, bool large) {
    V3 u = polar(yaw, 1), v = rise(cosf(pitch)) + polar(yaw + .5f * PI, sinf(pitch)), n = cross(v, u);
    auto radial = [&](float a) { return u * cosf(a) + v * sinf(a); };
    auto pt = [&](float a, float d, float z) { return o + (radial(a) * d + n * z) * r; };
    auto axle = [&](float radius, float low, float high, V3 dye, int kind = POLISHED) {
        pen(kind, dye);
        cyl(o + n * (low * r), o + n * (high * r), r * radius);
    };
    auto rim = [&](float radius, float z, float thickness, V3 dye, int kind = POLISHED) {
        pen(kind, dye);
        ring(o + n * (r * z), u, v, r * radius, r * thickness, teeth * 5);
    };
    float delta = 2 * PI / teeth;
    for (int i = 0; i < teeth * 5; ++i) {
        float a = delta * i / 5;
        V3 e = radial(a), f = radial(a + PI * .5f);
        pen(POLISHED, brass);
        plank(pt(a, .836f, 0), e, f, v3(.081f, .094f * delta, .071f) * r);
    }
    for (int i = 0; i < teeth; ++i) {
        float a = delta * (i + .19f);
        V3 e = radial(a), f = radial(a + .5f * PI);
        pen(TOOTH, brass);
        plank(pt(a, .953f, 0), e, f, v3(.068f, delta * .246f, .063f) * r);
        pen(POLISHED, copper);
        plank(pt(a, .963f, .062f), e, f, v3(.038f, .14f * delta, .004f) * r);
        pen(LUMEN, hue * .93f);
        plank(pt(a, .986f, .069f), e, f, v3(.006f, .135f * delta, .004f) * r);
        pen(ALLOY, steel);
        cyl(pt(a, .837f, .069f), pt(a, .837f, .089f), .031f * r);
        pen(LUMEN, hue * 2.4f);
        sph(pt(a, .837f, .092f), .016f * r);
        if (large) {
            // An open second corolla of copper leaves behind the teeth.
            V3 p = pt(a, .747f, -.095f), q = pt(a, 1.24f + .112f * cosf(i * PI), -.18f);
            leaf(p, q, r * .117f, n, hue, .95f);
        }
    }
    rim(.893f, .066f, .014f, hue * 1.5f, LUMEN);
    rim(.787f, .067f, .014f, copper);
    rim(.762f, .07f, .011f, brass);
    rim(.677f, -.04f, .014f, hue * 2.6f, LUMEN);
    rim(.699f, -.04f, .026f, steel);
    for (int i = 0; i < 7; ++i) {
        float a = i * (2 * PI / 7) + yaw;
        V3 e = radial(a), f = radial(a + PI * .5f);
        pen(POLISHED, brass);
        plank(pt(a, .546f, .016f), e, f, v3(.23f, .062f, .041f) * r);
        pen(ALLOY, steel);
        plank(pt(a, .546f, .057f), e, f, v3(.19f, .029f, .002f) * r);
        pen(LUMEN, hue * 2.2f);
        plank(pt(a, .55f, .062f), e, f, v3(.18f, .008f, .003f) * r);
        for (int s : {-1, 1}) {
            pen(POLISHED, copper);
            tube([&](float t) { return pt(a + s * .36f * sq(t), .42f + .34f * t, .011f); }, 14, .018f * r);
        }
        pen(LUMEN, hue * 1.84f);
        sph(pt(a, .513f, .078f), .032f * r);
        if (large) {
            pen(POLISHED, brass);
            tube([&](float t) { return pt(a + sinf(t * PI) * .27f + .14f, .37f + .32f * t, .067f); }, 13,
                 .01f * r);
        }
    }
    axle(.39f, -.15f, .109f, steel);
    axle(.367f, .108f, .14f, brass);
    axle(.317f, .14f, .155f, hue * 2.3f, LUMEN);
    axle(.296f, .15f, .168f, copper);
    rim(.26f, .17f, .031f, brass);
    for (int i = 0; i < 14; ++i) {
        float a = i * 2 * PI / 14;
        pen(POLISHED, copper);
        sph(pt(a, .343f, .14f), .018f * r);
        pen(FILAMENT, hue * 2.6f);
        sph(pt(a + .13f, .228f, .19f), .024f * r);
    }
    pen(FILAMENT, hue * 7.3f);
    sph(o + n * (.17f * r), .193f * r);
}

static void lantern(V3 x, float k, V3 hue) {
    auto tier = [&](float a, float b, float d, int m, V3 dye) {
        pen(m, dye);
        cyl(x + rise(a * k), x + rise(b * k), k * d);
    };
    tier(-1.43f, -1.13f, .36f, POLISHED, copper);
    tier(-1.16f, -.98f, .86f, POLISHED, brass);
    tier(-.99f, -.85f, .71f, ALLOY, steel);
    tier(-.88f, .84f, .68f, FILAMENT, hue * 4.3f);
    tier(.81f, .96f, .86f, POLISHED, brass);
    tier(.96f, 1.13f, .99f, ALLOY, steel);
    tier(1.13f, 1.31f, .58f, POLISHED, brass);
    tier(1.31f, 1.52f, .28f, ALLOY, copper);
    pen(POLISHED, copper);
    for (int i = 0; i < 6; ++i) {
        V3 p = x + polar(i * PI / 3 + .18f, .726f * k);
        cyl(p - rise(k), p + rise(k), .049f * k);
    }
    pen(LUMEN, hue * 2.43f);
    sph(x - rise(1.43f * k), .226f * k);
}
static void festoon(V3 p, V3 q, float dip, int lamps, float r) {
    auto path = [&](float t) { return mix(p, q, t) - rise(dip * (4 * t * (1 - t))); };
    pen(POLISHED, brass);
    tube(path, 50, .43f);
    pen(LUMEN, honey * 1.22f);
    tube([&](float t) { return path(t) - rise(1.49f); }, 50, .16f);
    for (int i = 0; i < lamps; ++i) {
        V3 h = path((i + .5f) / lamps);
        float l = r * (.61f + .63f * h2(i, lamps));
        float drop = l * (2 + 1.1f * h2(i + 1, lamps));
        pen(POLISHED, copper);
        cyl(h, h - rise(drop), l * .091f);
        lantern(h - rise(drop), l, i % 4 == 0 ? scarlet : honey);
    }
}
static void stems() {
    Rng r{703193};
    auto branch = [&](V3 end, V3 swing, float size, int count, int lanterns) {
        V3 start = crate + rise(128) + polar(r.f() * 2 * PI, 42 * r.f());
        V3 b = start + rise((end.y - start.y) * .62f) + swing;
        V3 c = end - (end - start) * .24f - swing * .48f;
        auto stem = [&](float t) { return bow(start, b, c, end, t); };
        pen(ALLOY, steel);
        tube(stem, 61, size);
        for (int i = 0; i < 6; ++i) {
            pen(i % 3 == 0 ? LUMEN : POLISHED, i % 3 == 0 ? jade * 2 : (i % 2 ? copper : brass));
            tube(
                [&](float t) {
                    V3 d = norm(stem(t + .007f) - stem(t - .007f));
                    V3 x = norm(cross(d, front)), z = cross(x, d);
                    float a = i * 1.0472f + t * (6 + r.s % 5);
                    return stem(t) + (x * cosf(a) + z * sinf(a)) * size;
                },
                113, size * (i % 3 ? .206f : .123f));
        }
        for (int i = 0; i < count; ++i) {
            float t = (i + r.f()) / count * (lanterns ? .941f : .72f);
            V3 p = stem(t), d = norm(stem(t + .01f) - stem(t - .01f)), n = norm(cross(d, front));
            if (i % 2 == 0)
                n = -n;
            V3 tip = p + (n + d * .38f + front * dust(r)) * (size * (3.3f + 3 * r.f()) + 6);
            tip += rise(dust(r) * 11);
            V3 tint = mix(jade, lime, r.f() * .65f);
            leaf(p, tip, len(p - tip) * (.16f + r.f() * .11f), front + rise(.74f * dust(r)), tint,
                 .34f + .32f * r.f());
            pen(POLISHED, copper);
            cyl(p - d * .6f, p + d * .6f, size * 1.44f);
            if (i % 3 == 0) {
                pen(LUMEN, tint * 2.51f);
                cyl(p + d * .66f, p + d * 1.17f, size * 1.31f);
            }
            if (i % 5 == 2) {
                pen(FILAMENT, honey * 3);
                sph(tip, .9f);
            }
        }
        if (lanterns)
            lantern(end, size * 3.1f, lanterns == 1 ? amber : scarlet);
    };
    // The bouquet leans to the left. Large arcs and fine spirals break
    // up its edges, and several pendants weigh the connectors down.
    V3 left = {-122, 259, 890}, low = {-15, 228, 849}, right = {222, 268, 921};
    branch(mainBud, {-85, 24, 0}, 6.2f, 13, 0);
    branch(left, {22, 79, 6}, 4.6f, 13, 0);
    branch(low, {-45, 18, -30}, 4.12f, 10, 0);
    branch(right, {21, 37, 8}, 4.46f, 11, 0);
    branch({-191, 219, 842}, {-44, 110, -8}, 2.21f, 21, 1);
    branch({268, 207, 900}, {-35, 89, -46}, 2.41f, 18, 2);
    branch({-58, 341, 992}, {42, 22, 10}, 2.38f, 14, 2);
    branch({-159, 334, 941}, {-11, 32, 108}, 2.22f, 16, 1);
    branch({157, 247, 792}, {-51, 7, 54}, 2.23f, 11, 1);
    branch({72, 219, 780}, {61, 51, 6}, 2.41f, 7, 0);
    wheel(mainBud, 58, .28f, -.26f, mix(honey, sun, .26f), 26, true);
    wheel(left, 40, -.4f, -.24f, scarlet, 18, true);
    wheel(low, 33, .05f, .18f, jade, 16, false);
    wheel(right, 33, .45f, -.26f, amber, 16, false);
    wheel({72, 219, 780}, 21, -.31f, .25f, scarlet, 12, false);
    festoon(left, mainBud, 58, 6, 3.8f);
    festoon(mainBud, right, 39, 3, 3.6f);
    festoon({-189, 220, 841}, {-100, 155, 788}, 28, 3, 4.1f);
    // Smaller springs, several of which trail over the front edge.
    for (int i = 0; i < 32; ++i) {
        float a = r.f() * 2 * PI, b = r.f() * 35, reach = 63 + 68 * r.f(), lift = 38 + 67 * sq(r.f());
        V3 p = crate + rise(128) + polar(a, 60 * r.f()), u = polar(a, 1);
        V3 e = p + u * reach + rise(lift * (r.f() - .25f));
        auto path = [&](float t) {
            return bow(p, p + rise(lift), e + rise(.77f * lift), e, t) + polar(13 * t + b, 4 * sinf(t * PI));
        };
        float w = .46f + .86f * r.f();
        V3 hue = r.f() < .24f ? honey : mix(sea, jade, r.f());
        pen(ALLOY, copper);
        tube(path, 31, w);
        pen(LUMEN, hue * 2.9f);
        tube([&](float t) { return path(t) + front * w; }, 31, .38f * w);
        pen(FILAMENT, i % 4 == 0 ? scarlet * 5 : hue * 3.1f);
        sph(e, 2.1f * w);
        for (int j = 0; j < 8; ++j) {
            V3 x = path(.27f + .09f * j);
            V3 d = u + polar(a + PI * .5f, 1.61f * (j % 2 ? 1 : -1)) + rise(.69f + dust(r));
            float k = 3 + 6 * r.f();
            leaf(x, x + d * k, .33f * k, front + rise(.66f), hue, .11f + .4f * r.f());
        }
    }
}

static V3 clouds(float x, float y) {
    float a = fbm2(x * .004f, y * .011f, 5) - .5f;
    float b = fbm2(x * .008f + a, y * .031f - 2 * a, 5);
    float v = sm(21, 257, y + a * 57 + b * 52);
    V3 c = mix(ink * 1.43f, sea * .082f + plum * .065f, v);
    c += plum * (.033f * sm(.44f, .68f, b));
    c += scarlet * (.14f * bell((x - 233) / 225, (y - 256) / 74));
    for (int i = 0; i < 3; ++i) {
        float t = fbm2(i * 63 + x * .009f, 4 + i, 6);
        float k = 248 - 75 * t + i * 15 - 67 * sm(177, 0, x) - 74 * sm(763, 1020, x);
        if (y >= k)
            c = mix(c, ink * 1.4f + plum * .057f, .58f + .17f * i);
    }
    return c;
}

// Render the far bank through a longer focus setting. This plate also
// supplies the rough reflections in the water behind the warehouse.
static void bank() {
    Rng r{258179};
    V3 eye = rise(18);
    auto at = [](float x, float z) { return v3((x - 480) * z / focal, 0, z); };
    for (int i = -22; i < 23; ++i) {
        float x = i * 29 + 445;
        float h = 3 + 11 * r.f() + 13 * sm(300, 0, x) + 14 * sm(683, 931, x);
        port::block(r, at(x, 298 + 36 * r.f()), 5, 4, h, .26f * r.f());
    }
    port::reef(r, at(111, 258), 58, 37, 19, .16f);
    port::reef(r, at(859, 293), 72, 41, 21, -.13f);
    port::crane(at(245, 227), 1, 22);
    port::dock(at(-5, 221), at(248, 217), 1.7f);
    port::dock(at(733, 242), at(985, 236), 1.93f);
    for (int i : {0, 1, 2, 3, 4, 5}) {
        float x[] = {-17, 119, 242, 563, 789, 954};
        V3 p = at(x[i], 186 + 14 * r.f());
        if (i == 4) {
            p = at(801, 182);
            port::ferry(p, -.31f, 2.05f);
            V3 h = p + rise(28) + v3(2, 0, 0);
            pen(port::IRON, port::bronze);
            cyl(p + rise(3), h, .27f);
            for (int s : {-1, 1}) {
                V3 foot = p + polar(-.31f, s * 18) + rise(5);
                pen(port::IRON, port::bronze);
                cyl(foot, h, .09f);
                for (int j = 1; j < 9; ++j)
                    port::light(mix(foot, h, j / 9.f), .17f, j % 2 ? scarlet * 6 : honey * 3.7f);
            }
            port::light(h, .47f, honey * 9);
            continue;
        }
        port::ferry(p, .61f * dust(r), .82f + .4f * r.f());
        V3 h = p + rise(19 + 6 * r.f());
        pen(port::IRON, port::bronze);
        cyl(p + rise(3), h, .13f);
        for (int s : {-1, 1}) {
            V3 foot = p + v3(s * 8, 3, 0);
            cyl(foot, h, .063f);
            for (int j = 1; j < 7; ++j)
                port::light(mix(foot, h, j / 7.f), .139f, honey * (1 + 2 * r.f()));
            pen(port::IRON, port::bronze);
        }
        port::light(h, .236f, scarlet * 5);
    }
    build_bvh();
    scale = 3;
    init(380);
#pragma omp parallel for schedule(dynamic, 5)
    for (int j = 0; j < plate.h; ++j) {
        for (int i = 0; i < plate.w; ++i) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            V3 d = ray(x, y);
            Hit h;
            float t = d.y < 0 ? -eye.y / d.y : 5000;
            V3 c;
            auto shade = [&](V3 p, V3 dir, Hit g) {
                V3 world = p + dir * g.t;
                float f = sm(122, 316, world.z);
                V3 a = port::shade(p, dir, g);
                return a * (.93f - .68f * f) + plum * (.031f * f) + sea * (.023f * sm(93, 233, world.z));
            };
            if (trace_prims(eye, d, .01f, t, &h, false))
                c = shade(eye, d, h);
            else if (y < 285)
                c = clouds(x, y);
            else {
                float b = fbm2(x * .029f, y * .44f, 5) - .5f;
                float a = fbm2(x * .053f + b * 2, y * .62f, 4) - .5f;
                V3 q = d - v3(.056f * a, 2 * (d.y + b * .20f + a * .14f), 0);
                q = norm(q);
                c = sea * .019f + ink * .6f;
                if (trace_prims(eye + d * t, q, .01f, 300, &h, false))
                    c += shade(eye + d * t, q, h) * .52f;
                else
                    c += plum * .037f + sea * (.061f * sq(b + .5f));
            }
            plate.p[j * plate.w + i] = c;
        }
    }
    prims.clear();
    for (int i = 0; i < 750; ++i)
        gem(pt(r.f() * 960, 29 + r.f() * 148), .15f + .36f * r.f(), mix(ice, amber, r.f()) * sq(r.f()), .28f);
    Img soft = plate;
#pragma omp parallel for
    for (int j = 0; j < plate.h; ++j)
        for (int i = 0; i < plate.w; ++i) {
            V3 s = {};
            for (int y = -5; y <= 5; ++y)
                for (int x = -5; x <= 5; ++x)
                    if (x * x + y * y < 27)
                        s += plate.get(i + x, j + y);
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            float clarity = .06f + .41f * sm(194, 316, y) * gauss((x - 796) / 149);
            soft.p[j * plate.w + i] = mix(s / 89.f, plate.p[j * plate.w + i], clarity);
        }
    plate = std::move(soft);
}

// Wind three strands at a constant pitch measured along the cable. The
// rope is laid nearly flat so its local frame can be held upright.
template <class F> static void hawser(F curve, int n, float r) {
    float angle = 0;
    V3 last[3], p = curve(0);
    int prior[3] = {-1, -1, -1};
    pen(ROPE, YELLOW);
    for (int i = 0; i <= n; ++i) {
        float t = float(i) / n;
        V3 q = curve(t), heading = norm(curve(t + .0001f) - curve(t - .0001f));
        V3 side = norm(cross(heading, up)), lift = cross(side, heading);
        angle += len(q - p) * .94f / r;
        for (int j = 0; j < 3; ++j) {
            float a = angle + j * 2 * PI / 3;
            V3 centre = q + (side * cosf(a) + lift * sinf(a)) * (r * .43f);
            if (i) {
                int id = rcone(last[j], centre, r * .59f, r * .59f);
                // The two spare axes of a round segment carry the strand
                // tangents at its ends so the highlight follows the twist.
                Prim &seg = prims[id];
                seg.Vv = seg.Wv = seg.U;
                if (prior[j] >= 0) {
                    Prim &a = prims[prior[j]];
                    seg.Vv = a.Wv = norm(a.U + seg.U);
                }
                prior[j] = id;
            }
            last[j] = centre;
        }
        p = q;
    }
}
static void pier() {
    // Mooring posts and a coiled hawser at the near edge of the pier.
    auto post = [](V3 o, float s) {
        auto band = [&](float a, float b, float d, V3 col, int mat = ALLOY) {
            pen(mat, col);
            cyl(o + rise(a * s), o + rise(b * s), d * s);
        };
        band(-2, 4, 32, steel);
        band(4, 10, 24, copper);
        band(10, 50, 16, steel);
        band(45, 51, 18, brass, POLISHED);
        band(50, 55, 24, copper);
        band(55, 57, 22, brass, POLISHED);
        band(57, 59, 20, steel);
        band(59, 59.4f, 17, copper);
        band(59.4f, 59.7f, 16, steel);
        band(52, 53, 24.15f, brass, POLISHED);
        band(46, 46.5f, 18.15f, steel);
        band(43, 45, 17.3f, copper);
        band(39.5f, 41, 16.62f, brass, POLISHED);
        band(6, 7, 24.07f, steel);
        for (int i = 0; i < 12; ++i) {
            V3 e = polar(i * PI / 6, 1), p = o + e * 13 * s;
            pen(POLISHED, brass);
            cyl(p + rise(59.6f * s), p + rise(60.51f * s), 1.47f * s);
            pen(ALLOY, copper);
            cyl(p + rise(60.4f * s), p + rise(60.8f * s), .72f * s);
            V3 q = o + rise(53 * s) + e * 24 * s;
            cyl(q - e * (.4f * s), q + e * (.38f * s), 1.11f * s);
        }
        for (int i = 0; i < 8; ++i) {
            V3 p = o + polar(i * PI / 4, 28 * s);
            pen(POLISHED, brass);
            cyl(p + rise(4 * s), p + rise(6 * s), 2 * s);
        }
        hawser([&](float t) { return o + polar(7 * PI * t, 20 * s) + rise((14 + 26 * t) * s); }, 365,
               3.8f * s);
    };
    post({-330, 0, 605}, 1.36f);
    post({-518, 0, 1100}, .85f);
    post({541, 0, 1034}, 1.23f);

    hawser(
        [&](float t) { return bow({-357.2f, 54, 605}, {-385, 5, 745}, {-500, 4, 920}, {-501, 12, 1100}, t); },
        351, 4);
    hawser([&](float t) { return bow({516.4f, 49, 1034}, {466, 1, 991}, {382, 3, 743}, {338, 7, 541}, t); },
           387, 3.5f);
    hawser(
        [&](float t) { return bow({-302.8f, 19, 605}, {-302, 12, 574}, {-231, 4, 534}, {-174, 4, 536}, t); },
        116, 4);
    hawser([&](float t) { return v3(-170, 4, 601) + polar(10 * PI * t - PI * .52f, 65 - 46 * t); }, 991, 4);
    festoon({-455, 414, 688}, {-467, 279, 1067}, 75, 7, 6);
    festoon({316, 212, 1095}, {590, 421, 805}, 83, 8, 7.8f);
    for (auto p : {v3(-467, 0, 1067), v3(316, 0, 1095)}) {
        float high = p.x < 0 ? 88 : 0;
        pen(WOOD, BROWN);
        cyl(p, p + rise(224 + high), 4.7f);
        pen(ALLOY, copper);
        cyl(p, p + rise(6), 9.3f);
        cyl(p + rise(6), p + rise(17), 6.3f);
        pen(LUMEN, honey * 2);
        cyl(p + rise(12), p + rise(13), 6.5f);
        pen(POLISHED, brass);
        for (int j = 0; j < 4; ++j)
            cyl(p + rise(25 + j * 5), p + rise(28 + j * 5), 5.3f);
        pen(POLISHED, copper);
        for (int j = 0; j < 4; ++j)
            cyl(p + rise(185 + high + j * 11), p + rise(188 + high + j * 11), 5.5f);
        lantern(p + rise(232 + high), 9, amber);
    }
}

static bool trace(V3 o, V3 d, float far, Hit &h) {
    float start = .004f;
    for (int i = 0; i < 14; ++i) {
        if (!trace_prims(o, d, start, far, &h, false))
            return false;
        const Prim &p = prims[h.id];
        if (p.mat != LEAF)
            return true;
        float x = h.lp.x / p.h.x, y = h.lp.y / p.h.y;
        if (fabsf(y) < (1 - x * x) * (.88f - .24f * x))
            return true;
        start = h.t + .004f;
    }
    return false;
}
static V3 metal(V3 o, V3 d, Hit hit) {
    const Prim &p = prims[hit.id];
    V3 x = o + d * hit.t, n = hit.n, l = hit.lp;
    float facing = sat(-dot(d, n)), edge = 1 - facing;
    if (p.mat == FILAMENT) {
        if (p.type == SPH)
            return p.col * (.22f + .94f * sq(facing));
        float k = hit.lp.y / p.h.y;
        return p.col * (.39f + 1.28f * gauss((k - .45f) * 3)) * (.34f + .66f * facing);
    }
    if (p.mat == LUMEN)
        return p.col * (.57f + .43f * facing);
    if (p.mat == LEAF) {
        float a = l.x / p.h.x, b = l.y / p.h.y, y = fabsf(b);
        float vein = gauss(53 * (fr((a - y * .45f) * 4.13f) - .5f)) * sm(.8f, .11f, y);
        float rim = gauss(31 * (y - (1 - a * a) * (.88f - .24f * a) + .034f));
        float k = (.21f + .16f * n.y + .4f * facing) * (.48f + .39f * b + .23f * a);
        k += .44f * gauss((b - .23f + .34f * a) * 8) * (.61f + .4f * n.y);
        return p.col * (p.cutA * (k + 1.1f * rim + .48f * vein + 1.6f * gauss(23 * b))) + honey * (.1f * rim);
    }
    V3 col = p.col;
    float bevel = 0;
    if (p.type == BOX) {
        int face = hit.face % 3;
        V3 q = {p.h.x - fabsf(l.x), p.h.y - fabsf(l.y), p.h.z - fabsf(l.z)};
        float w = p.mat == TOOTH ? .45f : .73f;
        for (int i = 0; i < 3; ++i)
            if (i != face) {
                float a = sm(w, 0, axis(q, i));
                bevel += a;
                n += (i == 0 ? p.U : i == 1 ? p.Vv : p.Wv) * copysignf(a * .73f, axis(l, i));
            }
        n = norm(n);
    }
    if (p.type == CYL && p.mat != WOOD) {
        // The curved lip of a screw head or turned brass collar picks up
        // a sliver of the opposite shore.
        float w = fminf(.73f, fminf(.29f * p.h.x, .43f * p.h.y));
        if (hit.face == 1) {
            float r = hypotf(l.x, l.z);
            bevel = sm(p.h.x - w, p.h.x, r);
            n = norm(n + (p.Vv * l.x + p.Wv * l.z) * (.89f * bevel / fmaxf(.01f, r)));
        } else {
            bevel = sm(w, 0, fminf(l.y, p.h.y - l.y));
            n = norm(n + p.U * copysignf(.89f * bevel, l.y - p.h.y * .5f));
        }
    }
    if (p.mat == ROPE && p.type == RCONE) {
        V3 tangent = norm(mix(p.Vv, p.Wv, sat(l.y / p.h.y)));
        V3 normal = n - tangent * dot(tangent, n);
        if (dot(normal, normal) > .08f)
            n = norm(normal);
    }
    float metal = p.mat == POLISHED || p.mat == TOOTH ? .87f : p.mat == FACE ? .37f : .16f;
    float k = fbm3(x * .32f, 3);
    if (p.mat == ROPE || p.mat == WOOD) {
        float ridges = sinf(x.x * 3.17f + x.y * 4.07f + x.z * 2.18f);
        float twist = fbm3(x * 1.73f, 3);
        col *= .48f + .86f * twist;
        col *= .184f + .22f * k + .048f * ridges;
        metal = .052f;
    }
    V3 a = norm(v3(-.52f, .69f, -.58f)), b = norm(v3(.85f, .16f, .53f));
    V3 light = (ice * .09f + plum * .08f) * (1.07f + .42f * n.y) + sea * (.38f * sat(dot(n, a))) +
               scarlet * (.87f * sat(dot(n, b)));
    V3 z = d - n * (2 * dot(n, d));
    V3 glint = honey * (2.3f * gauss((z.y - .45f) * 16) + 2.6f * gauss((z.x - .19f) * 32)) +
               jade * (1.55f * gauss((z.y + .22f) * 13) + 2.96f * gauss((z.x + .76f) * 31));
    glint += ice * (3.2f * gauss((z.x + .52f * z.y + .22f) * 54));
    if (x.y < 120) {
        float streaks = .73f + .32f * fbm2(x.x * .4f + x.z * .13f, x.y * 4, 3);
        glint *= streaks * (.39f + .43f * n.y + .41f * k);
        V3 shine = honey * (gauss((z.y - .35f) * 37) + .15f * gauss((z.y - .32f) * 13)) +
                   scarlet * (.68f * gauss((z.x + .14f) * 17));
        glint += shine * streaks;
    }
    auto point = [&](V3 lamp, V3 hue, float rad) {
        V3 r = lamp + move - x;
        float dist = len(r);
        V3 l = r / (dist + .01f);
        float strength = 1 / (1 + sq(dist / rad));
        light += hue * (strength * (.12f + 2.67f * sat(dot(n, l))));
        glint += hue * (12 * strength * powf(sat(dot(l, z)), 32));
    };
    point(mainBud, honey, 62);
    point({-110, 255, 890}, scarlet, 48);
    point({28, 173, 841}, jade, 86);
    point({-70, 34, 575}, honey, 32);
    float ao = .42f + .41f * sm(0, 162, x.y) + .33f * k;
    if (p.mat != FACE) {
        V3 l = norm(n + v3(.38f, .79f, -.44f));
        if (trace_prims(x + n * .025f, l, .018f, 11, nullptr, true))
            ao *= .44f;
    }
    V3 out =
        col * light * (ao * (.86f + k * .19f)) + (glint + ice * (.22f * sq(edge))) * metal * (.27f + col.y);
    out += honey * (.126f * bevel * ao);
    if (p.mat == FACE) {
        float u = l.x / p.h.x, v = l.y / p.h.y;
        float q = gauss((v + .41f * u - .26f) * 5) + .62f * gauss((v + .41f * u - .42f) * 25);
        float strips = sm(.68f, .22f, fabsf(v)) * sm(.71f, .84f, fabsf(u)) * sm(.95f, .86f, fabsf(u));
        float dash = sm(.04f, .02f, fabsf(fr(7 * v + 2 * u) - .5f));
        float r = fmaxf(fabsf(u), fabsf(v));
        float under = gauss((v + .45f) * 2.93f);
        float vent =
            sm(.03f, .01f, fabsf(fr(19 * u) - .5f)) * sm(.49f, .29f, fabsf(u)) * gauss((v + .61f) * 26);
        out *= .11f + .21f * under;
        out += sea * (.025f + .14f * q + strips * (.32f * dash + .05f) + .68f * gauss((r - .81f) * 113));
        float depth = fbm2(l.x * .045f, l.y * .052f, 5);
        float tide = gauss(2.5f * v + 2 * depth + .3f * sinf(11 * u + depth));
        out += jade * (.23f * gauss((v + .78f * u - .26f) * 19) + .21f * under * sq(1 + u));
        out += sea * (.16f * tide * depth);
        out *= .89f + .25f * depth;
        out += honey * (1.68f * vent + .32f * gauss((r - .78f) * 163));
        float frame = sm(.04f, .13f, 1 - r) * sm(.054f, .12f, fabsf(fabsf(u) - .61f));
        out *= (.18f + .81f * frame) * (.64f + .23f * k + .19f * sq(facing)) * (1 - .61f * sm(.18f, .77f, v));
    }
    return out;
}

static V3 reflected(V3 x, V3 d) {
    Hit hit;
    if (trace(x, d, 1360, hit))
        return metal(x, d, hit);
    V3 p = project(d);
    return read(p.x, p.y);
}
static V3 paving(V3 x, V3 d) {
    float q = x.z * .021f - x.x * .004f, u = x.x * .011f + x.z * .0022f;
    float f = fbm2(.11f * x.x, .11f * x.z, 5) - .5f;
    float g = fbm2(.18f * x.x + 3 * f, .14f * x.z + 11, 4) - .5f;
    q += .041f * f;
    u += .019f * g + .51f * floorf(q);
    float cell = h2(int(floorf(u)), int(floorf(q)));
    float a = fr(u) - .5f, b = fr(q) - .5f;
    float edge = fminf((.5f - fabsf(a)) * 86, (.5f - fabsf(b)) * 46);
    float flat = sm(0, 2.7f, edge);
    float wet = sm(.36f, .62f, fbm2(x.x * .021f, x.z * .014f, 4) + f * .31f);
    float rough = .042f + .093f * (1 - wet) + .14f * (1 - flat);
    V3 slope = {f + .27f * a, g + .22f * b, 0};
    V3 n = norm(v3(slope.x * rough, 1, slope.y * rough));
    V3 mirror = reflected(x, d - n * (2 * dot(d, n)));
    V3 off = x - crate - move;
    float gap = fmaxf(fabsf(dot(off, polar(-.424f, 1))), fabsf(dot(off, polar(PI * .5f - .424f, 1)))) - 145;
    float shadow = sm(-5, 42, gap);
    float contact = trace_prims(x, v3(0, 1, 0), .01f, 10, nullptr, true) ? .28f : 1;
    V3 c = ink * (1.4f + .71f * g) + sea * (.019f + .018f * cell + .016f * f);
    c += jade * (.17f * bell((x.x + 69) / 154, (x.z - 748) / 142));
    c += sea * (.08f * gauss((gap - 5) * .023f));
    c += honey * (.052f * gauss((fabsf(x.x) - 431) / 106));
    c += sun * (.081f * bell((x.x - 314) / 73, (x.z - 1034) / 147));
    V3 sheen = mirror * ((.19f + .27f * wet + .13f * cell) * (.28f + .72f * flat) * (.35f + .65f * shadow));
    float spec = sm(.14f, .4f, 1 - flat) * flat * (.33f + .71f * cell) * sm(-.1f, .31f, f);
    return ((c * (.86f + .63f * f + .51f * g) + honey * (spec * .29f)) *
                ((.13f + .87f * flat) * (.09f + .91f * shadow)) +
            sheen) *
           contact;
}
static V3 scene(V3 d) {
    float t = d.y < 0 ? -cam.pos.y / d.y : 1e5f;
    V3 p = project(d);
    V3 x = cam.pos + d * t;
    Hit h;
    V3 c;
    if (trace(cam.pos, d, t, h)) {
        c = metal(cam.pos, d, h);
        t = h.t;
    } else if (x.z <= 1123)
        c = paving(x, d);
    else
        c = read(p.x, p.y);
    auto aura = [&](V3 o, V3 hue, float size, float power) {
        float q = dot(o - cam.pos, d), r = len(o - cam.pos - d * q);
        c += hue * (power * (gauss(r / size) + .18f * gauss(r / (size * 3))) * sm(-size, size, t - q));
    };
    aura(mainBud + move, honey, 52, .32f);
    aura({-230, 259, 890}, scarlet, 36, .29f);
    aura({-90, 145, 833}, sea, 77, .14f);
    aura({-467, 320, 1067}, honey, 36, .15f);
    aura({316, 232, 1095}, honey, 36, .15f);
    aura({537, 112, 1010}, honey, 67, .074f);
    return c + sample(mist, p.x, p.y);
}
static void release() {
    mist = std::move(plate);
    init(540);
    Rng r{822971};
    auto streak = [&](const Path &path, V3 hue, float strength, float scatter) {
        for (int i = 0; i < 35; ++i) {
            float a = dust(r), b = dust(r), c = dust(r);
            float size = .109f + .38f * sq(r.f());
            float e = strength * (.09f + .77f * sq(r.f()));
            V3 prev{};
            for (int j = 0; j <= 250; ++j) {
                float t = j / 250.f;
                V3 mid = path(t);
                V3 v = norm(path(t + .003f) - path(t - .003f));
                V3 n = pt(-v.y, v.x);
                V3 q = mid + n * (scatter * (a + b * sinf(7 * t + c) + c * cosf(13 * t)));
                float val = e * sm(.01f, .31f, t) * sm(1, .48f, t) * (.82f + .37f * sinf(15 * t + a));
                if (j)
                    silk(prev, q, size, hue * val);
                prev = q;
                if (r.f() > .84f)
                    dotlight(q + n * (dust(r) * scatter * .84f), .19f + .6f * sq(r.f()),
                             hue * (6 * val * sq(r.f())));
            }
        }
        for (int k = 0; k < 47; ++k) {
            float t = r.f();
            V3 p = path(t) + pt(dust(r), dust(r)) * (scatter * 2);
            float w = 1 + 6 * sq(r.f());
            float fade = sm(0, .12f, t) * sm(1, .75f, t);
            cargo(p, w, r.f() * PI, hue, .62f * fade, strength * (.29f + 1.42f * sq(r.f())), r);
        }
    };
    streak({{339, 256}, {426, 226}, {568, 231}, {664, 166}, {620, 85}, {539, 104}, {548, 141}}, jade, .91f,
           8);
    streak({{411, 242}, {534, 188}, {684, 228}, {765, 183}, {754, 162}}, lime, .28f, 6);
    streak({{328, 229}, {213, 213}, {175, 145}, {232, 89}, {303, 116}}, honey, .81f, 6);
    streak({{286, 262}, {306, 197}, {394, 162}, {461, 169}, {520, 209}}, ice, .24f, 6);
    flare(pt(446, 118), honey, 1.71f);
    flare(pt(277, 166), scarlet, 1.26f);
    flare(pt(365, 190), jade, .98f);
    flare(pt(577, 162), honey, .81f);
    flare(pt(664, 166), jade, .91f);
    flare(pt(182, 128), honey, .69f);
    dotlight(pt(446, 118), 17, honey * .74f);
    dotlight(pt(345, 241), 26, jade * .22f);
    dotlight(pt(233, 328), 44, jade * .031f);
    dotlight(pt(502, 396), 37, sea * .044f);
    // Scatter bright seed packets around the opening flowers.
    auto swarm = [&](V3 p, V3 hue, float radius) {
        dotlight(p, radius, hue * .053f);
        for (int i = 0; i < 1240; ++i) {
            V3 q = p + pt(dust(r), dust(r)) * radius;
            float val = .052f + sq(sq(r.f())) * 1.4f;
            if (i % 147 == 0)
                gem(q, .64f, hue * (val * 6), 1.4f);
            else
                dotlight(q, .11f + .51f * sq(r.f()), hue * val);
        }
    };
    swarm(pt(196, 130), honey, 26);
    swarm(pt(618, 94), jade, 28);
    swarm(pt(655, 176), jade, 26);
    swarm(pt(422, 72), honey, 22);
    swarm(pt(268, 191), scarlet, 23);
    swarm(pt(366, 248), ice, 27);
    for (V3 p : {pt(12, 96), pt(44, 140), pt(90, 181), pt(255, 106), pt(348, 108), pt(850, 220), pt(876, 190),
                 pt(922, 158)})
        dotlight(p, 18, sun * .083f);
    flare(pt(135, 135), honey, 1.15f);
    flare(pt(706, 201), honey, .95f);
    std::swap(plate, mist);
}
static void pollen() {
    Rng r{193776};
    for (int i = 0; i < 1627; ++i) {
        float h = 148 + 230 * sq(r.f());
        V3 p = crate + rise(h) + v3(dust(r) * (187 + 72 * sm(164, 312, h)), 0, dust(r) * 112 - 41);
        float k = r.f(), t = sm(391, 302, h) * sm(365, 186, fabsf(p.x - 55));
        V3 dye = r.f() < .28f ? honey : mix(jade, lime, r.f());
        pen(LUMEN, dye * (.24f + 3 * sq(r.f())));
        if (t > .01f)
            sph(p, t * (.097f + sq(k) * .88f));
    }
}
} // namespace garden
static void build_scene() {
    using namespace garden;
    set_camera({0, 161, 0}, {0, 161, 1}, focal / 540.f);
    EXPOSURE = .77f;
    BLOOM = 1.67f;
    VIGN = .65f;
    TOP_CALM = .53f;
    bank();
    release();
    box();
    stems();
    pollen();
    for (Prim &p : prims)
        p.c += move;
    pier();
}
static V3 radiance(V3 d) {
    return garden::scene(garden::ray(480 + garden::focal * d.x / d.z, 270 - garden::focal * d.y / d.z));
}
