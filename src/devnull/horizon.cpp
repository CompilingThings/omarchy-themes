// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Travelling alongside an outbound freight train.
constexpr float SHADOW = 0, CENTER_X = 0, CENTER_Y = 0;
constexpr float lens = 550, LENS_SHIFT = 0;
constexpr bool GROUND_PLANE = false;
constexpr float BLOOM_PROFILE[] = {.088f, .067f, .055f, .050f, .045f, .038f, .041f, .045f, .074f};
#include "strokes.h"

const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f, cobalt = azure * azure * azure;
const V3 ember = ORANGE * ORANGE, rose = MAGENTA * MAGENTA;
using namespace night;

static V3 project(V3 p) { return pt(480 - lens * p.x / p.z, 270 + lens * p.y / p.z); }
static V3 sky(V3 d) {
    V3 s = project(d);
    return read(s.x, s.y);
}
static void ground_surf(V3, float, Surf &) {}

// A section through the hot gas just above the rails. The bright skin
// is almost laminar. Roll the filaments up into vortices further out.
static V3 corona(float x, float y) {
    float dx = x - 224, dy = y + 536;
    float a = atan2f(dx, dy), r = hypotf(dx, dy) - 659;
    float u = a * 6, v = r * .022f;
    float l = fbm2(u, v * 1.4f, 6) - .5f;
    float m = fbm2(2.2f * u + l, v * 4 + 3 * l, 6) - .5f;
    float k = sm(4, 175, r);
    float z = r + (l * 64 + m * 25) * k;
    float w = fbm2(u * 2.4f + v, z * .19f, 6) - .5f;
    float h = z + (3 + 11 * k) * w;
    float f = fbm2(a * 39 + h * .014f, h * .6f, 5) - .5f;
    float g = fbm2(a * 64, h * 2.71f + 6 * f, 4) - .5f;
    float filament = expf(2.4f * l + 1.3f * m + 2.8f * w + 2.5f * f + 1.35f * g);
    float arc = gauss((r - 25) / 28), veil = gauss((z - 44) / 88);
    float gas = (arc * .79f + veil * .46f) * filament * sm(-1, 14, r) * (1.35f - .7f * sm(-.14f, .69f, a));
    V3 c = mix(mix(ember, ACCENT, sm(.12f, 1.3f, gas)), YELLOW, .69f * sm(1.4f, 6.1f, gas)) * gas;
    c += ORANGE * (.13f * gauss(r / 42) + .014f * gauss(r / 148));
    c += BRIGHT_YELLOW * (3.9f * gauss(r / 1.35f) + .75f * gauss(r / 4.9f));
    c += ORANGE * (.9f * gauss((h - 9) / .57f) + .5f * gauss((h - 34) / 1.27f));
    if (r < 0)
        return c;
    c += ORANGE * (.21f * gauss((r - 94) / 79) * gauss((x - 268) / 198));
    c += rose * (.08f * gauss((r - 151) / 50) * gauss((x - 316) / 244));
    // Cold dust in the outer part of the orbit.
    float s = x * .0063f, t = y * .0097f + .83f * s;
    float n = fbm2(s, t, 6) - .49f;
    float q = fbm2(s + 1.9f * n + 3.6f, t * 1.23f + n * 2, 7) - .48f;
    float b = fbm2(s * 1.6f + 1.5f * q + 1.7f * n, t * 2.1f + 1.4f * q + 1.35f * n, 8);
    float field = (.13f + 1.83f * sq(b)) * (.019f + .165f * gauss((r - 243 + 207 * n) / 102));
    c += (mix(azure, rose, .043f + .4f * gauss((r - 134) / 69)) + cobalt * .29f) * (field * sm(4, 129, r));
    c += ice * (.067f * gauss((b - .69f) / .067f) * gauss((r - 237) / 75));
    return c;
}
static void skies() {
    scale = std::clamp(image_width / 750, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = corona((i + .5f) / scale, (j + .5f) / scale);
    Rng rng{913};
    for (int i = 0; i < 9300; i++) {
        P p = pt(960 * rng.f(), 540 * rng.f());
        float r = len(p - pt(224, -536)) - 659;
        if (r < 42)
            continue;
        float b = sq(sq(rng.f()));
        V3 c = mix(ice, MAGENTA, sq(rng.f())) * ((.21f + 3.7f * b) * sm(42, 163, r));
        if (i % 91 == 0)
            gem(p, .26f + .31f * b, c * 2.3f, 1.7f);
        else
            dotlight(p, .04f + .168f * b, c);
    }
    // Faster and faster sparks trace their orbits in front of the dust.
    for (int i = 0; i < 3600; i++) {
        float r = 674 + sq(rng.f()) * 419;
        float a = -.32f + 1.15f * rng.f();
        P p = pt(224 + sinf(a) * r, -536 + cosf(a) * r);
        float speed = .2f + 6 * sq(sq(rng.f()));
        V3 c = mix(ORANGE, YELLOW, rng.f()) * (sq(rng.f()) * 2.3f);
        silk(p, p + pt(cosf(a), -sinf(a)) * speed, .05f + sq(rng.f()) * .19f, c);
    }
}
#include "freight.h"

static void build_scene() {
    cam = {{}, {0, 0, -1}, {1, 0, 0}, {0, 1, 0}, lens / 540};
    VIGN = .33f;
    BLOOM = 1.11f;
    FIREFLY = 24;
    AO_DIST = 1.5f;
    FOG_S = .0012f;
    FOG_H = 480;
    FOG_AMB = mix(azure, ORANGE, .32f) * .094f;
    AMB_SKY = ice * .181f;
    AMB_GND = azure * .18f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.59f, .58f, -.45f));
    SUN_COL = ORANGE * 4.3f;
    SUN_SOFT = .17f;
    VOL_LAMP_MIN = 12;
    skies();
    convoy();
}
