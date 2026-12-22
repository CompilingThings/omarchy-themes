// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
// The teals of the snow are Miasma green in deep shadow.
static const V3 ICE = FOREGROUND * v3(.67, .86, 1.16), INK = GREEN * v3(.017, .049, .18);

static V3 sky(V3 d) {
    float x = d.x / d.z, y = d.y / d.z;
    float dx = x - .34f;
    float ember = expf(-sq(dx / .54f) - sq(y / .089f));
    V3 horizon = mix(GREEN * v3(.71, 1.24, 2.39), MAGENTA * v3(2.9, 2.95, 3.8), ember);
    V3 c = mix(horizon, INK, sm(.004, .164, y));
    V3 tide = GREEN * v3(.07, .28, .78);
    for (int i = 0; i < 3; i++) {
        float foot = i * .047f - .084f;
        float nx = x * (6 + i * 2) + i * 2.53f;
        float n = fbm2(nx, 4 + i * 7, 8);
        float height = .065f + (.078f - .025f * i) * sm(.29, .64, fabsf(dx)) + .166f * (n - .48f) - i * .045f;
        if (y < height) {
            float shear = fbm2(x * 53, y * 89, 5);
            float rock = fbm2(nx * 6 + y * 9 + shear, 106 * y + 3, 6),
                  gully = fbm2(nx * 22 + y * 105 + shear * 6, y * 33, 4);
            float snow = sm(.13, .68, 3.9f * (y - foot) + rock + .6f * gully - .77f - .11f * i);
            float a = sm(height - .09, height + .012f, y);
            c = mix(tide, horizon, (.075f + .13f * (2 - i)) * (1 - .66f * a)) +
                mix(ICE, SUN, .73f * ember) * (snow * (.09f - .033f * i) * gully);
        }
    }
    // Fine points of starlight and the crescent in the west.
    float u = x * 67, v = y * 67;
    int a = floorf(u), b = floorf(v);
    if (h2(a, b) > .81f && y > .082) {
        float r = sq(fr(u) - (.21f + .58f * h2(a - 17, b))) + sq(fr(v) - (.21f + .58f * h2(a, b + 23)));
        c += IVORY * (sm(.08, .2, y) * expf(-r * 1300) * h2(a + 99, b) * 4);
    }
    float mx = x - .147f, my = y - .123f;
    float f = sqrtf(mx * mx + my * my);
    c += SUN * (.41f * expf(-f * 78) + .042f * expf(-f * 23));
    if (f < .018f) {
        float disk = sqrtf(sq(mx + .0068f) + sq(my - .004f));
        if (disk > .017f)
            c = SUN * 7;
        else
            c = mix(c, INK, .4);
    }
    return c;
}

static float drift(float x, float z) {
    float u = fbm2(.24f * x, .24f * z, 5);
    float k = sm(-2, 14, x + .13f * (z - 18));
    float hill = 23.15f - 4.57f * k - fmaxf(0, z - 21) * .203f;
    float slope = sm(24, 80, z);
    float roll = fbm2(.038f * x, .043f * z, 5) - .49f;
    float sides = sm(.29, .58, fabsf(x - .19f * z) / (z + 5)) * slope;
    return .48f + .32f * u + fmaxf(hill + .47f * (u - .5f) + roll * (.3f + 5 * slope), .32f) +
           sides * (13 + 17 * roll) + slope * (.86f + 2 * roll);
}

// Store the paths in local cells, so each snow sample only visits the
// nearby segments. The light spreads farther under the snow than in air.
struct Fibre {
    V3 p, d, tint;
    float rr, w;
};
constexpr int grid = 160;
static std::vector<Fibre> vein[grid][grid];
static int bin(float f) {
    return std::clamp(int((f + 280) / 4), 0, grid - 1);
}
static void root(V3 a, V3 b, float thickness, V3 colour, int depth) {
    if (depth > 0) {
        V3 delta = b - a;
        V3 tangent = norm(cross(UP, delta));
        V3 m = mix(a, b, roll(.39, .61)) + tangent * len(delta) * roll(-.154, .154);
        root(a, m, thickness, colour, depth - 1);
        root(m, b, thickness * .97f, colour, depth - 1);
        return;
    }
    float r = 6 * thickness;
    V3 v = b - a;
    for (int i = bin(fminf(a.x, b.x) - r); i <= bin(fmaxf(a.x, b.x) + r); i++)
        for (int j = bin(fminf(a.z, b.z) - r); j <= bin(fmaxf(a.z, b.z) + r); j++)
            vein[i][j].push_back({a, v, colour, 1 / dot(v, v), 1 / thickness});
}
static V3 under_snow(V3 p, float n) {
    V3 c = {};
    for (auto &v : vein[bin(p.x)][bin(p.z)]) {
        V3 a = v3(p.x, 0, p.z) - v.p;
        V3 d = a - v.d * sat(dot(a, v.d) * v.rr);
        float r = dot(d, d) * sq(v.w);
        if (r > 36) continue;
        float h = .117f * expf(-r * .14f) + .46f * expf(-r * .94f) + 2.44f * expf(-r * 5.2f);
        V3 k = v.tint * h;
        c = v3(fmaxf(c.x, k.x), fmaxf(c.y, k.y), fmaxf(c.z, k.z));
    }
    return c * sq(.29f + 1.44f * n);
}
static void valley() {
    seeds.s = 108;
    V3 start = {-5, 0, 15};
    // The grain of each root follows the slope. Main branches fork once
    // on the ridge and again as they reach flatter ground in the valley.
    for (int i = 0; i < 4; i++) {
        V3 color = i == 2 ? JADE : AMBER;
        float w = i == 1 ? .212f : .156f;
        V3 a = i < 2 ? start : v3(-3, 0, 18);
        V3 b[] = {{1, 0, 10.4}, {3, 0, 13.7}, {2.6, 0, 18.3}, {1.7, 0, 21.5}};
        V3 c[] = {{14, 0, 17}, {15, 0, 27}, {12, 0, 34}, {5, 0, 42}};
        V3 d[] = {{61, 0, 91}, {29, 0, 85}, {6, 0, 100}, {-19, 0, 78}};
        root(a, b[i], w, color, 4);
        root(b[i], c[i], w * 1.32, color, 5);
        root(c[i], d[i], w * 2.26, color, 5);
        root(b[i], b[i] + v3(roll(3, 14), 0, -5.7f), w * .54f, color * .74, 4);
        for (int j = 0; j < 3; j++) {
            V3 e = {float(i * 33 + 29 * j - 21), 0, roll(196, 244)};
            V3 f = mix(d[i], e, .43f) + v3(roll(-21, 21), 0, 6);
            root(d[i], f, w * (j == 1 ? 4 : 2.5), color, 5);
            root(f, e, w * 3.5f, color, 5);
            root(f, f + v3(roll(-48, 48), 0, roll(31, 64)), .18, color * .68, 4);
        }
    }
    root(start, {-14, 0, 10}, .085, AMBER, 5);
    root(start, {-4, 0, 6}, .129, JADE, 5);
    // Adaptive terrain mesh with normals from a central difference.
    pen(SNOW, ICE);
    Prim snow = base();
    int N = 424, first = verts.size();
    for (int j = 0; j <= 400; j++) {
        float z = 6 * expf(j * .0105);
        for (int i = 0; i <= N; i++) {
            float x = (N * .5f - i) * 2.04f / N * z;
            float h = drift(x, z), e = .003f * z;
            V3 normal = norm(v3(drift(x - e, z) - drift(x + e, z), 2 * e, drift(x, z - e) - drift(x, z + e)));
            verts.push_back({{x, h, z}, normal, {}});
            if (i && j) quad(first + (j - 1) * (N + 1) + i - 1, N + 1, snow);
        }
    }
}
