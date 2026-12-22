// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
const float sx = 813, sy = 266;
static V3 sky(float x, float y) {
    float dx = x - sx, dy = y - sy;
    float a = fbm2(x * .005f + 18, y * .009f, 5) - .5f;
    float b = fbm2(x * .012f + 3 * a, y * .034f + 18 + 2 * a, 6) - .5f;
    float fl = gauss(dx / 248);
    float altitude = y + 9 * a + 15 * b;
    V3 deep = ink * 1.1f + BLUE * v3(.008f, .014f, .063f);
    V3 c = mix(deep, plum * .19f, sm(0, 208, altitude));
    c = mix(c, poppy * (.17f + .13f * fl) + plum * .076f, sm(79, 270, altitude));
    c = mix(c, sun * (.21f + .26f * fl), sm(190, 321, altitude));
    float u = .013f * x + 1.2f * a;
    float v = (y + 33 * a + 18 * b + sq(x - 730) * .00032f) * .061f;
    float w = fbm2(u + 2 * b, v + b, 6);
    float q = fbm2(.55f * u + 81, .53f * v + 3 * w, 6) + .43f * w - .12f * a;
    float cloud = sm(.68f, .83f, q) * sm(60, 181, y) * (.94f - .32f * fl);
    c = mix(c, mix(plum * .058f, poppy * .16f + plum * .094f, sm(154, 305, y)), cloud);
    c += poppy * (sm(.51f, .728f, q) * sm(.78f, .69f, q) * (.025f + .19f * fl) * sm(90, 248, y));
    float d = sqrtf(dx * dx + dy * dy);
    c += sun * (.39f * gauss(d / 135) + .75f * gauss(d / 52) + .41f * gauss(dy / 21) * gauss(dx / 100));
    c += mix(amber, sun, sm(-24, 20, dy)) * (sm(26.1f, 25.8f, d) * (4.7f - 1.3f * cloud));
    float veil = fbm2(.027f * x + .81f * a, .247f * y + 3 * a + 1.3f * b, 5);
    float gauze = sm(.48f, .7f, veil) * sm(169, 262, y) * (.4f + .57f * sm(236, 293, y));
    c = mix(c, poppy * (.21f + .57f * fl) + sun * gauss(d / 69), gauze * .63f);
    c += sun * (.41f * bell(dx / 162, dy / 3.5f) + .81f * gauss(d / 44));
    c += poppy * (.13f * sm(.58f, .64f, q) * sm(.68f, .61f, q) * sm(107, 245, y));
    if (y > 198) {
        for (int i = 0; i < 4; i++) {
            float z = x * (.016f - .003f * i) + i * 135.3f;
            float m = fbm2(z, 18 + i, 7) + .46f * fbm2(z * 3, 5 + i, 5);
            float slope = sm(798 - i * 14, 979 + 48 * i, x);
            float foot = 315 + 11 * i;
            float h = foot - (m - .58f) * 50 - (55 + 20 * i) * slope + 18 * gauss((x - 816) / 60);
            if (y < h)
                continue;
            V3 ridge = mix(poppy * .133f + plum * .064f, ink * 1.34f, i / 3.f);
            float light = gauss(dx / 113) * (.43f - .13f * i);
            ridge += sun * light * (.53f + gauss((y - h) / 18) * .19f);
            ridge += plum * (.075f * sm(h, foot + 10, y));
            ridge += poppy * (.081f * (1.21f - .24f * i) * gauss((y - foot) / 13));
            ridge *= 1 + .21f * (fbm2(.1f * x + 2 * b, .032f * y, 5) - .5f);
            c = ridge;
        }
        c += sun * (gauss(dx / 103) * .17f * gauss((y - 343) / 33));
    }
    if (x > 755 && y > 293) {
        float town = sm(755, 918, x);
        float line = 351 - town * (8 + 12 * n2(x * .054f, 23) + 9 * h1(int(x * .69f)));
        c = mix(c, ink + poppy * (.018f + .03f * n2(x * .33f, y)), sm(line - .24f, line + .24f, y) * .83f);
    }
    return c * sm(353, 350, y);
}
static void backdrop() {
    init(540);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < plate.h; j++) {
        for (int i = 0; i < plate.w; i++) {
            plate.p[j * plate.w + i] = sky((i + .5f) / scale, (j + .5f) / scale);
        }
    }
    Rng r{14248};
    for (int i = 0; i < 780; i++) {
        float x = 960 * r.f(), y = 33 + r.f() * 171;
        float k = sq(r.f()) * sm(194, 67, y);
        if (k > .02f)
            gem(pt(x, y), .1f + .42f * sq(r.f()), mix(amber, ice, r.f()) * k, .4f);
    }
    for (int j = 0; j < 16; j++) {
        float x = 833 + r.f() * 157;
        for (int k = 0; k < 22; k++) {
            float tx = x + 17 * dust(r);
            dotlight(pt(tx, 349 - 5 * r.f() - sq((tx - 790) * .021f) * r.f()), .16f + .26f * r.f(),
                     amber * (.1f + 3 * sq(r.f())));
        }
    }
}
} // namespace tide
