// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/packages.h"
#include "tide/port.h"
#include "tide/dawn.h"

namespace roads {
using namespace port;
const V3 eye = {94, 20, 546};

static P screen(V3 x) {
    V3 d = x - eye;
    return pt(480 + f * d.x / d.z, level - f * d.y / d.z);
}
static V3 quay(float x, float h, float z) { return {eye.x + (x - 480) * (z - eye.z) / f, h, z}; }
static void spire(float x, float z, float h, float w, V3 accent, int style) {
    V3 p = quay(x, 0, z);
    auto ring = [&](float y, float half, float radius, V3 c, int material) {
        pen(material, c);
        cyl(p + rise(y - half), p + rise(y + half), radius);
    };
    ring(h * .36f, h * .36f, w, slate * .42f, GLASS);
    ring(h * .83f, h * .157f, w * .77f, slate * .77f, GLASS);
    for (int j = 0; j < 4; j++) {
        float t = .49f + .152f * j;
        float radius = j < 2 ? w : w * .77f;
        ring(h * t, .91f, radius * 1.25f, bronze, IRON);
        ring(h * t + .92f, .12f, radius * 1.22f, accent * 1.7f, SHINE);
        ring(h * t + 1.47f, .62f, radius * 1.14f, slate, ENAMEL);
        for (int k = 0; k < 14; k++) {
            V3 a = p + polar(2 * PI * k / 14, radius * 1.15f);
            post(a + rise(h * t + 1), 1.65f, .39f, gilt * 4);
        }
    }
    for (int i = 0; i < 12; i++) {
        float a = i * PI / 6 + .071f;
        V3 n = polar(a, 1);
        auto rib = [&](float y0, float r0, float y1, float r1) {
            V3 b = p + n * r0 + rise(y0), e = p + n * r1 + rise(y1);
            pen(IRON, gilt * .59f);
            cyl(b, e, .37f);
            shine(accent * 1.88f);
            cyl(b + n * .36f, e + n * .36f, .13f);
        };
        rib(h * .17f, w, h * .63f, w);
        rib(h * .63f, w, h * .78f, w * .77f);
        rib(h * .78f, w * .77f, h * .97f, w * .77f);
        V3 last{};
        for (int j = 0; j <= 13; j++) {
            float t = j / 13.f;
            float r = style ? .4f + .42f * cosf(t * PI * .76f) : .16f + .68f * sq(1 - t);
            V3 next = p + rise(h * .97f + w * 2.1f * t) + n * (w * r);
            if (j) {
                pen(IRON, gilt);
                cyl(last, next, .29f);
                if (i % 2 == 0) {
                    shine(accent * 2.35f);
                    cyl(last + n * .26f, next + n * .26f, .119f);
                }
            }
            last = next;
        }
    }
    ring(h + .51f * w, .65f * w, .32f * w, accent * 1.67f, LAMP);
    ring(h + 1.4f * w, .89f * w, .144f * w, gilt * .42f, ENAMEL);
    ring(h + 2.04f * w, .47f, w * .25f, accent * 3, SHINE);
    chimney(p + rise(h + 2.12f * w), 7);
}
} // namespace roads
#include "tide/terraces.h"
namespace roads {
static void district() {
    port::build();
    Rng g{913};
    reef(g, quay(484, 0, 983), 67, 44, 57, .21f);
    reef(g, quay(802, 0, 992), 76, 62, 49, -.14f);
    reef(g, quay(712, 0, 1002), 57, 52, 67, .29f);
    reef(g, quay(903, 0, 1076), 71, 50, 28, .18f);
    for (int i = 0; i < 85; i++) {
        float x = 357 + 554 * g.f();
        float h = (27 + sq(g.f()) * 58) * (.5f + gauss((x - 660) / 181));
        block(g, quay(x, 0, 1090 + g.f() * 84), 4 + 5 * g.f(), 5 + 6 * g.f(), h, .062f + g.f() * .37f);
    }
    spire(531, 950, 126, 10, mint, 1);
    terrace(g, 488, 948, 94, 13, 5);
    terrace(g, 417, 922, 54, 15, 3);
    terrace(g, 690, 955, 113, 17, 6);
    spire(730, 1023, 149, 8, mint, 1);
    terrace(g, 771, 958, 68, 9, 3);
    spire(828, 998, 96, 9, vermilion, 0);
    terrace(g, 875, 1062, 62, 11, 4);
    terrace(g, 560, 897, 72, 10, 3);
    reef(g, quay(391, 0, 951), 39, 46, 21, .27f);
    dock(quay(341, 0, 915), quay(426, 0, 889), 4.8f);
    cable(quay(418, 51, 921), quay(531, 113, 950), 22);
    cable(quay(530, 112, 950), {190, 82, 900}, 12);
    cable({190, 81, 900}, quay(730, 127, 1023), 18);
    cable(quay(730, 127, 1023), quay(828, 83, 998), 17);
    viaduct(quay(413, 34, 930), quay(531, 55, 942), 16);
    viaduct(quay(679, 64, 978), quay(830, 34, 994), 17);
    viaduct(quay(788, 19, 940), quay(909, 14, 1018), 13);
    dock(quay(855, 0, 966), quay(932, 0, 987), 5);
    crane(quay(888, 5, 980), 1, 32);
    crane(quay(909, 5, 982), 1, 22);
    // On the old crossing the sidelights of the harbour launch shine
    // between brass fenders. The mounting points follow its local axes.
    V3 ferryPos = station(626, 0, 699), fore = polar(-.21f, 1.22f), side = polar(-.21f - PI * .5f, 1.22f);
    for (int j = 0; j < 16; j++) {
        V3 p = ferryPos + fore * (1.15f * j - 9.6f) + side * 2.15f;
        pen(IRON, bronze);
        cyl(p + rise(.62f), p + rise(2.65f), .094f);
        if (j % 2 == 0) {
            cyl(p + rise(2.65f), p + rise(3.84f), .056f);
            light(p + rise(3.81f), .125f, gilt * 6);
        }
    }
    pen(IRON, bronze);
    boxY(ferryPos - fore * 4 + rise(8.07f), {1.35f, .44f, 2.53f}, -.21f);
    for (int j = 0; j < 3; j++) {
        V3 p = ferryPos - fore * 4 + rise(7.8f + j * .32f);
        shine(j == 1 ? mint * .71f : gilt * .84f);
        boxY(p, {1.45f, .051f, 2.61f}, -.21f);
    }
}

// The returned cargo still shines just below the surface. On each
// boat's curved track place a pair of Kelvin wakes and a fainter centre line.
static void homeward(Rng &g, float x, float y, float yaw, float size, float bend) {
    V3 bow = quay(x, 0, eye.z + f * eye.y / (y - level));
    ferry(bow, yaw, size);
    V3 ahead = polar(yaw, size), side = polar(yaw + PI * .5f, size);
    // Gilt strakes turn up at both ends. Brass-rimmed ports are set
    // into the bulwarks, just above the waterline.
    auto hull = [&](float a, float b, float h) { return bow + ahead * a + side * b + rise(h * size); };
    for (int s : {-1, 1}) {
        auto rail = [&](float t, float y) {
            float tip = sm(.74f, 1, t);
            return hull(21.4f * t - 10, s * (2.21f - .38f * tip + .13f * sinf(t * PI)),
                        y + 1.32f * tip + .63f * sm(.24f, 0, t));
        };
        for (int j = 0; j < 40; j++) {
            float u = j / 40.f, v = (j + 1) / 40.f;
            pen(IRON, bronze * 1.9f);
            beam(rail(u, 1.36f), rail(v, 1.36f), size * .89f, size * .117f);
            shine(gilt * 1.16f);
            cyl(rail(u, 2.24f), rail(v, 2.24f), size * .053f);
            shine(mint * .81f);
            cyl(rail(u, .52f), rail(v, .52f), size * .064f);
            if (j % 3 == 2) {
                V3 a = rail(u, 1.38f);
                pen(IRON, gilt);
                cyl(a, a + side * (s * .26f), size * .31f);
                shine(j % 2 ? mint * 1.9f : gilt * 2.21f);
                cyl(a + side * (s * .24f), a + side * (s * .28f), size * .198f);
            }
        }
        pen(IRON, gilt);
        for (int k = -5; k <= 3; k++)
            cyl(hull(k, 2.04f * s, 3), hull(k, 2.04f * s, 4.12f), .048f * size);
    }
    // Fold the gunwales around a low transom.
    pen(IRON, bronze);
    boxY(hull(-10, 0, 1.38f), v3(.21f, 1.46f, 2.24f) * size, yaw);
    for (float h : {.53f, 1.03f, 2.54f, 2.82f}) {
        shine(h < 1 ? mint * .78f : gilt * .94f);
        cyl(hull(-10.19f, -2.29f, h), hull(-10.19f, 2.29f, h), size * .065f);
    }
    for (int i = -1; i <= 1; i++) {
        pen(IRON, gilt);
        cyl(hull(-10.13f, i * 1.16f, 1.79f), hull(-10.34f, i * 1.16f, 1.79f), size * .39f);
        shine(i ? gilt * 1.2f : vermilion * 2.9f);
        cyl(hull(-10.34f, i * 1.16f, 1.79f), hull(-10.39f, i * 1.16f, 1.79f), size * .26f);
    }
    pen(IRON, bronze);
    boxY(hull(-1, 0, 4.66f), v3(6.12f, .16f, 2.31f) * size, yaw);
    shine(gilt * 1.05f);
    boxY(hull(-1, 0, 4.56f), v3(6.16f, .072f, 2.32f) * size, yaw);
    V3 mast = bow + ahead + rise(size * 8.7f);
    pen(IRON, gilt * .8f);
    cyl(mast, mast + rise(4 * size), size * .13f);
    light(mast + rise(size * 4), size * .36f, gilt * 16);
    for (int s : {-1, 1}) {
        for (int i = 0; i < 9; i++) {
            float t = i * .125f;
            V3 p = mast + rise(size * (2 - 6.4f * t - 1.24f * sinf(PI * t))) + ahead * (t * 8 * s);
            if (i > 0) {
                float u = t - .125f;
                V3 q = mast + rise(size * (2 - 6.4f * u - 1.24f * sinf(PI * u))) + ahead * (u * 8 * s);
                pen(IRON, bronze);
                cyl(q, p, size * .041f);
            }
            if (i % 2)
                light(p, size * .17f, gilt * 9);
        }
    }
    for (int i = 0; i < 2; i++) {
        float s = i == 0 ? -1 : 1;
        V3 a = bow - ahead * 9 + side * (s * 1.78f), b = bow + ahead * 6 + side * (s * 1.78f);
        pen(IRON, bronze);
        cyl(a + rise(size * 3.36f), b + rise(size * 3.36f), size * .092f);
        for (int j = 0; j < 14; j++) {
            V3 p = mix(a, b, j / 13.f);
            pen(IRON, bronze);
            cyl(p + rise(size * 1.8f), p + rise(size * 3.36f), size * .059f);
            if (j % 4 == 0)
                post(p + rise(size * 3.32f), size * .55f, size * .24f, gilt * 6);
            pen(IRON, slate * .48f);
            if (j % 3 == 0)
                sph(p + side * (s * .42f) + rise(size * 1.43f), .38f * size);
        }
    }
    for (int i = 0; i < 48; i++) {
        float sign = (i % 2 ? 1 : -1), off = dust(g), r = .06f + .29f * sq(g.f());
        float energy = .06f + .91f * sq(sq(g.f()));
        V3 dye = i % 5 == 0 ? honey : mix(jade, ice, g.f());
        P prev{};
        for (int j = 0; j < 275; j++) {
            float t = j / 274.f;
            float a = 5 - 118 * t;
            float b = sign * (1.7f + (.29f + off * .113f) * 118 * t) + off * .66f + sq(t) * bend +
                      sq(sinf(t * 6)) * bend * .13f;
            V3 q = bow + ahead * a + side * b;
            if (q.z < eye.z + 22)
                break;
            P p = screen(q);
            p.y += 1.84f * (n2(31 * t, off * 23) - .5f);
            float k = energy * sm(0, .058f, t) * sm(.94f, .03f, t) * (.32f + 1.2f * n2(t * 14, i));
            if (j)
                silk(prev, p, r, dye * k);
            if (p.y < 539 && g.f() < .11f)
                dotlight(p + pt(dust(g), dust(g)) * (1 + t * 6), .11f + .62f * sq(g.f()), dye * (k * 2));
            prev = p;
            if (p.x < -34 || p.y > 568)
                break;
        }
    }
    for (int j = 0; j < 145; j++) {
        float t = g.f(), n = dust(g);
        V3 q = bow - ahead * (10 + 89 * t) + side * (n * (1 + 14 * t) + sq(t) * bend * .72f);
        if (q.z < eye.z + 26)
            continue;
        P p = screen(q);
        float k = (.24f + 1.14f * sq(g.f())) * sm(1, .25f, t);
        V3 c = g.f() < .17f ? honey : morning;
        float w = (.28f + .74f * sq(g.f())) * size * f / (q.z - eye.z);
        if (w > 1.5f)
            cargo(p, w, .17f * dust(g), c, .8f, k, g);
        else
            dab(p, 2 * w, w * .41f, c * k);
    }
}
static void flotilla() {
    Rng g{2189};
    homeward(g, 837, 405, 2.57f, .81f, -62);
    homeward(g, 756, 376, 2.55f, .71f, -51);
    homeward(g, 144, 341, .22f, .86f, 34);
    homeward(g, 445, 370, .47f, .62f, 29);
    homeward(g, 337, 436, .81f, .8f, 119);
    // The last glints widen into long rings after the boats have gone by.
    for (int i = 0; i < 138; i++) {
        float seed = 31 * g.f(), y = 507 + 31 * dust(g);
        float gain = .013f + .29f * sq(sq(g.f()));
        float width = .085f + .32f * sq(g.f());
        V3 hue = i % 5 == 0 ? honey : mix(morning, jade, g.f());
        P prev{};
        for (int j = 0; j <= 390; j++) {
            float t = j / 390.f;
            float x = t * 1140 - 90;
            float b = fbm2(t * 12, seed, 4) - .475f;
            P p = pt(x, y + 32 * sinf(5 * t + .32f + .009f * seed) + b * 6);
            float k =
                gain * (.26f + sq(n2(t * 15, seed))) * (.13f + .9f * sm(490, 820, x) + .54f * sm(255, 62, x));
            if (j)
                silk(prev, p, width, hue * k);
            if (g.f() < .11f)
                dab(p, .33f + g.f() * 1.73f, .13f + .36f * g.f(), hue * k * 3);
            prev = p;
        }
    }
}
static V3 town(V3 o, V3 d, Hit h) {
    V3 x = o + d * h.t;
    const Prim &p = prims[h.id];
    V3 c = port::shade(o, d, h);
    float far = sm(783, 1160, x.z);
    float rim = sm(.68f, .13f, -dot(h.n, d));
    if (p.mat != SHINE && p.mat != LAMP) {
        V3 normal = h.n;
        float side = sat(dot(normal, v3(-.916f, .34f, .24f)));
        float high = sm(8, 63, x.y);
        float gold = side * (.42f + high * 1.53f);
        float spec = powf(sat(dot(normal, v3(-.927f, .086f, -.365f))), 22);
        c = c * v3(.62f, .69f, .74f) + p.col * (honey * (gold + 2.1f * spec) + morning * (.12f + .22f * rim));
        c += morning * (.041f * high * sat(normal.x));
        if (p.mat == IRON && p.type == BOX && p.h.y > 4 && fabsf(normal.y) < .13f) {
            // Dressed stone pier, with copper corner strips and courses
            // which darken below the high-water mark.
            float u = h.face % 3 == 0 ? h.lp.z : h.lp.x;
            float edge = (h.face % 3 == 0 ? p.h.z : p.h.x) - fabsf(u);
            float row = x.y / 1.15f;
            float tile = u / 2.86f + .5f * floorf(row);
            float seam = sm(.44f, .51f, fabsf(fr(row) - .5f)) + sm(.48f, .51f, fabsf(fr(tile) - .5f));
            c *= (.29f + .26f * h2(int(floorf(row)), int(floorf(tile))) + .28f * fbm3(x * .83f, 3)) *
                 (1 - .25f * seam);
            c *= .54f + .46f * sm(1.6f, 4.21f, x.y);
            c += honey * (.12f * gauss((edge - .35f) * 7) + .32f * gauss((x.y - 3.45f) * 4));
            c += morning * (.36f * gauss((edge - .63f) * 12) + .16f * gauss((x.y - 4.09f) * 4));
        }
        if (p.mat == GLASS) {
            float s = h.face % 3 == 0 ? h.lp.z : h.lp.x;
            c += amber * (spec * (.11f + .46f * n2(s * 2, x.y * .51f)));
        }
    }
    float veil = (.011f + .096f * far) * (.42f + gauss((x.y - 15) / 39));
    return c * (1 - .39f * far) + mix(honey, plum, sm(19, 397, x.x)) * veil;
}
static V3 bay(float x, float y, V3 d) {
    float h = y - level;
    V3 pos = eye - d * (eye.y / d.y);
    float u = x * .0106f, v = 3970 / (h + 19);
    float wind = fbm2(u, v * .36f, 4) - .46f;
    float q = fbm2(u * 2 + wind * .86f, v + wind * 1.16f, 4) - .48f;
    float ripple = n2(u * 3.84f + q, v * 4.1f + wind * 2.9f) - .5f;
    float cut = sm(12, 112, h);
    float n = sm(0, 38, h) * (.36f + .64f * cut);
    V3 normal =
        norm(v3((.019f * wind + .008f * q) * n, 1, (.047f * q + .012f * wind + .017f * ripple * cut) * n));
    V3 ray = d - normal * (2 * dot(normal, d));
    P uv = pt(480 + f * ray.x / ray.z, level - f * fabsf(ray.y / ray.z));
    V3 c = read(uv.x, uv.y);
    Hit a;
    if (ray.y > 0 && pos.z < 1188 && trace_prims(pos, ray, .001f, 1100, &a, false))
        c = town(pos, ray, a);
    c = c * (.146f + .56f * gauss(h / 89)) + deep * .53f + morning * (.035f + .026f * wind);
    c += honey * (gauss((x - sx) / (46 + .37f * h)) * (.063f + .29f * sq(wind + q + .35f)));
    float glint = sm(.36f, .72f, ripple + .61f * q + .81f * wind) * cut;
    c += honey * ((.027f + 1.72f * gauss((x - sx) / 113)) * glint);
    return c + read(x, y) * sm(1, 6, h);
}

static V3 frame(float x, float y) {
    V3 d = norm(v3(x - 480, level - y, f));
    float depth = d.y < 0 ? -eye.y / d.y : 3000;
    V3 c;
    Hit h;
    if (trace_prims(eye, d, .0001f, depth, &h, false))
        c = town(eye, d, h);
    else if (y <= level)
        c = read(x, y);
    else
        c = bay(x, y, d);
    P a = pt(x, y) - screen(lens);
    c += amber *
         (bell(a.x / .52f, a.y / 34) * 1.83f + bell(a.x / 68, a.y / .66f) * 2 + gauss(len(a) / 23) * .53f);
    c += honey *
         (.12f * bell((x - 396) / 139, (y - 269) / 61) + .14f * bell((x - 585) / 113, (y - 157) / 109));
    c += morning * (.029f * bell((x - 787) / 171, (y - 291) / 51));
    return c;
}
} // namespace roads
static void build_scene() {
    using namespace roads;
    set_camera(eye, eye + v3(0, 0, 1), f / 540);
    EXPOSURE = .662f;
    VIGN = .72f;
    TOP_CALM = .55f;
    BLOOM = 1.27f;
    scale = 6;
    roads::daylight();
    district();
    flotilla();
}
static V3 radiance(V3 d) { return roads::frame(480 + roads::f * d.x / d.z, 270 - roads::f * d.y / d.z); }
