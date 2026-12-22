// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static float bloomAt(float x, float y, float w, float h) { return expf(-sq(x / w) - sq(y / h)); }

// Rotated turbulence, stretched in the direction of the wind.
static float turbulence(float x, float y, int n, float fall = .53f) {
    float a = .52f, q = 0;
    for (int i = 0; i < n; i++) {
        q += (n2(x, y) - .5f) * a;
        float t = x * 1.68f - y * 1.26f + 34.52f;
        y = x * 1.26f + y * 1.68f - 46.9f;
        x = t;
        a *= fall;
    }
    return q;
}

struct Wind {
    float big, roll, fine;
    Wind(float u, float v) {
        float dx = turbulence(u, v, 5);
        float dy = turbulence(u + 10, v + 15, 5);
        big = turbulence(u + .88f * dy, v + .65f * dx, 6);
        roll = turbulence(2 * u + 1.33f * dy, 2 * v + 1.35f * big, 7);
        fine = turbulence(5 * u + 1.52f * roll + 2 * dx, 5 * v + 2.76f * big + roll, 6);
    }
};
static V3 sky(V3 d) {
    V3 q = d * (540 * cam.focal / dot(d, cam.fwd));
    float x = 480 + dot(q, cam.right), y = 270 - dot(q, cam.up);
    float moon = bloomAt(x - 753, y - 184, 224, 199);
    float heat = bloomAt(x - 373, y - 222, 154, 154);
    float high = sm(0, 375, y);
    V3 c = silver * (.027f + .089f * high) + moonlight * (.38f * moon);
    c += copper * (.19f * heat);
    // High, thin wisps catch silver light. A few stars show above them.
    float u = x / 245, v = (y - .097f * x) / 92;
    Wind highWind(u, v);
    float clouds = .49f + 1.84f * highWind.big + highWind.roll + .62f * highWind.fine;
    c *= 1 - .71f * sat(clouds);
    c += silver * (.18f * sq(moon) * sm(.79f, .01f, clouds));
    float glint = bloomAt(x - 716, y - 192, 116, 90);
    c += moonlight * (.24f * glint * (.6f + highWind.fine));
    int i = floorf(x / 11), j = floorf(y / 11);
    float mag = h2(i, j);
    if (mag > .69f) {
        float r =
            sq(x - 11 * (i + .13f + .74f * h2(i - 61, j))) + sq(y - 11 * (j + .13f + .74f * h2(j + 12, i)));
        c += moonlight * (sq(sq(sq(mag))) * sm(250, 48, y) * sm(.91f, .11f, clouds) *
                          (expf(-r * 12) * 1.72f + expf(-r * .79f) * .068f));
    }
    // Storm front. Shape the larger anvils before eroding their edges.
    for (int layer = 0; layer < 3; layer++) {
        float h = 267 + 69 * layer + 71 * sinf(x * .008f + layer * 4.f);
        if (y < h - 144)
            continue;
        float u = x / (153 - 26 * layer), v = (y + 24 * layer) / (119 - 26 * layer);
        Wind w(u + layer * 13, v);
        float edge = (y - h) * .0097f + 1.76f * w.big + .97f * w.roll + .51f * w.fine;
        float rim = expf(-sq((edge - .11f) * 4.1f));
        float body = sat(.41f + w.big + .68f * w.roll + .52f * w.fine);
        float inner = expf(-sq((edge - .34f) * 11.f));
        float flux = (1 + .55f * w.roll) * (.048f + .11f * body + .44f * rim + .073f * inner);
        V3 storm = silver * (.018f + .078f * body);
        storm += moonlight * (flux * (moon + .12f));
        storm += copper * (heat * (.26f + flux));
        c = mix(c, storm, sm(-.24f, .26f, edge) * sm(h - 144, h - 106, y));
    }
    return c;
}

static V3 vapour(V3, V3 d, float t, float &tr) {
    if (t < 42)
        return {};
    V3 q = d * (540 * cam.focal / dot(d, cam.fwd));
    float x = 480 + dot(q, cam.right), y = 270 - dot(q, cam.up);
    float glow = bloomAt(x - 350, y - 196, 102, 113) + .52f * bloomAt(x - 553, y - 180, 65, 69);
    V3 c = copper * (.013f * glow);
    for (V3 source : flash) {
        float a = dot(source, d);
        V3 q = source - d * a;
        float f = sm(a - 12, a - 2, t);
        c += gold * (f * .32f * expf(-dot(q, q) * .82f));
        c += copper * (f * .14f * expf(-dot(q, q) * .026f));
    }
    float far = sm(157, 564, t);
    if (t < T_FAR) {
        float f = .012f + .79f * far;
        tr = 1 - f;
        c += silver * (f * (.064f + .14f * sm(0, 384, y)));
    }
    // Two colder layers crossing in front at different heights.
    if (y > 208) {
        float u = x / 178, v = y / 62 + .27f * sinf(.007f * x);
        Wind w(u - 7, v);
        float m = w.big + .47f * w.roll + .26f * w.fine;
        float f = sm(292, 453, y - 164 * m);
        float e = sm(0, .36f, f) * sm(1, .26f, f);
        float h = bloomAt(x - 321, y - 311, 111, 84);
        V3 L = moonlight * (.027f + .09f * (.5f + m) + .155f * e);
        L += copper * (h * (.34f + 1.16f * e));
        float shaft = sm(172, 316, x) * sm(524, 366, x);
        float a = .96f * sm(209, 326, y) * f * (1 - .89f * shaft);
        tr *= 1 - a;
        c = mix(c, L, a);
        if (y > 316) {
            float wisp = turbulence(u * 1.6f, v * 4.2f + m, 7);
            float b = sm(366, 497, y + 105 * wisp - 104 * m) * sm(317, 369, y) * (.95f - .61f * shaft);
            V3 L2 = silver * (.057f + .165f * sat(.71f + m + wisp));
            c = mix(c, L2, b);
            tr *= 1 - b;
            float valley = sm(398, 509, y + 21 * wisp + 27 * m);
            tr *= 1 - .84f * valley;
            c = mix(c, silver * (.049f + .031f * m), .84f * valley);
        }
    }
    return c;
}
