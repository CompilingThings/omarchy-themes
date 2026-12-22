// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
// The near swell lifts and stretches the leading threads out into the bay.
static float swell(float x) {
    return 503 - 111 * gauss((x - 47) / 192) - 21 * gauss((x - 186) / 64) + 16 * gauss((x - 637) / 185) -
           39 * gauss((x - 1013) / 115) + 9 * sinf(x * .013f - .59f);
}
static float ripples(float x, float z) {
    float f = fbm2(x / 84, z * 4 + x * .0025f, 4) - .5f;
    return 22 * f + 8 * (fbm2(x / 22 + 2 * f, z * 15, 4) - .5f);
}
static P surface(float x, float z) {
    float u = x + (z - .5f) * 162;
    return pt(x, swell(u) + z * 141 - 21 + ripples(x, z) + 12 * sinf(9 * z + x * .016f));
}
static void shallows() {
    // Under the threads, the glass darkens with depth.
#pragma omp parallel for
    for (int j = 330 * scale; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++) {
            float x = (i + .5f) / scale, y = (j + .5f) / scale;
            float a = fbm2(x * .007f, y * .046f, 5);
            float b = fbm2(x * .017f + 2 * a, y * .13f + 2 * a, 4);
            float deep = y - swell(x) + 29 * (b - .5f) + 14 * (a - .5f);
            float m = sm(-21, 43, deep);
            V3 c = mix(sea, jade, b * .8f);
            c *= .009f + .033f * sq(a) + (.07f + .17f * sq(b)) * gauss((deep - 12) / 17);
            V3 &dst = plate.p[j * plate.w + i];
            dst = mix(dst, ink * .4f + c, m);
        }
    Rng r{58539};
    for (int l = 0; l < 6; l++) {
        for (int i = 0; i < 52; i++) {
            float start = r.f() * 1140 - 238;
            float run = 132 + 388 * r.f();
            float z = l * .208f + r.f() * .24f;
            float power = .024f + sq(sq(r.f())) * .45f;
            V3 col = mix(sea, jade, r.f());
            if (r.f() < .13f)
                col = mix(lime, amber, r.f());
            if (r.f() < .064f)
                col = sun;
            for (int k = 0; k < 4; k++) {
                float v = z + .041f * dust(r), rad = .11f + .42f * sq(r.f());
                float id = 29 * r.f();
                P last{};
                for (int j = 0; j <= 152; j++) {
                    float t = j / 152.f;
                    float x = start + run * t;
                    P q = surface(x, v + .063f * (n2(t * 3, id) - .5f));
                    V3 c = col * (power * sm(0, .25f, t) * sm(1, .72f, t) * (.24f + 1.6f * n2(x / 90, id)));
                    if (j)
                        silk(last, q, rad, c);
                    if (r.f() < .089f)
                        dotlight(q, .14f + .66f * r.f(), c * (1 + 3 * r.f()));
                    last = q;
                }
            }
        }
        for (int i = 0; i < 930; i++) {
            float x = r.f() * 970;
            float z = l * .22f + r.f() * .23f;
            P q = surface(x, z);
            if (q.y > 557)
                continue;
            V3 c = mix(sea, jade, r.f());
            if (r.f() < .077f)
                c = amber;
            float size = (1 + .4f * l) * (.55f + sq(sq(r.f())) * 4.2f);
            float slope = atanf((swell(x + 5) - swell(x - 5)) * .1f);
            if (size > 1.5f)
                cargo(q, size, slope + .31f * dust(r), c, .83f, .2f + .87f * sq(r.f()), r);
            else
                dotlight(q, size * .35f, c * (.3f + 1.22f * r.f()));
        }
    }
    spray({{-76, 428}, {7, 408}, {97, 397}, {163, 413}, {248, 457}, {366, 488}}, .31f, .54f, 410);
    spray({{810, 514}, {901, 479}, {962, 463}, {1001, 468}}, .098f, .57f, 738);
    // Front row, tilted by the local slope of the water.
    auto crate = [&](int x, int y, float size, float roll, float yaw, float pitch, V3 c, float exposure) {
        P p = pt(x, y);
        dotlight(p, size * .91f, c * (.065f * exposure));
        Package pkg{p, size, .99f, exposure, c, x};
        pkg.draw(roll, yaw, pitch);
        dotlight(p, size * .74f, c * .039f);
        if (size > 21) {
            P rim = p + pt(size * .26f, -size * .5f);
            dotlight(rim, size * .43f, c * .13f);
        }
    };
    crate(14, 433, 28, -.56f, .47f, .46f, ice, .51f);
    crate(103, 408, 18, .09f, .59f, .29f, jade, 1.7f);
    crate(164, 437, 24, .29f, .69f, .42f, sea, .92f);
    crate(206, 461, 15, .5f, .31f, .49f, amber, 1.28f);
    crate(330, 483, 18, .14f, .87f, .58f, jade, 1.76f);
    crate(51, 486, 53, -.19f, .53f, .43f, jade, 1.26f);
    crate(132, 511, 26, .26f, .61f, .36f, amber, .92f);
    crate(239, 505, 43, .38f, .52f, .5f, sea, 1.18f);
    crate(421, 521, 23, .06f, .24f, .24f, jade, .82f);
    crate(881, 507, 19, -.46f, .35f, .21f, amber, .91f);
    crate(954, 531, 45, -.47f, .73f, .36f, sea, .95f);
    // The undertow curls back in front of the first few cartons.
    for (int i = 0; i < 152; i++) {
        float offset = dust(r) * 18;
        float shift = 33 * r.f();
        V3 dye = mix(sea, jade, r.f());
        if (i % 8 == 0)
            dye = amber;
        float gain = .019f + .28f * sq(sq(r.f()));
        float w = .09f + .43f * r.f();
        P last{};
        for (int j = 0; j <= 235; j++) {
            float x = j * 1.72f;
            float a = gauss((x - 186 - shift) / 83);
            float y = 531 + 13 * sinf(.029f * x) - 54 * a + offset * (.64f + .39f * sinf(.03f * x)) +
                      11 * (fbm2(x * .019f, shift, 4) - .5f);
            P q = pt(x, y);
            V3 k = dye * (gain * (.41f + n2(x * .019f, shift)));
            if (j)
                silk(last, q, w, k);
            if (r.f() < .15f)
                dotlight(q + pt(dust(r), dust(r)) * 6, .24f + .7f * r.f(), k * 4.7f);
            last = q;
        }
    }
    spray({{312, 367}, {363, 394}, {414, 409}, {497, 416}, {534, 409}}, .153f, .39f, 891);
    spray({{-30, 495}, {33, 526}, {97, 525}, {170, 493}, {195, 480}, {225, 491}, {259, 522}, {330, 536}},
          .19f, .34f, 166);
    flare(pt(82, 457), jade, .88f);
    flare(pt(315, 473), ice, .54f);
}
} // namespace tide
