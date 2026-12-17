// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Four relief maps, lit from the pass and the water. Work a little finer
// than the final image so the same landscape can be seen in reflection.
#pragma once
namespace alps {
constexpr int S = 6, W = 960 * S + 1, H = 250 * S + 1;
static Img paint;
static float edge[W];
static const float west = 379;
static const V3 indigo = BLUE * BLUE * BLUE * BLUE * 11;
static const V3 frost = BLUE * CYAN * 2.8f;
static const V3 fire = YELLOW * YELLOW * ORANGE * 2.45f;
static const V3 honey = YELLOW * YELLOW * 2.0f;
static const V3 late = RED * YELLOW * 1.7f;
static const V3 steel = BLUE * BLUE * 3.3f;
static float shore(float x) {
    x = fminf(W - 1.001f, fmaxf(0, x * S));
    int i = int(x);
    return mixf(edge[i], edge[i + 1], x - i);
}
static V3 sky(float x, float y) {
    x = fminf(W - 1.001f, fmaxf(0, x * S));
    y = fminf(H - 1.001f, fmaxf(0, y * S));
    int i = int(x), j = int(y);
    const auto *p = &paint.p[i + j * W];
    return mix(mix(p[0], p[1], x - i), mix(p[W], p[W + 1], x - i), y - j);
}

struct Knot {
    float x, y;
};
template <int N> static float through(const Knot (&a)[N], float x) {
    for (int k = 1; k < N; k++)
        if (x < a[k].x)
            return mixf(a[k - 1].y, a[k].y, sat((x - a[k - 1].x) / (a[k].x - a[k - 1].x)));
    return a[N - 1].y;
}

static float waterline(float x) {
    static const Knot headlands[] = {
        {0, 226},   {49, 204},  {90, 196},  {117, 176}, {169, 165}, {232, 161}, {238, 158}, {241, 154},
        {244, 152}, {257, 150}, {262, 146}, {274, 145}, {277, 142}, {313, 138}, {323, 133}, {325, 129},
        {363, 124}, {415, 111}, {443, 110}, {476, 114}, {532, 112}, {567, 116}, {625, 119}, {636, 126},
        {678, 129}, {688, 137}, {748, 143}, {788, 159}, {850, 166}, {878, 182}, {960, 195}};
    return through(headlands, x) + (fbm2(.024f * x, 3.5f, 8) - .5f) * 9 + (fbm2(x * .22f, 5, 4) - .5f) * 2.5f;
}

static float divide(int k, float x) {
    static const Knot summit[] = {{0, 45},   {33, 32},  {72, 62},  {113, 49}, {135, 35}, {151, 46}, {178, 38},
                                  {201, 19}, {212, 39}, {218, 36}, {234, 52}, {243, 49}, {259, 59}, {284, 52},
                                  {297, 59}, {304, 57}, {339, 77}, {384, 84}, {430, 66}, {458, 49}, {486, 64},
                                  {526, 51}, {558, 31}, {567, 49}, {575, 43}, {613, 66}, {656, 47}, {685, 60},
                                  {721, 39}, {737, 40}, {761, 18}, {777, 29}, {802, 25}, {836, 55}, {879, 38},
                                  {935, 56}, {960, 45}};
    static const Knot lower[] = {{0, 43},   {47, 75},   {96, 51},  {124, 70},  {151, 64}, {228, 90},
                                 {245, 85}, {320, 103}, {377, 93}, {406, 101}, {474, 75}, {494, 86},
                                 {517, 84}, {560, 98},  {613, 92}, {665, 75},  {680, 82}, {703, 71},
                                 {764, 91}, {842, 42},  {865, 63}, {917, 35},  {960, 47}};
    static const Knot banks[] = {{0, 62},    {78, 87},   {157, 108}, {224, 132}, {286, 120},
                                 {370, 115}, {448, 111}, {535, 106}, {600, 113}, {667, 92},
                                 {725, 110}, {795, 76},  {849, 85},  {960, 58}};
    switch (k) {
    case 0:
        return 71 + (fbm2(x * .022f, 1, 5) - .5f) * 40;
    case 1:
        return through(summit, x);
    case 2:
        return through(lower, x);
    default:
        return through(banks, x);
    }
}

// Distort the divide across depth. A roughness mask leaves broad patches
// of wind-packed snow between steeper rock spines and their scree fans.
static float height(const float *line, int k, float x, float z) {
    float a = x + 712 * k, b = z + 136 * k;
    float slope = .46f * sinf(.019f * a + 1) - .26f * cosf(.033f * a);
    float u = a + slope * z + 19 * (fbm2(.027f * a, .012f * b, 5) - .5f);
    float v = b + 12 * (n2(.026f * a, .036f * b) - .5f);
    float q = std::clamp((u - 712 * k) * S, 0.f, W - 1.001f);
    float ridge = mixf(line[int(q)], line[int(q) + 1], q - int(q));
    float scale = 1 + sm(0, 22, z) * .47f;
    if (k == 3) {
        u += 6 * (fbm2(.038f * a, b * .085f, 4) - .5f);
        v *= 1.83f;
    }
    float raw = 0, amp = (k == 1 ? 18.f : 14.f) * scale;
    u *= .052f;
    v *= .028f;
    for (int j = 0; j < 7; ++j) {
        float n = n2(u, v);
        raw += amp * (fabsf(n - .5f) - .15f);
        amp *= .495f;
        float w = u * 1.81f - v * 1.03f + 45;
        v = u * 1.03f + v * 1.81f + 11;
        u = w;
    }
    return ridge + (z < 0 ? -z * 1.6f : z * 1.12f) + raw;
}

// Wind-swept clouds beneath the first stars.
static V3 afterglow(float x, float y) {
    float dx = x - west, fall = sm(-13, 103, y);
    float halo = expf(-sq(dx / 250));
    float flare = expf(-sq(dx / 116) - sq((y - 81) / 35));
    V3 c = indigo * (.021f + .13f * fall) + steel * (.008f + .085f * fall);
    c += MAGENTA * (.38f * halo * sq(sm(-2, 77, y)));
    c += late * (.38f * halo * sq(sm(9, 88, y)));
    c += fire * (1.35f * flare) + honey * (2.35f * expf(-sq(dx / 33) - sq((y - 78) / 16)));
    float u = .015f * (x + y * .36f), v = .078f * y - .005f * x;
    float w = fbm2(u * .6f, v * .63f + 8, 5);
    float g = fbm2(u * .85f, v + 1.6f * w, 7);
    float wisps = sm(.46f, .81f, g) * sm(2, 40, y);
    V3 cloud = steel * .018f + MAGENTA * (.098f * halo * fall);
    c = mix(c, cloud, wisps * .84f);
    c += mix(RED, fire, fall) *
         (sm(.48f, .64f, g) * sm(.74f, .57f, g) * (.012f + .38f * sq(halo)) * sm(12, 68, y));
    float d = x * .22f, e = y * .22f;
    int i = floorf(d), j = floorf(e);
    float h = h2(i, j);
    if (h > .85f) {
        float r = sq(fr(d) - .22f - .56f * h3(i, j, 43)) + sq(fr(e) - .22f - .56f * h3(i, j, 19));
        float bright = sq(sq((h - .85f) / .15f));
        c += mix(BRIGHT_FOREGROUND, CYAN, h3(j, i, 12)) *
             ((.1f + 1.08f * bright) * expf(-r / (.00055f + .0008f * bright)) * sm(8, 20, y) * sm(84, 31, y) *
              (1 - wisps));
    }
    return c;
}

static V3 face(int k, float x, float y, float z, float shadow, V3 n, float slope, float convex) {
    float h = y - .32f * z;
    float sun = expf(-sq((x - west) / 166));
    float pass = expf(-sq((x - west) / 70) - sq((y - 78) / 23));
    float dx = (west - x) / sqrtf(sq(x - west) + sq(92));
    float sunlit = sat(n.x * dx + n.y * .32f - n.z * .22f);
    float moonlit = sat(.82f * n.x + .55f * n.y - .1f * n.z);
    float relief = .64f + .36f * convex;
    float snow = sm(86, 46, h + 32 * (fbm2(x * .073f, z * .115f, 3) - .45f)) *
                 sm(.30f, .64f, .64f * n.y + .36f * slope + (convex - .5f) * .12f);
    float direct = sunlit * shadow * sm(86, 40, h);
    V3 rock = indigo * .007f + steel * ((.009f + .023f * moonlit) * relief);
    V3 ice = steel * ((.044f + .25f * moonlit) * relief);
    V3 c = mix(rock, ice, snow);
    c += mix(fire, honey, sun * .55f) * ((.11f + 1.51f * snow) * direct * relief);
    float v = (.54f + .47f * fbm2(x * .014f + 12 * k, y * .061f, 4));
    float f = sm(28, 127, y);
    float scatter[] = {.17f, .051f, .026f, .004f};
    float density = scatter[k] * v * (.49f + 1.7f * f);
    c *= (k == 0 ? .49f : k == 1 ? 1 : k == 2 ? .73f : .52f);
    c += mix(steel, MAGENTA * .81f, sun * .89f) * density;
    c += fire * ((k == 0 ? 1.f : k == 1 ? .31f : k == 2 ? .098f : 0) * pass * v);
    if (k < 3 && pass > .01f) {
        float shafts = fbm2((x - west) * (.08f + (80 - y) * .0012f), .031f * y, 4);
        c += honey * ((k == 0 ? 1.02f : k == 1 ? .35f : .086f) * sq(pass) * (.62f + .72f * shafts));
    }
    c += late * (sun * sq(sm(38, 100, y)) * density * 1.56f);
    // Low wisps pick up two different lights on their way across the pass.
    if ((k == 1 || k == 2) && y > 60) {
        float u = x * .019f + 8 * k;
        float level = 84 + 9 * (k - 1) + .00014f * sq(x - 460);
        float v = (y - level) * .12f + 1.29f * (fbm2(u, .034f * y, 4) - .5f);
        float cloud = sm(.38f, .77f, fbm2(u * .68f, 1.6f * v + k, 6));
        float mist = sm(60, 78, y) * cloud * expf(-sq(v * .73f));
        c += mix(frost, honey, sun) * ((k == 1 ? .088f : .046f) * mist);
    }
    float d = fabsf(shore(x) - y);
    float lake = expf(-d * .046f);
    c += frost * (lake * (n.y * .009f + .045f * (.65f + .57f * convex)) * (.41f + v));
    return c;
}

// Distant stands of trees break up the lower outlines. Even the largest
// trees here subtend only a few pixels at wallpaper size.
static void treeLine(int k, const std::vector<int> &crest) {
    Rng rng{119u + unsigned(k) * 191u};
    for (float x = 2; x < 958; x += .22f + .51f * rng.f()) {
        int i = int(x * S), j = crest[i];
        if (j >= (edge[i] - 3) * S || j < 57 * S)
            continue;
        float patch = fbm2(.034f * x, 42 * k, 4);
        float trees = sm(57, 91, float(j) / S) * sm(.25f, .61f, patch);
        if (rng.f() > .23f + trees)
            continue;
        float h = (.42f + .8f * rng.f()) * (k == 2 ? 1.1f : 1.95f) * trees * S;
        if (h < 2)
            continue;
        V3 color = paint.p[j * W + i] * (.77f + .16f * rng.f());
        for (int l = 0; l < h; l++) {
            float radius = (h - l) * (.11f + .13f * rng.f());
            for (int dx = -int(radius); dx <= int(radius); dx++) {
                V3 &pix = paint.p[(j - l) * W + i + dx];
                pix = mix(pix, color, sat(radius + .45f - fabsf(dx)));
            }
        }
    }
}

// Walk the light along each row, then project each ridge from near to far.
// Projecting all four ridges separately keeps the valleys full of air.
static void massif(int k) {
    constexpr int lo = -12 * S, hi = 158 * S;
    std::vector<float> line(W), dem((hi - lo) * W), light(dem.size());
    std::vector<int> crest(W);
    for (int i = 0; i < W; ++i)
        line[i] = divide(k, float(i) / S);
#pragma omp parallel for
    for (int j = lo; j < hi; j++) {
        auto *row = &dem[(j - lo) * W], *l = &light[(j - lo) * W];
        for (int i = 0; i < W; i++)
            row[i] = height(line.data(), k, float(i) / S, float(j) / S);
        for (int dir : {-1, 1}) {
            float ceiling = 1000;
            for (int i = int(west * S); i >= 0 && i < W; i += dir) {
                l[i] = sm(1.6f, -.1f, row[i] - ceiling);
                ceiling = fminf(ceiling, row[i]) + .35f / S;
            }
        }
    }
#pragma omp parallel for schedule(static, 64)
    for (int i = 0; i < W; i++) {
        int top = H;
        float x = float(i) / S;
        V3 prev = {};
        float last = H;
        int r = std::min(6, std::min(i, W - 1 - i));
        for (int j = hi - 8; j >= lo + 7; j--) {
            const int id = i + W * (j - lo);
            auto *p = &dem[id];
            float y = *p;
            if (y * S > top + .999f || y > edge[i] + 4)
                continue;
            float dx = r ? (p[1] - p[-1]) * (S * .5f) : 0, dz = (p[W] - p[-W]) * (S * .5f) - .32f;
            float sx = (p[r] - p[-r]) * .5f, sz = (p[W * 6] - p[-W * 6]) * .5f - .32f;
            float slope = 1 / sqrtf(1 + sq(sx) + sq(sz));
            float rim = sat(.55f + .5f * (p[r] + p[-r] + p[W * 6] + p[-W * 6] - 4 * y));
            V3 col = face(k, x, y, float(j) / S, light[id], norm(v3(dx, 1, dz)), slope, rim);
            int row = std::max(0, (int)ceilf(y * S));
            if (top > row) {
                float span = fmaxf(.001f, last - y * S);
                while (top > row) {
                    --top;
                    paint.p[top * W + i] = mix(col, prev, sat((top - y * S) / span));
                }
            }
            prev = col;
            last = y * S;
        }
        crest[i] = top;
    }
    if (k >= 2)
        treeLine(k, crest);
}

// Tiny shore settlements, broken by the folds of land between them.
static V3 coast(float x, float y, V3 c) {
    float d = shore(x) - y;
    float path = 3.3f + 3 * (fbm2(x * .064f, 63, 4) - .48f);
    float band = expf(-sq((d - path) / 3.8f));
    float density = sm(.48f, .67f, fbm2(x * .031f, 77, 3));
    c += fire * (.04f * density * band);
    if (band > .1f && density > .05f) {
        float u = x * .87f, v = y * 1.39f;
        int i = floorf(u), j = floorf(v);
        float h = h2(j, i);
        if (h < density * band * .39f) {
            float dx = fr(u) - .5f, dy = fr(v) - .5f;
            float r = sq(dx / .175f) + sq(dy / .206f);
            c += mix(YELLOW, fire, h3(i, j, 5)) * (expf(-r) * (.36f + 4 * sq(h3(j, i, 48))));
        }
    }
    return c;
}

static void init() {
    paint.w = W;
    paint.h = H;
    paint.p.resize(size_t(W) * H);
    for (int i = 0; i < W; ++i)
        edge[i] = waterline(float(i) / S);
#pragma omp parallel for
    for (int j = 0; j < 116 * S; ++j)
        for (int i = 0; i < W; ++i)
            paint.p[i + j * W] = afterglow(float(i) / S, float(j) / S);
    for (int k = 0; k < 4; k++)
        massif(k);
#pragma omp parallel for schedule(static, 64)
    for (int i = 0; i < W; ++i) {
        float x = float(i) / S;
        for (int j = int((edge[i] - 14) * S); j < (edge[i] + 1) * S; ++j)
            paint.p[i + j * W] = coast(x, float(j) / S, paint.p[i + j * W]);
    }
}
} // namespace alps
