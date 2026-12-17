// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace parse {
// A gallery projecting from the wall. All measurements are relative to
// the rear wall so the same fitted units can face into each end of the bay.
static void gallery(V3 o, V3 x, V3 z, float width, int seed) {
    Rng rng{hsh(seed)};
    auto P = [&](float a, float b, float c) { return o + x * a + Y * b + z * c; };
    auto block = [&](float a, float b, float c, float w, float h, float d, V3 colour) {
        plate(colour);
        cube(P(a, b, c), {w, h, d}, x, Y, z);
    };
    block(0, -2, 2, width, 2, 5, iron);
    block(0, 0, 3, width, .35f, 5, steel);
    int count = int(width / 6);
    float span = width * 2 / count;
    for (int i = 0; i < count; ++i) {
        float a = span * (i + .5f) - width;
        float h = 1 + 15 * sq(rng.f());
        float d = 2 + 4 * rng.f();
        block(a, h * .5f, 1, span * .49f, h * .5f, d, i % 3 ? iron : steel);
        block(a, -2.6f, 7, span * .38f, 2.6f, 1.3f, i % 4 ? ink : iron);
        block(a, -3.77f, 8, span * .41f, .55f, 1, steel);
        float tint = rng.f();
        V3 c = tint < .48f ? hot : current;
        if (rng.f() < .65f)
            line(P(a - span * .5f, -.43f, 8), P(a + span * .5f, -.43f, 8), .12f, c * .61f);
        if (i % 3 == 1) {
            plate(iron);
            cyl(P(a, h, 1), P(a, h + 9, 1), .21f);
            dotlamp(P(a, h + 9, 1), .24f, heat * 2.39f);
        }
        for (int j = 1; j < h; j += 2)
            for (int k = -4; k <= 4; k++) {
                if (rng.f() < .32f)
                    continue;
                V3 p = P(a + .097f * k * span, j, d + 1.04f);
                line(p, p + x * (.065f * span), .16f, c * (.14f + sq(rng.f()) * .89f));
            }
        if (i % 2) {
            V3 p = P(a, -4, 7);
            plate(iron);
            cyl(p, P(a, -11, 0), .61f);
            cyl(p, P(a, -6, 0), .35f);
            dotlamp(p - z * .58f - Y * 1.24f, .41f, ORANGE * 1.6f);
        }
    }
}

static void wall(V3 o, V3 x, V3 z, int count, float span, int seed) {
    Rng rng{hsh(seed)};
    auto P = [&](float a, float b, float c) { return o + x * a + Y * b + z * c; };
    auto block = [&](float a, float b, float c, float w, float h, float d, V3 colour) {
        plate(colour);
        cube(P(a, b, c), {w, h, d}, x, Y, z);
    };
    for (int i = 0; i < count; i++) {
        float x0 = span * (i + .5f);
        block(x0, 63, -6, span * .5f, 156, 4, ink);
        block(x0, 60, -1, span * .465f, 151, 3, iron * .62f);
        block(x0 - span * .47f, 61, 4, 3.7f, 155, 6, steel);
        block(x0 - span * .47f, 59, 11, 1.1f, 151, 1, iron);
        for (int k = -2; k < 3; k++) {
            float v = x0 + span * .166f * k;
            float t = rng.f();
            block(v, 60, 1, span * .078f, 152, 2 + t * 2, t > .5f ? ink : iron);
            if (t < .2f) {
                float h = 120 * sq(rng.f());
                line(P(v, h, 5), P(v, 191, 5), .28f, current * .21f);
                line(P(v + 1, h, 5), P(v + 1, 191, 5), .21f, current * .11f);
            }
        }
        for (int k = 0; k < 4; ++k) {
            if (rng.f() < .44f)
                continue;
            float y = -45 + k * 59 + (rng.f() - .5f) * 26;
            gallery(P(x0, y, 4), x, z, span * .475f, seed + 100 * i + k);
            plate(iron);
            for (int j = 0; j < 5; j++) {
                V3 p = P(x0 + (rng.f() - .5f) * span * .85f, y, 11);
                cyl(p, p - Y * (8 + 54 * rng.f()), .12f);
            }
        }
        for (int k = 0; k < 3; ++k) {
            float y = -29 + k * 91;
            float a = x0 - span * .47f;
            block(a, y + 2, 8, 4, 7, 7, iron);
            block(a, y, 14, 2.6f, 6.5f, 2, steel);
            for (float j : {-1.f, 1.f}) {
                V3 p = P(a + 1.97f * j, y, 16.03f);
                line(p - Y * 5, p + Y * 5, .24f, hot * .83f);
                plate(steel);
                cyl(p - Y * 7, p - Y * 53 - z * 9, .83f);
            }
        }
    }
}

static void shed() {
    wall({-148, 0, 383}, X, -Z, 8, 48, 42);
    wall({-119, 0, 0}, Z, X, 8, 49, 335);
    wall({209, 0, 383}, -Z, -X, 7, 54, 988);
    gallery({60, -43, 218}, X, -Z, 169, 1481);
    gallery({7, -48, 163}, X, -Z, 108, 81);
    Rng rng{5464};
    // Aisles between the lifting rails are open to the light above.
    for (int i = 0; i < 5; i++) {
        float z = 136 + i * 48.f;
        V3 a = {-119, 119, z}, b = {209, 119, z};
        for (float s : {-1.f, 1.f}) {
            V3 d = Z * (s * 5.17f);
            plate(iron);
            beam(a + d, b + d, 2.5f, 1.35f);
            beam(a + d - Y * 12, b + d - Y * 12, 1.2f, 1.39f);
            for (int j = 0; j < 33; ++j) {
                V3 p = mix(a, b, j / 33.f) + d;
                V3 q = mix(a, b, (j + 1) / 33.f) + d;
                plate(iron);
                beam(p, p - Y * 12, .32f, .54f);
                beam(p - Y * (j % 2 ? 12 : 0), q - Y * (j % 2 ? 0 : 12), .35f, .18f);
                if (j % 3 == 1) {
                    plate(ink);
                    box(p - Y * 13, {3.4f, 1, 2});
                    line(p - Y * 14 - X * 2.5f, p - Y * 14 + X * 2.5f, .43f, (j % 2 ? CYAN : ORANGE) * 1.97f);
                }
                if (j % 9 == 5) {
                    for (int k = 0; k < 8; ++k) {
                        V3 t = p - Y * 13 + X * (rng.f() * 7 - 3.5f);
                        plate(iron);
                        cyl(t, t - Y * (2 + 67 * rng.f()), .064f + .18f * rng.f());
                    }
                }
            }
        }
        for (auto p : {a, b}) {
            V3 t = p - Y * 12, r = norm(b + a - p - p);
            plate(iron);
            beam(t + r * 59, t - Y * 68, 4, 6);
            beam(t + r * 70, t - Y * 77, 1.7f, 4.2f);
            line(t + r * 64, t - Y * 73, .28f, current * .49f);
        }
    }
}

// Depth in the shed comes from several layers of diffusely lit air.
// The light falls between the rails, breaking into shafts in the dust.
static V3 mist(V3 o, V3 d, float t, float &tr) {
    float k = dot(d, cam.fwd);
    float z = t * k;
    float x = dot(d, cam.right) * cam.focal / k;
    float y = dot(d, cam.up) * cam.focal / k;
    float h = sat((z - 57) / 300);
    tr = expf(-1.44f * sq(h));
    float veil = 1 - tr;
    float v = x - .42f * y;
    float a = n2(v * 5, y * .87f);
    float b = n2(v * 32 + 7.3f, y * 1.03f);
    float c = n2(v * 152, y * 1.78f);
    float r = expf(-sq((v - .21f) / .26f));
    float shafts = (.24f + .95f * a + .35f * b + .23f * c);
    float sheen = sm(-.32f, .4f, y);
    float streak = sm(-.04f, .51f, 1 - fabsf((v - .27f) * 13)) * (.36f + .56f * b + .16f * c);
    float glare = sm(91, 273, z);
    V3 result = BACKGROUND * (.2f * veil + h * .24f);
    result += current * ((.077f * shafts * r + .19f * streak) * glare * (.26f + sheen));
    result += mix(BACKGROUND, GREEN, .32f) * (veil * (.057f + .22f * shafts));
    result += hot * (sm(.11f, -.81f, y) * sq(h) * (.021f + .023f * a));
    for (const auto &a : arcs) {
        V3 q = a.p - o;
        float depth = dot(q, d);
        V3 delta = q - d * depth;
        float distance = dot(delta, delta);
        float streak = sq(dot(delta, cam.up) * 2.72f) + sq(dot(delta, cam.right) * .11f);
        float intensity = sm(depth - 12, depth - 2, t) * a.brightness;
        result += heat * (intensity * (.42f / sq(1 + distance * .036f) + 1.09f / (1 + distance)));
        result += ORANGE * (intensity * (.69f / sq(1 + streak) + 1.26f / (1 + distance * 1.36f)));
    }
    float gas = observatory::vapour(9 * x, 9 * y, 5, .61f);
    float sun = expf(-sq((x + .39f) / .34f) - sq((y + .23f) / .21f));
    float plume = sm(-.22f, .21f, gas + .052f * n2(x * 52, y * 52));
    result += hot * (sun * glare * (.014f + .117f * plume));
    result += GREEN * (plume * glare * sheen * .094f);
    return result + ionLight(o, d, t);
}
} // namespace parse
