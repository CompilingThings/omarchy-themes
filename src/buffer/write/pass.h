// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Each rib of the pass is projected from its own creased height map.
// Store the whole pass so the lake can reflect its lamps and cliffs.
namespace pass {
constexpr int S = 5, W = 960 * S + 1, H = 540 * S + 1;
static Img backdrop;

static V3 sky(float x, float y) {
    float dx = x - 375;
    float u = .009f * (x - .54f * y), v = .024f * (y + .21f * x);
    float shear = fbm2(u, v * .86f, 6);
    float n = fbm2(u * 1.67f, v * 1.5f + 2.4f * shear, 7);
    float patch = sm(.36f, .84f, shear * .42f + n * .58f);
    float gap = gauss((dx + .23f * (y - 150)) / 235) * sm(-28, 186, y);
    float sun = gauss((dx + .22f * (y - 138)) / 87) * gauss((y - 171) / 87);
    V3 c = mix(steel * .049f, frost * .59f, gap);
    c += mix(MAGENTA, gold, gap) * (.18f * gap + 2.09f * sun);
    c = mix(c, steel * (.015f + .079f * gap) + MAGENTA * (.17f * sun), .95f * patch);
    c += BRIGHT_FOREGROUND * (.19f * sun * sm(.59f, .4f, n));
    return c;
}

struct Point {
    float x, y;
};
static float profile(int k, float x) {
    static const Point edge[4][22] = {
        {{0, 73},
         {139, 49},
         {212, 112},
         {269, 90},
         {309, 105},
         {346, 78},
         {403, 147},
         {448, 116},
         {466, 134},
         {508, 93},
         {554, 147},
         {628, 78},
         {960, 94}},
        {{0, 62},    {100, 139}, {157, 119}, {188, 130}, {235, 86},  {246, 54},  {254, 76},  {262, 71},
         {278, 109}, {294, 124}, {313, 162}, {334, 159}, {357, 184}, {380, 201}, {435, 169}, {492, 65},
         {510, 83},  {541, 23},  {598, 109}, {643, 54},  {808, 0},   {960, 90}},
        {{0, 17},    {38, 68},   {105, 31},  {125, 54},  {149, 32},  {174, 11},  {196, 87},
         {208, 71},  {244, 132}, {256, 147}, {266, 135}, {316, 208}, {375, 259}, {414, 229},
         {469, 209}, {515, 148}, {533, 153}, {567, 98},  {602, 122}, {714, 38},  {960, 0}},
        {{0, -65},   {44, 16},   {67, -13},  {104, 68},  {115, 62},  {142, 126}, {172, 121}, {198, 175},
         {235, 191}, {324, 274}, {357, 295}, {398, 316}, {469, 250}, {530, 248}, {588, 193}, {611, 154},
         {649, 167}, {702, 81},  {725, 93},  {784, 8},   {858, 64},  {960, -14}}};
    auto p = edge[k];
    while (p[1].x < x)
        ++p;
    return mixf(p[0].y, p[1].y, (x - p[0].x) / (p[1].x - p[0].x));
}
static float cliff(float x, float z, int k) {
    float u = x + k * 653, v = z - k * 73;
    float w = fbm2(.018f * u, .009f * v, 5) - .47f;
    float lean = .16f * sinf(.034f * u + 1) - .24f * cosf(.012f * u - .3f);
    float a = u + .65f * z * lean + 26 * w;
    float b = v + 16 * fbm2(.009f * u, .026f * v, 4);
    float ridge = profile(k, std::clamp(x + 1.06f * z * lean + 17 * w, 0.f, 960.f));
    float flake = 0, amp = 47;
    a *= .028f;
    b *= .024f;
    for (int i = 0; i < 8; i++) {
        float r = fabsf(n2(a, b) - .49f);
        flake += amp * (r - .163f);
        float l = a * 1.93f + b * .88f + 18;
        b = b * 1.93f - a * .88f;
        a = l;
        amp *= .477f;
    }
    return ridge + fabsf(z) * (z < 0 ? 2.9f : 1.27f) + flake * (.82f + sm(6, 98, z) * .61f);
}
static void ridge(int k) {
    constexpr int lo = -12 * S, hi = 416 * S;
    std::vector<float> heights((hi - lo) * W), lit(heights.size());
#pragma omp parallel for
    for (int j = lo; j < hi; j++) {
        auto row = heights.data() + (j - lo) * W, light = lit.data() + (j - lo) * W;
        for (int i = 0; i < W; i++)
            row[i] = cliff(i / float(S), j / float(S), k);
        for (int d : {-1, 1}) {
            float lowest = 800;
            for (int i = 375 * S; i >= 0 && i < W; i += d) {
                light[i] = sm(2, -.1f, row[i] - lowest);
                lowest = fminf(row[i], lowest) + .54f / S;
            }
        }
    }
#pragma omp parallel for schedule(static, 64)
    for (int i = 0; i < W; i++) {
        int bottom = H;
        float last = H, x = float(i) / S;
        V3 prev{};
        int r = std::min({7, i, W - i - 1});
        for (int j = hi - 8; j >= lo + 7; --j) {
            int idx = i + (j - lo) * W;
            auto p = heights.data() + idx;
            float y = *p;
            if (y * S > bottom + 1) continue;
            float z = float(j) / S;
            float dx = r ? (p[1] - p[-1]) * S * .5f : 0;
            float dz = (p[W] - p[-W]) * S * .5f - .2f;
            V3 n = norm(v3(dx, 1, dz));
            float sx = (p[r] - p[-r]) * .35f, sz = (p[W * 7] - p[-W * 7]) * .35f - .2f;
            float tilt = 1 / sqrtf(1 + sq(sx) + sq(sz));
            float edge = sm(-.73f, .9f, p[r] + p[-r] + p[W * 7] + p[-W * 7] - 4 * y);
            float sun = (375 - x) / sqrtf(sq(375 - x) + sq(51));
            float direct = sat(sun * n.x + .47f * n.y - .27f * n.z) * lit[idx];
            float snow =
                sm(.12f, .44f,
                   .52f * n.y + .48f * tilt + .08f * edge + .22f * (fbm2(.042f * x, .057f * z, 4) - .5f));
            float colour = sm(278, 57, y) * gauss((x - 375) / 385);
            float value = (.5f + .45f * edge) * (.84f + .16f * n.x);
            V3 c = mix(steel * .019f, frost * .272f, sq(snow)) * value;
            c += mix(frost, gold, colour) * ((.048f + 1.23f * sq(snow)) * sq(direct) * value);
            c *= 1.25f - .37f * k;
            float m = fbm2(.014f * x, .026f * y + 63 * k, 5);
            float gap = gauss((x - 375) / 208) * sm(0, 192, y);
            float roll = fbm2(x * .026f, y * .046f + 1.81f * m, 6);
            float cloud = sm(.29f, .77f, .6f * m + .4f * roll);
            float depth = sm(218, 4, z);
            float haze[] = {.79f, .54f, .22f, .024f};
            V3 air = steel * (.16f + .29f * gap) + frost * (.24f * gap) + gold * (.55f * gap * gap);
            float f = haze[k] * (.28f + .72f * depth + .87f * sm(51, 262, y)) * (.75f + .55f * cloud);
            c = mix(c, air * .77f, sat(f) * .93f);
            c += air * (.56f * gauss((y - 149 - 14 * k + 64 * (m - .5f)) / 64) * cloud * gap);
            c += ice * (.022f * sm(163, 303, y));
            float squall = sm(.37f, .68f, m * .36f + roll * .64f);
            V3 gauze = frost * .29f + steel * .17f + gold * (.09f * gap);
            c = mix(c, gauze, squall * (.65f - .2f * k) * sm(17, 133, y));
            int stop = std::max(0, (int)ceilf(y * S));
            while (bottom > stop) {
                --bottom;
                backdrop.p[i + bottom * W] = mix(c, prev, sat((bottom - y * S) / fmaxf(.001f, last - y * S)));
            }
            last = y * S;
            prev = c;
        }
    }
}
static V3 read(float x, float y) {
    x = std::clamp(x * S, 0.f, W - 1.001f);
    y = std::clamp(y * S, 0.f, H - 1.001f);
    int i = x, j = y;
    const V3 *p = &backdrop.p[i + j * W];
    return mix(mix(p[0], p[1], x - i), mix(p[W], p[W + 1], x - i), y - j);
}
static void init() {
    backdrop = {W, H, std::vector<V3>(W * H)};
#pragma omp parallel for
    for (int j = 0; j < 194 * S; j++)
        for (int i = 0; i < W; i++)
            backdrop.p[i + j * W] = sky(float(i) / S, float(j) / S);
    for (int k = 0; k < 4; k++)
        ridge(k);
}
} // namespace pass
