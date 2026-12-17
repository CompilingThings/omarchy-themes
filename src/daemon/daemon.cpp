// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "courier.h"
#include "harbour.h"

static void tide(V3 p, float d, Surf &s) {
    float x = p.x, z = p.z;
    float swell = fbm2(x * .08f + 6, z * .088f, 4);
    float u = x + .25f * z, v = z - .25f * x + 3 * swell;
    float a = (fbm2(.15f * u, .86f * v, 4) - .47f) * .112f;
    float b = (fbm2(.65f * v, -.31f * u, 4) - .47f) * .039f;
    // The packet boat parts the water at the prow. Its propellers leave
    // a luminous disturbed path between the two trains of capillary waves.
    V3 delta = p - port::bank(391, 190.1f);
    V3 keel = norm(port::bank(448, 202.1f) - port::bank(391, 190.1f));
    float t = dot(delta, keel), across = dot(delta, cross(keel, UP));
    if (t < 22 && t > -95 && fabsf(across) < 55) {
        float trail = sm(.1f, -2, t) * sm(-89, 0, t);
        float wake = night::gauss((across + swell * 2 - 1) / (2.12f - .062f * t)) * trail;
        float chop = fbm2(.86f * t, .73f * across, 4);
        float w = (fabsf(across) - .38f * (21 - t) + swell - .5f);
        float k = sm(22, 14, t) * sm(-77, 13, t) * night::gauss(w / (1.58f - .032f * t));
        float crest = k * sinf(w * 5.f - 1.8f * swell);
        a += .032f * crest + .055f * wake * (chop - .45f);
        b += .04f * crest;
        s.emis = mix(BBLU, FG, .42f) * (sq(chop) * (1.2f * wake + .7f * k));
    }
    s.n = norm(v3(b - .24f * a, 1, a + .24f * b));
    s.alb = LBG * .41f;
    s.refl = .13f;
    s.rough = .015f;
}
static void build_scene() {
    kit_init();
    cam = {v3(0, 30, 0), -Z, X, UP, 640.f / 540};
    T_FAR = 4200;
    FOG_S = .0011f;
    FOG_H = 190;
    FOG_AMB = BLUE * .123f;
    AMB_SKY = BLUE * .35f;
    AMB_GND = MAGENTA * .07f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.45f, .67f, -.39f));
    SUN_COL = mix(ORANGE, FG, .3f) * .54f;
    SUN_SOFT = .085f;
    VOL_LAMP_MIN = 2;
    EXPOSURE = 1.f;
    BLOOM = 1.58f;
    FIREFLY = 17;
    GROUND_USER = tide;
    night::heavens();
    night::guardians();
    night::courier();
    harbour();
}
