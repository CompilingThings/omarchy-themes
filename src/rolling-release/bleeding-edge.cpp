// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/packages.h"
#include "tide/clipper.h"

namespace crossing {
// Seen broadside from free space, with the last shoal at the left.
static float edge(float x) {
    return 337 - .145f * (x - 387) + 121 * sq(sm(308, -214, x)) - 19 * sm(595, 795, x);
}
static P firmament(float x, float y) {
    float dx = x - 776, dy = y - 158;
    float fray = fbm2(x * .009f, y * .013f, 6) - .5f;
    float sheet = fbm2(x * .0034f + 98, y * .009f + fray, 6) - .5f;
    float fold = (fbm2(x * .018f + 11 * sheet, y * .046f + 3 * fray, 5) - .5f);
    float h = y + 17 * fray + 19 * fold;
    P night = ink * 1.12f + plum * .024f;
    P a = mix(night, plum * .19f + poppy * .048f, sm(4, 172, h));
    float warm = gauss(dx / 310);
    a += poppy * ((.125f + .24f * warm) * sm(67, 201, h));
    a += sun * ((.022f + .23f * warm) * sm(136, 286, h));
    a = mix(a, night, sm(231, 423, h));
    // Thin slanting streamers of cloud, low haze above the outer day side.
    float u = x * .0069f + 2 * sheet;
    float v = (y + .18f * x - 123 + 54 * sheet + 18 * fray) * .055f;
    float q = fbm2(u + 3 * fold, v + 2 * fold, 6);
    float t = fbm2(38 + u * .68f + q, v * .48f + q * 2, 5) + .37f * q + .21f * fray;
    float clouds = sm(.653f, .821f, t) * sm(32, 157, y);
    a = mix(a, mix(plum * .062f, plum * .134f + poppy * .12f, warm), clouds * .79f);
    a += poppy * ((.23f + .35f * warm) * gauss((t - .68f) * 12) * gauss((h - 189) / 84));
    float d = sqrtf(dx * dx + dy * dy);
    a += sun * (.28f * gauss(d / 132) + .36f * gauss(d / 67));
    // A low planet lit along one side and crossed by foreshortened rings.
    float rx = dx * .938f - dy * .347f, ry = dx * .347f + dy * .938f;
    float dial = hypotf(rx, ry * 6.0f);
    if (d < 59) {
        float z = sqrtf(fmaxf(0, 1 - sq(d / 59)));
        float key = sm(-.17f, 1.01f, .015f * dx - .006f * dy - .51f * z);
        float w = fbm2(rx * .058f + sheet * 2, ry * .42f + z * 5.6f + fray + fold * 1.4f, 5);
        float grain = fbm2(rx * .083f + 4 * w, ry * .16f + 4 * fold, 5);
        P orb = mix(plum * .25f + poppy * .084f, poppy * .44f + sun * .13f, .22f + .29f * w + .38f * grain);
        orb += mix(sun, amber, .41f) * (powf(key, .83f) * (2.41f + 1.12f * w + .52f * grain));
        orb += amber * ((.41f + .89f * key) * gauss((d - 59) * .32f));
        orb += poppy * (.12f * gauss((d - 54) * .12f));
        orb *= 1 - .33f * sm(-8, -6, ry) * sm(2, -4, ry) * sm(0, 41, rx);
        a = mix(orb, a, .12f);
    }
    if ((d >= 59 || ry > 0) && dial < 152) {
        float z = sm(70, 84, dial) * sm(130, 96, dial);
        P bands = mix(amber, sun, .31f);
        float w = gauss((dial - 82) * 1.91f) + gauss((dial - 109) * 1.44f) + gauss((dial - 122) * 2.18f);
        a += bands * (1.21f * w + .59f * z * (.33f + n2(dial * 1.46f, 2)));
    }
    float shreds = fbm2(.023f * x + fray * 3, .25f * y + 3 * sheet + 5 * fold, 5);
    a = mix(a, poppy * (.37f + .24f * warm) + sun * (.19f * warm),
            sm(.49f, .78f, shreds) * gauss((y - 225) / 55) * .75f);
    a += sun * (.22f * bell(dx / 202, (y - 216) / 5));
    float nebula = sm(275, 486, y);
    a = mix(a, night, .74f * nebula);
    a += mix(sea, plum, .67f) * (.17f * sm(.61f, .94f, t + .15f * sheet) * nebula);
    a += sun * (.17f * gauss((h - 265) / 34));
    return a;
}
static P surface(float x, float y) {
    float h = y - 259;
    if (h <= 0 || x > 792 || y > edge(x) + 7)
        return {};
    float z = 2601 / (h + 37) + .79f * fbm2(.054f * x, .16f * y, 4);
    float k = (x - 554) * 2.51f / (h + 42);
    float r = fbm2(k, z, 5) - .5f;
    float q = fbm2(k * 4 + 5 * r, z * 4 + 4 * r, 4) - .5f;
    float s = fbm2(x * .042f + 7 * q, y * .29f + 2 * r, 4);
    float light = sm(.16f, .42f, .63f * r + .81f * q + .7f * (s - .48f));
    P base = mix(ink, poppy * .23f + plum * .063f, sm(110, 1, h));
    base += sun * (.83f * gauss((x + 350 * r - 776) / 114) * (.4f + q));
    base += poppy * (.22f * light + .037f * gauss((h - 82) / 51));
    base += sea * ((.04f + .19f * light) * sq(s * 1.45f));
    base += sea * (.13f * sm(.54f, .84f, s + q) * sm(3, 81, h));
    base += jade * (gauss((edge(x) - y) / 19) * (.2f + .63f * light));
    base += jade * (.35f * gauss((x - 347) / 123) * s);
    return base;
}
// The wake refracts the hull lights in long broken arcs.
static void wake() {
    Rng r{782};
    for (int i = 0; i < 360; i++) {
        float length = 96 + 321 * r.f(), x0 = 228 + 38 * dust(r), y0 = 351 + dust(r) * 14;
        float depth = 54 * dust(r) - 25;
        float w = .067f + .52f * sq(r.f());
        P c = (r.f() < .11f ? amber : mix(jade, ice, r.f())) * (.02f + .34f * sq(sq(r.f())));
        P last{};
        for (int j = 0; j <= 183; j++) {
            float t = j / 183.f;
            float x = x0 - length * t;
            float y = y0 + depth * t * (1 - t) + 38 * sq(t) + 19 * t * (fbm2(.013f * x, float(i), 4) - .5f);
            float m = sm(.0f, .16f, t) * sm(.99f, .51f, t);
            P p = pt(x, y);
            if (j)
                silk(last, p, w, c * (m * (.29f + n2(float(i), x * .1f))));
            if (r.f() < .076f)
                dotlight(p + pt(dust(r), dust(r)) * 4, .14f + .74f * sq(r.f()), c * (m * 3));
            last = p;
        }
    }
}
static void sky() {
    init(540);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            P c = firmament(x, y);
            if (y > 259 && y < edge(x) + 6 && x < 792)
                c = mix(c, surface(x, y), sm(259, 262, y) * sm(792, 715, x));
            plate.p[j * plate.w + i] = c;
        }
    Rng r{52387};
    for (int i = 0; i < 3600; i++) {
        float x = r.f() * 960, y = 31 + r.f() * 520;
        if (y > 209 && y < edge(x) + 42)
            continue;
        float k = sq(r.f()) * (1 - .85f * gauss((y - 201) / 84));
        if (sq(x - 776) + sq(y - 158) < sq(60))
            continue;
        gem(pt(x, y), .057f + .49f * sq(r.f()), mix(ice, gilt, r.f()) * (1.52f * k), 1);
    }
    // Wakes draw the eye along the grain of the water, then vanish over the rim.
    for (int j = 0; j < 1700; j++) {
        float x = -21 + 815 * r.f(), t = sq(r.f());
        float y = mixf(260, edge(x), t);
        P p = pt(x, y);
        P dye = r.f() < .23f ? amber : mix(sea, jade, r.f());
        float v = sq(sq(r.f())) * sm(782, 633, x);
        float rad = .16f + .51f * t;
        dab(p, rad * (2 + 11 * r.f()), rad, dye * (.32f * v));
        if (r.f() < .46f)
            cargo(p, .33f + t * 5 * sq(r.f()), dust(r) * .32f, dye, .69f * sm(727, 579, x), .39f + v * 1.9f,
                  r);
    }
}
static P plunge(float x, float t) {
    float s = mixf(1.32f, .39f, sm(-150, 772, x));
    float a = fbm2(.014f * x + 51, t * 1.73f, 5) - .5f;
    float b = fbm2(.062f * x + 4 * a, t * 4.3f + 18, 5) - .5f;
    float j = (fbm2(.273f * x + 4 * b, t * 13, 4) - .5f);
    float speed = (1 - expf(-t * 2.7f));
    float X = x + s * (159 + 81 * a + 18 * b) * speed + (5 * j + 11 * b + 24 * a + 118 * sm(569, 757, x)) * t;
    float Y = edge(x) + t * t * 313 + s * (14 * a + 7 * b + 2 * j);
    return pt(X, Y);
}
static P flow(float x, float t, float &v) {
    float a = fbm2(.016f * x + 42, t * 2.3f, 5);
    float b = fbm2(.074f * x + 1.9f * a, t * 5.7f, 5);
    float c = fbm2(.45f * x + 3 * b + 5 * a, t * 26, 4);
    float d = fbm2(2 * x + 9 * b + 5 * c, t * 34, 4);
    float w = fbm2(.14f * x + 5 * c, t * 159 + 17 * a + 11 * b, 4);
    float bunch = sq(sm(.18f, .77f, a)) * .61f + .35f * b;
    float streak = sq(sm(.18f, .82f, c + .49f * d - .24f)) + .31f * sq(w);
    float rim = gauss((t - .062f) * 7);
    P hue = mix(sea, jade, sat(1.61f * a + .68f * rim + .61f * b - .78f * t - .71f));
    float light =
        (.029f + .47f * bunch + .82f * streak) * (.19f + .82f * rim + .41f * gauss((x - 340) / 201));
    light *= .52f + 1.11f * sm(.21f, .82f, a);
    v = sm(774, 561, x + 87 * t + 118 * (a - .5f)) * sm(1.13f, .39f, t);
    return ink + hue * light + pearl * (.67f * streak * rim);
}
static void cataract() {
    auto shader = [&](float u, float t, P &c) {
        float x = -240 + 1040 * u, v;
        P h = flow(x, t, v);
        c = mix(c, h, v);
    };
    cloth([](float u, float v) { return plunge(-240 + 1040 * u, v); }, shader, 2100, 313);
    Rng r{497};
    for (int i = 0; i < 1480; i++) {
        float x = -133 + 895 * r.f();
        float a = .34f * sq(r.f());
        float b = .21f + .74f * r.f();
        float spread = 4 + 11 * sq(r.f());
        float value = sq(r.f()) * sm(752, 559, x) * (.38f + .79f * sq(r.f()));
        P hue = mix(sea, jade, r.f());
        if (r.f() < .092f)
            hue = amber;
        float h = 47 * r.f();
        for (int k = 0; k < 4; k++) {
            float q = dust(r), dx = q * spread;
            float w = .085f + .33f * sq(r.f()), power = value * (.31f + 1.77f * sq(r.f()));
            P last{};
            for (int j = 0; j <= 110; j++) {
                float u = j / 110.f, t = a + u * b;
                P p = plunge(x + dx, t);
                p.x += q * t * 23;
                float m = power * sm(0, .17f, u) * sm(1, .67f, u) * (.21f + n2(h, u * 12));
                if (j)
                    silk(last, p, w, hue * m);
                if (r.f() < .073f)
                    dotlight(p, .15f + .73f * sq(r.f()), hue * (2 * m));
                last = p;
            }
        }
    }
    for (int i = 0; i < 5450; i++) {
        float x = -96 + r.f() * 867, t = sq(r.f()) * .97f;
        float close = sm(750, -43, x);
        P p = plunge(x, t);
        p.x += dust(r) * 45 * t;
        float size = (.72f + 7 * sq(sq(r.f()))) * (.17f + 1.65f * close);
        float energy = (.13f + 1.4f * sq(r.f())) * sm(751, 569, x);
        P hue = r.f() < .17f ? amber : mix(sea, jade, r.f());
        if (size < 1.1f)
            dotlight(p, .37f * size, hue * energy);
        else
            cargo(p, size, .42f * dust(r) + t * 4.2f, hue, .85f * sm(751, 596, x), energy, r);
    }
}
// Exposed threads and cargo passing close to the camera.
static void parcels() {
    Rng r{776};
    auto throw_box = [&](P p, float size, P c, float tilt) {
        dotlight(p, size * 1.1f, c * .083f);
        P d = norm(pt(.82f + 1.4f * tilt, 1));
        for (int i = 0; i < 11; i++) {
            float side = .46f * dust(r) * size;
            P a = p + pt(d.y, -d.x) * side;
            P b = a - d * size * 1.9f;
            P tint = c * (.38f * sq(r.f()));
            line([&](float t) { return mix(b, a, t) + pt(-3 * size * t * (1 - t) * .12f * side / size, 0); },
                 .075f + .19f * sq(r.f()), tint, 1);
        }
        cargo(p, size, tilt, c, .95f, .73f + .54f * r.f(), r);
    };
    throw_box(pt(79, 453), 24, jade, .31f);
    throw_box(pt(124, 509), 39, sea, .65f);
    throw_box(pt(222, 427), 17, amber, -.22f);
    throw_box(pt(260, 466), 25, jade, -.36f);
    throw_box(pt(390, 526), 28, sea, -.61f);
    throw_box(pt(423, 414), 17, amber, .52f);
    throw_box(pt(371, 449), 14, ice, -.55f);
    throw_box(pt(525, 502), 19, jade, -.29f);
    throw_box(pt(22, 524), 22, amber, -.21f);

    // Beyond the waterfall the offshore wind carries the light out into night.
    for (int i = 0; i < 222; i++) {
        float x = 489 + r.f() * 139;
        P a = pt(x, edge(x) + 1.6f * dust(r));
        float range = 136 + r.f() * 178;
        float lift = (.8f + .29f * dust(r)) * 128;
        float m = .076f + sq(r.f()) * .66f;
        P c = (r.f() < .12f ? amber : mix(jade, sea, r.f())) * m;
        float w = .063f + .21f * r.f();
        P last{};
        for (int j = 0; j <= 170; j++) {
            float t = j / 170.f;
            float warp = fbm2(j * .027f, i, 3) - .5f;
            P p = a + pt(t * range + (7 + 12 * t) * warp, 324 * t * t - lift * t + (4 + 14 * t) * warp);
            P light = c * (sm(0, .25f, t) * sm(1, .21f, t) * (.42f + n2(i, x * .13f + 7 * t)));
            if (j)
                silk(last, p, w, light);
            if (r.f() < .27f) {
                P q = p + pt(dust(r), dust(r)) * (3 + 28 * t);
                dotlight(q, .13f + .63f * sq(r.f()), light * (.69f + 5 * sq(r.f())));
                if (r.f() < .027f)
                    cargo(q, .95f + 3.3f * sq(r.f()), r.f() * 3, jade, .51f, .77f, r);
            }
            last = p;
        }
    }
}
// Sheets of spindrift blown back from the outer edge.
static void mist() {
    Rng r{967};
    for (int i = 0; i < 790; i++) {
        float x = -160 + 913 * r.f();
        float w = sm(760, 36, x);
        float h = .21f + .84f * sq(r.f());
        float hot = .37f + .73f * sm(.29f, .71f, fbm2(x * .021f, 28, 4));
        float lift = (14 + 31 * w) * h * hot;
        float gain = (.17f + .99f * sq(r.f())) * sm(745, 597, x) * hot;
        P hue = r.f() < .17f ? amber : mix(jade, ice, r.f());
        P p = plunge(x, r.f() * .081f) + pt(0, 3);
        dotlight(p, 3 + 11 * h, hue * (gain * .087f));
        float wind = (r.f() - .42f) * 143;
        for (int k = 0; k < 57; k++) {
            float t = r.f();
            P q = p + pt(wind * t, (-2.8f * t + 3.6f * t * t) * lift) +
                  pt(dust(r), dust(r)) * (1.34f + t * (3 + 9 * w));
            float sparkle = sq(r.f());
            dotlight(q, .09f + .71f * sq(sparkle), hue * (gain * (.31f + 3.2f * sparkle)));
            if (r.f() < .0037f)
                gem(q, .67f, hue * (gain * 6), 1.7f);
        }
    }
    for (int i = 0; i < 520; i++) {
        float x = -124 + r.f() * 709;
        float drift = 120 * r.f() + 37;
        float w = .084f + .32f * sq(r.f()), a = dust(r);
        float strength = (.08f + 1.07f * sq(r.f())) * sm(655, 510, x);
        P h = r.f() < .15f ? amber : mix(jade, ice, r.f());
        P prev{};
        for (int j = 0; j <= 140; j++) {
            float t = j / 140.f, u = x + drift * t;
            P p = pt(u, edge(u) + a * 12 + 9 - 11 * sinf(3 * t) + 6 * (fbm2(.06f * u, a, 4) - .5f));
            if (j)
                silk(prev, p, w, h * (strength * sm(0, .25f, t) * sm(1, .74f, t)));
            prev = p;
        }
    }
}
} // namespace crossing

static void build_scene() {
    using namespace crossing;
    set_camera({0, 0, 0}, {0, 0, 1}, plane / 540.f);
    EXPOSURE = .66f;
    VIGN = .79f;
    TOP_CALM = .61f;
    BLOOM = 1.19f;
    scale = 7;
    sky();
    wake();
    cataract();
    parcels();
    cutter();
    mist();
}
static V3 radiance(V3 d) {
    return tide::read(480 + 720 * d.x / d.z, 270 - 720 * d.y / d.z);
}
