// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define CUSTOM_SKY
#define DAEMON_SHIFT (-236.f / 540)
#include "carapace.h"
#include "terraced.h"

static V3 sky(V3 d) {
    float x = d.x * 628, y = d.y * 638;
    float mist = fbm2(x * .005f, y * .025f, 5);
    float rim = night::gauss((x - 214) / 204);
    V3 c = mix(BLUE * .32f, MAGENTA * .48f, mist * .6f + rim * .4f);
    c += night::coral * (.28f * rim * mist);
    for (int j = 0; j < 3; j++) {
        float k = fbm2(.012f * x + 45 * j, .79f * j, 7);
        float ridge = 83 * k - 17 - j * 19 + sin(.018f * x) * 10;
        c = mix(c, mix(night::iris * .26f, BLUE * .24f, .43f + .19f * (2 - j)), sm(ridge + 2, ridge - 1, y));
    }
    float vapour = .3f + .91f * sq(fbm2(.0067f * x, y * .069f + mist, 5));
    c += mix(BLUE, RED, .54f * rim) * (.26f * night::gauss((y + 9 + mist * 11) / 18) * vapour);
    c += MAGENTA * (.047f * night::gauss((x - 286) / 151) * night::gauss((y - 18 + mist * 19) / 18));
    return c;
}

namespace oldtown {
using namespace port;
static void channel(V3 p, float dist, Surf &s) {
    float chop = fbm2(.036f * p.x, .17f * p.z, 3);
    float wave = fbm2(.094f * p.x, .032f * p.z, 3);
    s.n = norm(v3(.038f * (wave - .5f), 1, .159f * (chop - .5f)));
    s.emis = mix(BLUE * .123f, MAGENTA * .179f, wave) * (.64f + .46f * chop);
    s.alb = slate;
    s.refl = .24f;
    s.rough = .029f;
}
// A curved inlet beneath the old ramparts and a forest of rooflines beyond.
static void downtown() {
    Rng r{431564};
    for (float d = 490; d < 3900; d *= 1.072f) {
        float scale = std::clamp(d / 920, .78f, 2.46f);
        for (float x = -41; x < 1006;) {
            float w = scale * (6 + 11 * r.f());
            x += 635 / d * (w * 2.07f + 4);
            float shore = 695 + 91 * sinf(x * .009f) + 145 * night::gauss((x - 345) / 220);
            float bend = 1894 + 566 * sinf(x * .0063f) + 1394 * night::gauss((x - 717) / 191);
            bool far = d > bend;
            if (d > shore && d < bend)
                continue;
            float dist = d + 41 * (r.f() - .5f) * scale;
            float yaw = .66f * (r.f() - .5f);
            V3 o = from(x, -1, dist);
            float height = 14 + 29 * r.f();
            height += (far ? 55 : 53) * scale * sq(r.f()) * sm(.3f, .8f, n2(x * .009f, d * .004f));
            float chance = .057f + .15f * r.f();
            float power = (.18f + 1.32f * sq(r.f())) * (far ? 2.8f : 1.15f);
            V3 wall = mix(slate, MAGENTA * .19f, r.f());
            bool round = r.f() < .26f;
            flats(o, w, height, yaw, wall, power, chance, round);
            V3 t = o + UP * height;
            pen(M_PANEL, metal);
            if (round)
                cyl(t, t + UP, w + .56f);
            else
                boxY(t, v3(w + .41f, .71f, w * .79f + .41f), yaw);
            if (r.f() < .48f) {
                float top = w * (.22f + 1.19f * r.f());
                flats(t, w * .61f, top, yaw, wall, power, chance, round);
                t += UP * top;
            }
            pen(M_PANEL, metal);
            if (round)
                dome(t, v3(w * .68f, w * .57f, w * .68f));
            else
                boxY(t, v3(w * .52f, 1.8f + .23f * w, w * .28f), yaw);
            if (r.f() < .28f)
                needle(t, 14 + 22 * r.f(), .61f, r.f() < .27f);
            if (r.f() < .24f)
                pin(o + UP * (height + .97f) + X * (w * .76f), .44f * scale, RED * 6);
        }
    }
}
// Lights along the harbour road descend from the western bluffs.
static void viaduct() {
    V3 a = from(-45, 26, 916), b = from(344, 23, 2940);
    V3 axis = norm(b - a);
    float span = len(b - a);
    pen(M_STONE, asphalt);
    beam(a, b, 1.46f, 6.15f);
    for (float u : {-1.f, 1.f}) {
        V3 q = cross(axis, UP) * u * 6;
        stripe(a + q, b + q, .28f, amber * .99f);
    }
    for (int i = 0; i < 22; i++) {
        V3 q = mix(a, b, i / 22.f);
        pen(M_PANEL, slate);
        cyl(q - UP * 33, q, 3.72f);
        cyl(q - UP * 6, q, 5.98f);
        for (int j = 0; j < 4; j++) {
            V3 t = q + axis * (j * span / 88) + X * 5.6f;
            pen(M_PANEL, metal);
            cyl(t, t + UP * 7, .32f);
            pin(t + UP * 7, .77f, BYEL * 5.83f);
        }
        pen(M_STONE, asphalt);
        V3 last = q - UP * 10;
        for (int j = 1; j <= 12; j++) {
            float t = j / 12.f;
            V3 p = q + axis * (t * span / 22) - UP * (11.f - 9.f * sinf(t * PI));
            beam(last, p, 1.31f, 5.97f);
            last = p;
        }
    }
}
static V3 glow(V3 o, V3 d, float dist, float &tr) {
    using namespace night;
    tr = 1;
    if (o.y < 210 || d.z > -.1f)
        return {};
    float x = 480 - 635 * d.x / d.z, y = 34 + 635 * d.y / d.z;
    if (y < 32 || y > 534)
        return {};
    float near = sm(232, 260, -dist * d.z);
    if (near == 0)
        return {};
    int i = std::clamp(int(x * scale), 0, plate.w - 1), j = std::clamp(int(y * scale), 0, plate.h - 1);
    tr = 1 - archive::opacity[j * plate.w + i] * near;
    return night::read(x, y) * near;
}
} // namespace oldtown

static void build_scene() {
    kit_init();
    cam = {v3(0, 245, 0), -Z, X, UP, 635.f / 540};
    T_FAR = 5700;
    FOG_S = .00116f;
    FOG_H = 204;
    FOG_AMB = BLUE * .148f;
    AMB_SKY = BLUE * .38f;
    AMB_GND = MAGENTA * .087f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.46f, .76f, -.37f));
    SUN_COL = mix(BBLU, ORANGE, .28f) * .57f;
    SUN_SOFT = .094f;
    VOL_LAMP_MIN = 5;
    BLOOM = 1.62f;
    FIREFLY = 16;
    GROUND_USER = oldtown::channel;
    USER_SURF = oldtown::materials;
    LIGHT_CUT = .069f;
    EMIT = oldtown::glow;
    oldtown::downtown();
    oldtown::viaduct();
    oldtown::steps();
    archive::pilgrim();
}
