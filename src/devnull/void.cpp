// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Looking back. The camera sees the outside world in a narrow annulus.
// Its azimuth is the horizontal coordinate in a panorama of the city.
constexpr float SHADOW = 0, CENTER_X = 0, CENTER_Y = 0, LENS_SHIFT = 0;
constexpr bool GROUND_PLANE = false;
constexpr float BLOOM_PROFILE[] = {.071f, .063f, .064f, .057f, .055f, .047f, .045f, .04f, .081f};
#include "strokes.h"
using namespace night;
const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f, cobalt = azure * azure * azure,
         midnight = cobalt * cobalt;
const V3 ember = ORANGE * ORANGE, rose = MAGENTA * MAGENTA;
constexpr float tilt = .215f, aspect = .638f, centreX = 463, centreY = 272;
const float C = cosf(tilt), S = sinf(tilt);
static V3 screen(float u, float v) {
    return pt(centreX + C * u - aspect * S * v, centreY - S * u - aspect * C * v);
}
static V3 point(float a, float r) { return screen(r * cosf(a), r * sinf(a)); }
static V3 view(V3 d) { return screen(-540 * d.x / d.z, -540 * d.y / d.z); }
static V3 sky(V3 d) {
    P p = view(d);
    return read(p.x, p.y);
}
static void ground_surf(V3, float, Surf &) {}

// The light is hottest in the west, almost entirely blue in the east.
static float heat(float x, float y) { return sm(.48f, -.64f, x + .38f * y + .34f * x * y); }
static V3 skyglow(float x, float y) {
    float u = C * (x - centreX) - S * (y - centreY), v = (-S * (x - centreX) - C * (y - centreY)) / aspect;
    float r = sqrtf(u * u + v * v) + 1e-6f;
    float X = u / r, Y = v / r, a = atan2f(v, u);
    float west = expf(24 * (cosf(a + 2.68f) - 1)), east = gauss((a - .23f) * 3.4f);
    float t = heat(X, Y);
    V3 tint = mix(azure, ORANGE, t);
    V3 glow = mix(ice, ACCENT, t);
    V3 col = midnight * .003f;
    if (r < 188)
        return col;
    // Sample along cylinders. Shear the vortices in the orbital direction.
    float l = (r - 341) / 70;
    auto layer = [&](float d, float k, float z, int oct) {
        return fbm3({cosf(d) * k, sinf(d) * k, z}, oct) - .5f;
    };
    float n = layer(a + .28f * l, 3, 1.8f * l, 6);
    float m = layer(a + .13f * l + 1.1f * n, 8, 3 * l + 4 * n, 6);
    float q = layer(a + .36f * l + .27f * m, 18, l * 6 + n * 6 + 3 * m, 6);
    float g = expf(3.1f * n + 2.6f * m + 1.7f * q);
    float w = l + .26f * n + .16f * m;
    float p = layer(a + l * .49f, 23, 36 * w, 6);
    float swirl = layer(a + .77f * w, 34, 192 * w + 8 * p, 4);
    float inner = sm(-2.09f, -.64f, l);
    float cloud = gauss((l - .39f) / 1.14f) * g;
    col += (tint + rose * .19f) * ((.023f * cloud + .019f * gauss(w / 1.49f)) * inner);
    col += mix(cobalt, rose, .16f) * (cloud * .092f * sm(2, 0, l) * inner);
    col += tint * ((.34f + .85f * west + .71f * east) * gauss((w - .68f) / .56f) * (.69f + .44f * g));
    float gas = expf(2.87f * p + 2.31f * swirl + 1.26f * m + 1.7f * n);
    float luminosity = (.29f + 1.19f * west + .86f * east) * gas * gauss((w - .3f) / .17f);
    col += mix(tint, glow, sm(.14f, 1.5f, luminosity)) * luminosity;
    col += glow * ((1.24f + 1.72f * east + 2.6f * west) * gauss((r - 356) / 1.47f));
    col += tint * (.2f * gauss((r - 353) / 12) * (.4f + g));
    // A much fainter, inverted and radially compressed image of the light.
    col +=
        mix(ember, azure, t) *
        ((.09f * gauss((w + .195f) / .042f) * gas + .24f * gauss((r - 331) / .72f)) * (.61f + west + east));
    // A second image of the skyline, inverted against the inner arc.
    // Each row has its own integer number of buildings per revolution.
    float dr = 343 - r;
    if (dr >= 0 && dr < 62) {
        float coast = fbm2(12 * X, 12 * Y, 4);
        for (int row = 0; row < 3; row++) {
            int count = 1030 - 207 * row;
            float angle = (a / (2 * PI) + .5f) * count;
            int i = int(angle);
            float y = dr - row * 4;
            float lot = h2(i, row + 415);
            float h = (8 + 3 * row + 14 * sq(h2(i, row))) * (.39f + coast * 1.29f);
            if (y < 0 || y >= h)
                continue;
            float side = fr(angle);
            float level = y * (.74f + .97f * lot);
            float power = h3(i, row, int(level));
            float pane = sm(.15f, .33f, side) * sm(.89f, .79f, side) * sm(.39f, .49f, fr(level));
            float beacon = gauss((y - h + .38f) / .29f) * sm(.58f, .77f, lot);
            V3 windows = lot < .13f ? mix(ACCENT, ice, t) : mix(azure, ORANGE, t);
            V3 echo = col * .57f + tint * (.016f + .018f * lot) +
                      windows * ((.21f + .89f * lot) * pane * sq(sq(power))) + glow * (.71f * beacon);
            col = mix(col, echo, sm(0, 7, y) * sm(h, h - .49f, y));
        }
    }
    return col;
}
static Img streak;
static V3 atmosphere(V3 d, float z) {
    P p = view(d);
    V3 light = sample(streak, p.x, p.y);
    float r = -540 * sqrtf(sq(d.x) + sq(d.y)) / d.z;
    float w = -d.z * z;
    float cold = sm(-.31f, .31f, d.x);
    V3 hue = mix(ORANGE, azure, cold);
    float glow = sm(170, 547, w) * sm(633, 370, r) * sm(316, 394, r);
    if (z < T_FAR)
        light += hue * (.085f * sq(glow));
    return light;
}
#include "annulus.h"

static void build_scene() {
    V3 right = {C, -S / aspect, 0}, up = {S, C / aspect, 0};
    cam = {{}, v3(0, 0, -1) + (right * (480 - centreX) + up * (centreY - 270)) / 540, right, up, 1};
    FOG_S = 0;
    VIGN = .42f;
    AMB_SKY = AMB_GND = azure * .096f;
    BLOOM = 1.44f;
    FIREFLY = 24;
    AO_DIST = 11;
    scale = std::clamp(image_width / 750, 3, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for schedule(dynamic, 4)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = skyglow((i + .5f) / scale, (j + .5f) / scale);
    streak.w = plate.w;
    streak.h = plate.h;
    streak.p.resize(plate.p.size());
    std::swap(plate, streak);
    ring();
    bands();
    std::swap(plate, streak);
    AIR_LIGHT = atmosphere;
}
