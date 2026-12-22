// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define MIRROR_SHIFT 0
#define MIRROR_GROUND false
#include "radiance.h"

// Night survey. Coordinates are in units of the 960-wide viewfinder. Work
// in the frame of the strait so both deltas share one drainage basin.
namespace delta {
using namespace night;
const V3 cold = GREEN * v3(.065, 1.72, .86), surf = CYAN * v3(.39, 1.32, 1.71), hot = RED * v3(1.46, .27, .83),
         gold = ORANGE * v3(1.83, 1.17, .39), haze = BLUE * v3(.22, .27, .49),
         indigo = MAGENTA * v3(.3, .15, .51);
constexpr float angle = .186f;
V3 frame(float a, float b) {
    return pt(473 + a * cosf(angle) + b * sinf(angle), 263 - a * sinf(angle) + b * cosf(angle));
}

constexpr int S = 2, W = 630 * S, H = 820 * S;
std::vector<float> basin(W *H, 100.f);
float channel(float x, float y) {
    float u = std::clamp(x * S, .01f, W - 1.1f), v = std::clamp((410 + y) * S, .01f, H - 1.1f);
    int a = int(u), b = int(v);
    auto at = [&](int i) { return mixf(basin[i], basin[i + 1], u - a); };
    return mixf(at(a + b * W), at(a + (b + 1) * W), v - b);
}
// The third component of each control point gives the hydraulic radius.
void river(const Path &curve) {
    V3 a = curve(0);
    int n = int(curve.v.size() * 15);
    for (int k = 1; k <= n; k++) {
        V3 b = curve(float(k) / n), ab = pt(b.x - a.x, b.y - a.y);
        float inv = 1 / (dot(ab, ab) + 1e-7f);
        float w = 38 + fmaxf(a.z, b.z);
        int l = std::max(0, int(S * (fminf(a.x, b.x) - w)));
        int r = std::min(W, int(S * (fmaxf(a.x, b.x) + w)));
        int top = std::max(0, int(S * (410 + fminf(a.y, b.y) - w)));
        int bot = std::min(H, int(S * (410 + fmaxf(a.y, b.y) + w)));
        for (int j = top; j < bot; ++j)
            for (int i = l; i < r; ++i) {
                V3 ap = pt(i / float(S) - a.x, j / float(S) - 410 - a.y);
                float t = sat(dot(ap, ab) * inv);
                float width = mixf(a.z, b.z, t);
                float sd = len(ap - ab * t) - .78f * width;
                float &p = basin[i + j * W];
                p = fminf(p, sd);
            }
        a = b;
    }
}
void drain() {
    river({{600, 92, 27},
           {500, 98, 33},
           {448, 73, 22},
           {405, 68, 26},
           {359, 39, 24},
           {344, -8, 21},
           {298, -24, 18},
           {247, -7, 12},
           {198, -32, 11},
           {166, -26, 8},
           {123, -48, 6},
           {64, -53, 4}});
    river({{528, 80, 9}, {451, 40, 7}, {415, 45, 6}, {362, 15, 5}, {341, -4, 4}});
    river({{403, 65, 7}, {366, 76, 10}, {330, 59, 11}, {296, 52, 7}, {271, 20, 8}, {250, -5, 4}});
    river({{351, 30, 13},
           {316, 29, 12},
           {287, 16, 8},
           {256, 36, 12},
           {219, 30, 9},
           {181, 54, 9},
           {151, 51, 6},
           {125, 69, 4},
           {66, 68, 2}});
    river({{317, 28, 4}, {289, 4, 4}, {288, -13, 3}, {272, -27, 5}, {222, -37, 2}, {195, -29, 3}});
    river({{372, 65, 7},
           {348, 88, 10},
           {309, 100, 8},
           {281, 134, 7},
           {242, 136, 5},
           {203, 165, 5},
           {134, 164, 4}});
    river({{331, 58, 6}, {302, 85, 8}, {268, 86, 5}, {232, 71, 7}, {185, 81, 6}, {158, 102, 4}, {88, 117, 3}});
    river({{288, 76, 3}, {255, 107, 4}, {224, 109, 6}, {195, 131, 5}, {139, 126, 3}, {65, 156, 2}});
    river({{303, 104, 3}, {286, 161, 4}, {230, 195, 4}, {184, 198, 2}, {125, 233, 1}});
    river({{386, 68, 6},
           {384, 99, 6},
           {359, 123, 5},
           {354, 151, 6},
           {327, 195, 4},
           {273, 218, 4},
           {215, 266, 2}});
    river({{408, 70, 3}, {393, 128, 4}, {353, 145, 2}, {321, 146, 3}, {292, 182, 2}, {260, 198, 2}});
    river({{358, 32, 11},
           {369, -20, 10},
           {351, -47, 11},
           {332, -86, 10},
           {305, -92, 10},
           {278, -123, 7},
           {247, -136, 6},
           {217, -178, 5},
           {132, -193, 3}});
    river({{334, -7, 10},
           {312, -44, 9},
           {266, -68, 11},
           {239, -96, 10},
           {191, -92, 8},
           {168, -110, 5},
           {137, -105, 4},
           {87, -124, 3}});
    river({{340, -65, 6},
           {299, -75, 5},
           {265, -68, 3},
           {221, -63, 5},
           {188, -76, 5},
           {145, -79, 5},
           {64, -61, 2}});
    river({{272, -71, 5}, {254, -116, 5}, {234, -134, 3}, {184, -141, 5}, {163, -164, 4}, {105, -162, 2}});
    river({{364, -18, 6},
           {382, -64, 6},
           {354, -110, 6},
           {312, -129, 7},
           {304, -164, 6},
           {267, -180, 4},
           {253, -219, 5},
           {179, -241, 2}});
    river(
        {{469, 82, 6}, {421, 55, 8}, {419, 1, 6}, {387, -17, 5}, {384, -43, 3}, {364, -69, 5}, {344, -82, 5}});
    river({{438, 62, 3},
           {447, 13, 4},
           {420, -29, 2},
           {432, -77, 4},
           {409, -97, 3},
           {384, -165, 3},
           {330, -202, 2},
           {325, -253, 3},
           {269, -288, 1}});
    // Flood channels leave the trunk, bifurcate and rejoin in the shallows.
    Rng r{9172};
    for (int i = 0; i < 55; ++i) {
        float y = (r.f() - .5f) * 450, x = 172 + sq(y / 22) + r.f() * 146;
        float q = y * .0036f + dust(r) * .61f;
        float w = .41 + 2.02 * sq(r.f());
        Path path{{x, y, .02f}};
        for (int j = 1; j < 10; j++) {
            float d = 8 + r.f() * 14;
            q = .78f * q + dust(r) * .65 + y * .0016;
            x -= d * cosf(q);
            y += d * sinf(q);
            path.v.push_back({x, y, w * sm(0, 3, j) * sm(9, 6, j)});
        }
        river(path);
    }
}
// Scatter and discrete light packets travel on the three new routes.
void transmit(int index, float a, float b, float y, float end, float bow, float power) {
    Rng r{hsh(757 + index)};
    auto path = [&](float t, float offset) {
        return frame(mixf(a, b, t), mixf(y, end, sm(0, 1, t)) +
                                        sinf(PI * t) * (bow + offset + 2.8f * sinf(6.28f * t + index)));
    };
    for (int j = -4; j <= 4; ++j) {
        float f = j ? 1.15f * j * (.75 + .26 * abs(j)) : 0;
        V3 pre = path(0, f);
        float w = j ? .09 + .12 * r.f() : .54;
        for (int i = 1; i <= 320; i++) {
            float t = i / 320.f;
            V3 p = path(t, f);
            float k = power * (.3f + .7f * sinf(t * PI)) * (j == 0 ? 4.7f : .62f + sq(r.f()));
            V3 c = mix(mix(surf, hot, sm(.2, .8, t)), j % 3 == 0 ? gold : FG, .76f);
            silk(pre, p, w, c * k);
            if (!j) {
                silk(pre, p, 2.8f, c * (.079f * k));
                silk(pre, p, 9.f, c * (.016f * k));
            }
            pre = p;
        }
    }
    for (int i = 0; i < 87; ++i) {
        float t = r.f(), offset = dust(r) * (1.35f + 12.f * sq(r.f()));
        V3 p = path(t, offset), c = mix(gold, FG, r.f());
        float w = .18f + .42f * sq(r.f());
        gem(p, w, c * (power * 4.5), .34);
        silk(path(t * .993f, offset), p, w * .69f, c * (power * 1.4));
    }
    for (float t : {0.f, 1.f}) {
        V3 p = path(t, 0), c = mix(t ? hot : surf, gold, .28f);
        gem(p, 2.14f, c * (5.5 * power), 1);
        dotlight(p, 18, c * (.55 * power));
        for (int j = 0; j < 131; ++j) {
            float f = .18 + r.f() * .45;
            gem(p + pt(dust(r), dust(r)) * (r.f() * 18), f, mix(c, FG, r.f()) * (power * r.f() * 4));
        }
    }
}

struct Land {
    float d, sea, mountains, marsh;
};
Land profile(float x, float y) {
    // Displace the catchment first by meanders and then by eroded edges.
    float fx = x * .046, fy = y * .046;
    float e = fbm2(fx, fy, 6) - .5f, f = fbm2(fy, -fx, 6) - .5f;
    float u = x + e * 17.f + 24 * (fbm2(x * .018, y * .018, 4) - .49);
    float v = y + f * 18.f + 26 * (fbm2(y * .018, -x * .018, 5) - .49);
    float b = channel(u, v);
    float tide = fbm2(u * .028, v * .034, 5);
    float sea = u - sq(v * .048f) - 96 - (tide - .54f) * 111 - 19 * sinf(v * .042);
    float d = fminf(36.f, b) + 3.5f * e + 1.1f * f;
    float mountains = sm(1, 22, d + .039f * (x - 239)) * sm(1, 74, sea);
    return {d, sea, mountains, tide};
}
// Ridged rock, increasingly steep towards the edges of the valley.
float relief(float x, float y) {
    float a = .56f, z = 0;
    x *= .027f;
    y *= .021f;
    for (int i = 0; i < 7; ++i) {
        float n = 1.f - fabsf(n2(x, y) * 2 - 1);
        z += sq(n) * a;
        a *= .51f;
        float u = 1.65f * x + 1.2f * y, v = -1.2f * x + 1.65f * y;
        x = u + 11.3f;
        y = v + 8.7f;
    }
    return z;
}
// Tiny freighters give a scale to the black water between the two fans.
void shipping(float x, float y, float dx, float dy, float size) {
    V3 base = frame(x, y), f = norm(frame(x + dx, y + dy) - base) * size;
    V3 side = pt(-f.y, f.x);
    Rng r{hsh(614 + int(y))};
    for (float k : {-1.f, 1.f}) {
        V3 p = base + side * (.58f * k);
        for (int i = 1; i < 104; ++i) {
            float t = i / 104.f;
            V3 q = base - f * (t * 25) + side * (k * (.58f + 5.1f * t) + t * .66f * dust(r));
            silk(p, q, (.14f + .55f * t) * size, surf * ((.14f + r.f() * .44f) * sq(1.f - t)));
            p = q;
        }
    }
    silk(base + f * 2, base - f * 2, .73f * size, haze * .18f);
    for (int j = -3; j <= 3; ++j)
        for (float k : {-1.f, 1.f})
            gem(base + f * (.56f * j) + side * (k * .44f), size * .125f, j == -3 ? hot * 3 : gold * 1.37);
    gem(base + f * 1.83f, size * .31f, FG * 3, .6f);
    gem(base - f * 1.42f, size * .28f, cold * 1.8f);
}
V3 survey(float px, float py) {
    float a = (px - 473) * cosf(angle) - (py - 263) * sinf(angle);
    float x = fabsf(a), y = (py - 263) * cosf(angle) + (px - 473) * sinf(angle);
    Land p = profile(x, y);
    float tint = sm(-82, 82, a);
    V3 c = mix(cold, hot, tint), foam = mix(surf, gold, tint);
    float detail = fbm2(x * .94f, y * .74f, 4);
    float bank = p.d + (detail - .5f) * 2;
    float sea = p.sea + (detail - .5f) * 2.7;
    float depth = fminf(bank, sea);
    float shelf = sm(22, -1, depth), wet = sm(.14, -.03f, depth);
    float r = fbm2(x * .058f, y * .073f, 5), rip = fbm2(px * .23f + r, py * 1.97f, 3);
    float flow = sm(-40, 11, sea) * sm(22, -3, bank);
    float billow = fbm2(x * .025f + 1.9f * r, y * .029f + 2.1f * p.marsh, 6);
    float rough = mixf(detail, rip, wet);
    // Blue twilight on the high ridges and bounced light in the tidal flats.
    float h = relief(x, y);
    float slope = h - relief(x + .24f, y - .18f);
    float sun = sat(.12f + 6.7f * slope);
    float light = .033f + (sun * sun * .72f + .099f * h) * p.mountains;
    V3 land = haze * ((.5f + r) * (.18f + .88f * rough) * light);
    land += c * ((.02f * h + .035f * sq(shelf)) * (.32f + detail) * (.19f + 1.76f * sun));
    float terraces = sq(sm(.37, .89, h + .38f * (detail - .42f)));
    land += mix(haze, c, .34f) *
            ((.017f + .34f * sq(sun) + .048f * terraces) * (.52f + .89f * terraces) * sm(.45f, 3.5f, depth));
    float shadow = sm(.23, .7, billow);
    V3 water = mix(haze, indigo, sm(150, 25, x)) * (.046f * (.73f + .45f * rip + .35f * r));
    // Fold sediment into the flow along the contour of the channel.
    float u = x * .036f, v = y * .049f;
    float turb = bank * .034f + .78f * p.marsh;
    float streaks = 0, amp = 1;
    for (int i = 0; i < 6; i++) {
        v += .63f * sinf(1.75f * u + 2.4f * turb);
        u += .64f * cosf(2.08f * v - 3 * turb);
        float eddy = n2(u, v) - .5f;
        turb += eddy * (.32f * amp);
        streaks += amp * eddy;
        v = 1.56f * v - 1.68f;
        u = 1.58f * u + 11.47f;
        amp *= .72f;
    }
    float shoal = sat(.54f + streaks * 1.14f - .39f * p.marsh + .48f * billow);
    float lace = sq(sm(.25f, .94f, cosf(32.f * turb + .42f * rough)));
    float current = (.12f + 1.21f * sq(shoal) + .29f * lace) * (.23f + .81f * rough + .44f * shadow);
    float shallows = sm(-19, -.6f, bank + 11 * streaks);
    float glitter = 2.6f * sq(sm(.52, .85, rip)) * sq(shoal);
    float track = gauss((a + 38 - 62 * (r - .45)) / 97.f) * sm(50, 223, fabsf(y));
    water += mix(haze, foam, .32f) * (track * (.049f + .28f * sq(sm(.51f, .83f, rip))));
    water += c * (.054f * flow * (.52f + .82f * billow + .46f * rough));
    water += mix(c, foam, .79f * sq(shoal)) *
             (flow * (current + glitter) * (.16f + .79f * shallows) * sm(-43, 15, sea));
    float fringe = gauss((depth + .97f) / (.27f + 2.25f * billow));
    water += foam * (flow * ((.78f * fringe + .18f * sq(shadow)) * (.12f + 2.1f * sq(rip)) + .18f * lace));
    // The lip of each bank catches light above a narrow band of shadow.
    float lip = gauss((depth - .55f - detail) / (.41f + .9f * h));
    land += mix(foam, haze, .67f) * (lip * (.013f + .31f * flow) * (.18f + 2.19f * sun));
    water *= 1.f - .82f * gauss((depth + .11f) / (.23f + .46f * billow));
    V3 colour = mix(land, water, wet);
    colour += foam * (gauss(depth / .23f) * (.03f + .34f * flow) * (.27f + 1.36f * detail));
    // Scattered clusters of habitation. Streets follow a survey grid
    // which changes bearing and pitch from settlement to settlement.
    if (depth > .52f && depth < 42) {
        float blocks = fbm2(.034f * x, .043f * y, 4);
        float city = sm(.575, .74, blocks) * sm(33, 8, depth) * sm(.65, 2.2, depth);
        float direction = .36f, tx = x + .94f * r + 2.74f * p.marsh, ty = y + 1.47f * r - 2.43f * p.marsh;
        float u = (tx * cosf(direction) + ty * sinf(direction)) / 1.15f;
        float v = (ty * cosf(direction) - tx * sinf(direction)) / .73f;
        float k = h2(floorf(u), floorf(v));
        float district = h2(floorf(u / 4), floorf(v / 6));
        float lamps = gauss((fr(u) - .5f) / .234f) * gauss((fr(v) - .5f) / .302f);
        float street = gauss((fr(u / 4) - .5f) * 27) + gauss((fr(v / 6) - .5f) * 25);
        colour += mix(gold, FG, .39f * district) *
                  (city * (.046f + street * .61f + (k + .51f * district > .98f ? 7.1f * sq(k) * lamps : 0)));
        colour += gold * (city * 1.1f * gauss((p.d - 2.63f) / .22f));
    }
    colour += c * (flow * .014f);
    colour += read(px, py);
    // High filaments of cloud pass over both banks.
    v = py + .49f * px;
    float fog = fbm2(px * .011f, v * .024f, 6);
    float veil = fbm2(px * .024f + fog * 2, v * .059f + fog * 3.5f, 7);
    float cov = sm(.478, .77, .48 * fog + .52 * veil) * sm(.2, .88, x / 501 + sq(y / 282));
    return mix(colour, mix(haze, foam, .17f) * (.13f + .63f * sq(veil)), cov);
}
} // namespace delta

static void build_scene() {
    using namespace delta;
    cam = {{}, -Z, X, UP, 1};
    FOG_S = 0;
    VIGN = .38;
    TOP_CALM = .66;
    FIREFLY = 18;
    DENOISE = 0;
    BLOOM = 1.66;
    drain();
    scale = 5;
    plate = {960 * scale, 540 * scale, {}};
    plate.p.resize(plate.w * plate.h);
    shipping(-19, 124, .33f, -1, 1.35f);
    shipping(-41, 173, .34f, -1, .97f);
    shipping(-57, 201, .39f, -1, .72f);
    shipping(28, -153, -.04f, 1, .77f);
    shipping(34, -188, -.09f, 1, .51f);
    transmit(0, -128, 145, -48, -79, -21, 1.53f);
    transmit(1, -143, 121, 51, -45, -11, .78f);
    transmit(2, -157, 157, 102, 55, 29, .52f);
}
static V3 sky(V3 d) { return delta::survey(480 - 540 * d.x / d.z, 270 + 540 * d.y / d.z); }
