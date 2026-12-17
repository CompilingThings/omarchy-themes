// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/light.h"

// The emergency outlets, seen from the lower gantry. Units along the
// wall, vertically and downstream have independent vanishing points.
namespace spillway {
struct P {
    float x, y;
    P operator+(P b) const { return {x + b.x, y + b.y}; }
    P operator-(P b) const { return {x - b.x, y - b.y}; }
    P operator*(float s) const { return {x * s, y * s}; }
};
static float dot(P a, P b) { return a.x * b.x + a.y * b.y; }
static float det(P a, P b) { return a.x * b.y - a.y * b.x; }
static float length(P a) { return sqrtf(dot(a, a)); }
static P perp(P a) { return {-a.y, a.x}; }
constexpr P C{525, 355}, X{-310, 613}, Y{480, -515}, Z{970, 613};
constexpr float dx = 840, dy = 977, dz = 770, span = 188;
static constexpr float lip = 23;
static P project(float x, float y, float z) {
    return (C - X * (x / dx) - Y * (y / dy) - Z * (z / dz)) * (1 / (1 - x / dx - y / dy - z / dz));
}
struct Ray {
    P origin, slope;
    explicit Ray(P p) {
        P a = p - X, b = p - Y;
        // Past the vanishing line the ray sees only sky. Stop at
        // the far edge so no sample divides by a grazing angle.
        float d = 1 / fmaxf(16000.f, det(a, b));
        auto solve = [&](P q) { return P{dx * det(q, b) * d, dy * det(a, q) * d}; };
        origin = solve(p - C);
        slope = solve((Z - p) * (1 / dz));
    }
    P at(float z) const { return origin + slope * z; }
};

static const V3 turquoise = unit(CYAN * CYAN * BRIGHT_CYAN * BRIGHT_CYAN * BRIGHT_CYAN);
static const V3 dusk = unit(MAGENTA * MAGENTA * BLUE);
static const V3 warning = unit(RED * RED * MAGENTA);
static const V3 sun = unit(YELLOW * YELLOW * YELLOW);
static float line(float x, float w) { return gauss(x / w); }
static float noise(float x, float y, int n = 5) { return fbm2(x, y, n) - .5f; }
static float cycle(float x, float w) { return (fr(x / w + .5f) - .5f) * w; }
static bool near(float x, float w) { return fabsf(x) < w; }
static float bevel(float x, float y) {
    x = fabsf(x);
    y = fabsf(y);
    return fmaxf(fmaxf(x, y), (x + y) * .577f);
}

static V3 night(P p) {
    float x = p.x, y = p.y;
    float m = noise(x * .007f + y * .012f, y * .025f, 7);
    float clouds = sm(-.17f, .16f, m + .26f * noise(x * .027f + m, y * .084f, 7));
    V3 c = abyss * .014f + steel * (.011f + .041f * sm(-12, 170, y));
    c += dusk * (clouds * sm(-20, 195, y) * .12f);
    float u = x * .13f, v = y * .13f;
    int i = floorf(u), j = floorf(v);
    if (h2(i, j) > .63f) {
        float a = fr(u) - .17f - .66f * h3(i, j, 25), b = fr(v) - .17f - .66f * h3(i, j, 18);
        c += BRIGHT_FOREGROUND *
             (expf(-1100 * (a * a + b * b)) * (.21f + 3.1f * sq(h3(i, j, 54))) * (1 - .73f * clouds));
    }
    return c;
}

// Formwork lines, hole pairs and mineral streaks in the concrete.
static float concrete(float x, float y) {
    float u = x / 14, v = y / 7;
    float panel = h2(floorf(u), floorf(v));
    float large = noise(.15f * x, .014f * y, 6);
    float wash = noise(.81f * x + large, .018f * y, 4);
    float grain = noise(1.3f * x, 1.8f * y, 4);
    float s = .8f + .4f * panel + .74f * large + .42f * wash + .53f * grain;
    float r = fminf(center(u) * 14, center(v) * 7);
    if (r < .23f) s *= r < .135f ? .36f : 1.45f;
    if (sq(center(u * 3) * 4.67f - 1.18f) + sq(center(v) * 7 - 1.9f) < .025f) s *= .36f;
    return fmaxf(.15f, s);
}
static V3 glazing(float x, float y, int seed) {
    float u = x * .66f, v = y * .59f, a = h3(floorf(u), floorf(v), seed);
    if (center(u) > .403f || center(v) > .35f) return soot * .02f;
    if (a < .31f) return steel * (.024f + .09f * a);
    return (a < .38f ? ice : gold) * (.16f + 2.4f * sq(a)) * (.62f + .83f * fr(v));
}
static V3 wall(P p, P at) {
    float x = at.x, y = at.y;
    float rel = y + 208;
    float u = cycle(x, 47), a = fabsf(u), h = h1(657 + int(roundf(x / 47)));
    float e = cycle(x + 23.5f, 47), f = fabsf(e);
    float behind = line(fmaxf(0, fabsf(x) - 226) / 59, 1) * line(y, 158);
    float air = sm(180, -510, x);
    if (rel < 0) {
        V3 c = night(p);
        if (rel > -3 && (near(rel + 2.9f, .17f) || near(rel + 1.4f, .09f) || center(x / 3) < .048f))
            c = steel * .027f;
        if ((a < 6 && rel > -6) || (a < 4.6f && rel > -9)) {
            c = steel * (.014f + .036f * fr(u * .57f));
            if (a < 3.8f && rel < -6.2f && rel > -8.1f) c = glazing(x, y, 23);
        }
        if (near(u, .29f) && rel > -16) c = soot * .01f;
        if (near(u, .55f) && near(rel + 16, .9f)) c = signal * 5;
        c += signal * (line(u, 2.2f) * line(rel + 16, 2.6f) * .6f);
        return c;
    }
    float stone = concrete(x, y);
    float bounce = .023f + .32f * behind;
    V3 c = steel * (.047f + .02f * h) + ice * (.058f * behind);
    float joint = f - (3 + 4 * sm(-150, 245, y));
    if (joint < 0) {
        c = steel * (.016f + .036f * h);
        if (joint > -.77f) c += ice * (e < 0 ? bounce : .025f);
        if (joint > -.19f) c += frost * .081f;
        if (f < 1.45f) {
            c = soot * .014f;
            if (f < .71f) c += steel * (.156f * sq(fr(e * 1.6f)));
            if (h > .47f && f < .21f && rel < 100 + 142 * h) c += brass * .52f;
        }
    } else {
        c *= .14f + .86f * sm(0, 8, joint);
        if (joint < 4 && e > 0) c += ice * (bounce * .39f);
        if (rel > 49 && rel < 327) {
            if (a > 12 && a < 16) c *= .37f;
            if (near(a - 15, .21f)) c += steel * .14f;
            if (a < 9 && h < .56f) {
                c *= .51f;
                if (near(a - 6.3f, .8f)) c += steel * (.12f * sq(fr(a * .61f)));
            }
            if (a > 9 && a < 11 && fr(y * .66f) > .6f && h > .34f) c += steel * .16f;
        }
    }
    c *= stone;
    if (rel < 35) {
        c = soot * .019f;
        if (rel < 2) c = steel * .16f;
        if (rel < .43f) c += frost * .41f;
        if (near(rel - 4.6f, 1.6f)) c = steel * (.09f * stone);
        if (near(rel - 6.21f, .29f)) c = gold * .87f;
        if (near(rel - 11, 2.4f) && center(x * 8 / 47) < .409f && f > 1.5f)
            c = (h > .83f ? signal : gold) * (1.4f + .92f * sm(13, 9, rel));
        if (near(rel - 14.3f, .57f) || near(rel - 26.3f, .38f)) c = steel * .24f;
        if (near(rel - 20, 3.1f) && a < 18) c = glazing(x, y, 738);
        if (near(rel - 31, 2.93f)) c = steel * (.04f + .063f * fr(x * .77f));
    }
    float lamp = a - 8.2f, v = rel - 36;
    c +=
        brass * (line(lamp, 1.6f + fabsf(v) * .28f) * line(v, 29) * (.15f + .29f * h) * sm(-2, 3, v) * stone);
    if (near(lamp, 1.44f) && near(v, .6f)) c = gold * 5;
    return c + steel * (air * .034f);
}

// Giant pair of vertical hoists to either side. The lower galleries
// emerge from the shadow of the gate machinery.
static V3 hoist(V3 c, const Ray &ray) {
    P p = ray.at(22);
    float x = p.x, y = p.y;
    float b = fabsf(x) - 306;
    float w = 17 + sm(-155, 195, y) * 16;
    if (y < -194 || fabsf(b) > w + 4) return c;
    float e = w - fabsf(b), stone = concrete(x, y);
    float light = line(y, 135) * sm(8, -13, b);
    c = steel * (stone * (.057f + .16f * light));
    if (e < 3) c = steel * (e < 0 ? .014f : .19f) + ice * (light * .19f);
    if (e < -1.8f) c = ice * (b < 0 ? .38f : .12f);
    if (e < -.85f && e > -1.44f) c = ice * 1.7f;
    if (y < -169) {
        c = steel * (.13f * stone);
        if (near(y + 180, 5)) c = glazing(x, y, 609);
        if (near(y + 171, 1.48f)) c = brass * 1.58f;
        if (fabsf(b) > 13 || center(b * .22f) < .071f) c *= .17f;
        return c;
    }
    if (fabsf(b) < 9) {
        c = soot * .013f;
        if (fabsf(b) > 7) c += steel * (.18f * stone);
        if (fabsf(b) < 5.7f) c += steel * (.043f + .37f * sq(fr(b * .46f)));
        if (fabsf(b) < 3.7f && y < -43 && fr(y * .18f) > .26f) c = gold * (.54f + 2.15f * sm(-42, -139, y));
        if (near(fabsf(b) - 5.4f, .26f)) c = gold * .92f;
    }
    if (e > 3 && fabsf(b) > 10) {
        float u = e - 8;
        if (fabsf(u) < 3.9f) c = soot * .024f + ice * ((.19f + .28f * light) * sq(fr(u * .46f)));
        if (near(u - 4, .26f)) c = brass * .65f;
    }
    if (near(y + 151, 5) || near(y - 35, 5)) {
        c = steel * (fr(y * .124f) * .17f);
        if (fr(x * .5f) > .39f && y < -150) c = gold;
    }
    return c;
}

// Expansion bays, control rooms and the running gallery between the
// splayed supports below the sluices. Pools of orange light lead along
// the walk into the blue haze.
static V3 gallery(V3 c, const Ray &r) {
    V3 behind = c;
    P p = r.at(11);
    float x = p.x, y = p.y;
    if (y < 57) return c;
    float u = cycle(x, 47), a = fabsf(u), b = fabsf(cycle(x + 94, 188));
    float v = y - 134;
    float h = h1(671 + int(roundf(x / 47))), stone = concrete(x, y);
    float baffle = b - (11 + 5 * sm(71, 206, y));
    float under = sm(62, 117, y);
    if (baffle < 0) {
        c = steel * ((.027f + .055f * sm(87, 181, y)) * stone);
        if (baffle > -3.2f) c += ice * (.28f * fr(-baffle * .33f));
        if (baffle > -.17f) c += frost * .23f;
        if (near(b - 4.6f, .26f)) c += gold * .7f;
        if (b < 3.8f) c = soot * .02f + steel * (.17f * sq(fr(b * .42f)));
        if (b < 1.7f && y > 86 && fr(y * .224f) > .32f) c += brass * (.23f + .83f * under);
        if (near(b - 6, .85f)) c += steel * (.13f * sm(.43f, .66f, fr(y * .71f)));
    } else {
        c *= .29f + .71f * sm(0, 9, baffle);
        float panel = a - 16;
        if (panel < 0) {
            c *= .56f;
            if (panel > -.52f) c += steel * .14f;
            if (near(a - 14.2f, .2f)) c += ice * .43f;
            if (near(a - 12, 1.3f)) c += steel * (.28f * sq(fr(a * 1.08f)));
        }
        if (y < 100) {
            c = steel * (.034f * stone);
            if (y < 86) c *= .2f + .58f * fr(y * .44f);
            if (y >= 86 && y < 87) c += steel * .22f;
            if (y >= 87 && y < 93 && a < 18) {
                c = glazing(x, y, 89);
                if (center(x / 6) < .056f) c *= .048f;
            }
            if (near(y - 96, .61f) && a < 17) c += brass * .93f;
        }
        if (near(y - 101, .91f)) c = steel * .19f;
        if (y > 101 && y < 105) c *= .21f;
        if (y > 104 && y < 116 && a < 7 && h > .49f) {
            c = soot * .018f + steel * (.16f * sq(fr(y * .68f)));
            if (a > 6.4f || a < .29f) c = steel * .11f;
        }
        if (a > 12 && a < 13.35f && y < 133 && y > 107) {
            c = steel * (.26f * sq(fr((a - 12) * .724f)));
            if (fr(y * .225f) > .87f) c += steel * .13f;
        }
        if (a > 16 && a < 17.77f && y > 100 && y < 134) {
            c = soot * .021f;
            if (near(a - 16.21f, .19f)) c += ice * .36f;
            if (fr(y * .73f) > .64f) c += steel * .21f;
        }
        if (near(y - 130.14f, .18f) && a < 12) c += brass * .19f;
        float l = a - 9;
        float d = y - 109;
        float spread = 1.27f + .33f * fabsf(d);
        float pool = line(l, spread) * line(d, 24) * sm(-2, 3, d);
        c += brass * (pool * stone * (.29f + .43f * h));
        if (near(l, 1.94f) && near(d + .21f, 1.46f)) {
            c = steel * (.013f + .048f * stone);
            if (d < -.98f) c += steel * .18f;
            if (d > .18f) c += brass * .24f;
            if (near(l, 1.46f) && near(d, .58f)) c = gold * (5.92f * line(l, 2.2f));
            if (near(d, .72f)) c += brass * .69f;
        }
        c += brass * (.29f * line(l, 2.33f) * line(d, 1.87f));
    }
    c *= .36f + .64f * under;
    if (v > 0) {
        if (v < 10) c *= .17f;
        if (v < 4.2f) c = steel * (.16f * stone);
        if (v < 1.15f) c = soot * .016f;
        if (near(v - 1.74f, .22f)) c += ice * .67f;
        if (near(v - 3.7f, .16f)) c += gold * .61f;
        if (v > 4 && v < 9.8f && a < 2.4f) c = steel * (.09f * stone);
        if (v < 10) {
            if (near(u, 2.46f) && v > .62f) {
                c = steel * (.076f * stone);
                if (a > 1.82f) c *= .31f;
                if (near(v - 1.8f, .22f) || near(v - 6, .21f)) c += steel * .21f;
            }
            if (v > 4) {
                if (near(v - 4.34f, .22f)) c += steel * .13f;
                if (near(a - 12, 1.52f) && v < 7.33f) c = steel * .06f;
                if (near(v - 6.44f, .61f) && near(a - 12, 1)) c = gold * (2.4f + h);
                c += brass * (.15f * line(a - 12, 3) * line(v - 6.44f, 2));
            }
        }
        if (v > 12 && v < 15) c *= .28f;
        if (v > 15 && v < 42 && baffle > 0) {
            c *= .42f;
            if (v < 15.57f || v > 41.2f) c += steel * .22f;
            if (a < 16 && v > 20 && v < 31) {
                c = glazing(x * .94f, y, 256) * (.27f + .63f * h);
                if (near(a - 8, 4) && h > .63f) c = steel * (.2f * sq(fr(v * .68f)));
                c *= .31f + .69f * sm(20, 22, v) * sm(16, 14, a);
                if (center(x / 6.7f) < .072f || fr(y * .192f) < .15f) c = steel * .09f;
            }
            if (a < 17 && near(v - 19, .48f)) c = steel * (.21f * stone);
            if (a < 17 && near(v - 32, .81f)) {
                c = steel * (.189f * stone);
                if (v > 32) c *= .21f;
            }
            if (near(a - 16.64f, .32f) && v > 19 && v < 35) c += steel * .18f;
            if (a < 18 && near(v - 36, .36f)) c = brass * .96f;
            if (a < 13 && v > 36.55f && v < 40) c = steel * (.13f * sq(fr(x * 1.44f)));
        }
        if (v > 42) c *= .34f + .37f * sm(43, 72, v);
    } else if (v > -3.54f) {
        if (center(x / 3.91f) < .039f || v < -3.21f || near(v + 1.7f, .13f)) c = steel * .013f;
    }
    return mix(behind, c, sm(57, 76, y));
}

// Accumulated arclength round a chamfered square. Index 56 pairs of
// wear plates and lamps continuously through the four corners.
static float station(float x, float y, float d) {
    constexpr float halfEdge = 1 / .577f - 1;
    constexpr float corner = 1.414214f * (1 - halfEdge);
    constexpr float quadrant = 2 * halfEdge + corner;
    float a = fabsf(x) / d, b = fabsf(y) / d;
    float u = b <= halfEdge ? b : a <= halfEdge ? quadrant - a : halfEdge + 1.414214f * (b - halfEdge);
    if (x < 0) u = 2 * quadrant - u;
    return (y < 0 ? 4 * quadrant - u : u) * (112 / quadrant);
}

// The shutter retracts into a deep, ribbed head box. Several courses
// of chamfered steel frame the opening and catch its light.
static V3 hatch(V3 c, const Ray &r, int gate) {
    float gx = gate * span;
    P p = r.at(lip);
    float x = p.x - gx, y = p.y, a = fabsf(x), b = fabsf(y), d = bevel(x, y);
    if (a > 135 || b > 168) return c;
    float grain = .59f + .82f * noise(x * .16f + gate * 31, y * .067f) + .36f * n2(x, y);
    c *= .22f + .78f * sm(67, 99, bevel(x - 9, y - 7));
    c += ice * (line(d - 65, 37) * (.047f + .057f * grain)) * sm(135, 110, d);
    if (a < 81 && y < -42 && y > -149) {
        float t = -y - 42;
        c = steel * (.138f * grain);
        if (t < 64) c = soot * .017f + ice * (.23f * sq(fr(y * .28f)) * sm(66, 14, t));
        if (a > 50) {
            c = steel * (.083f * concrete(p.x, y));
            if (near(a - 64, 9)) c = steel * .022f;
            if (near(a - 65, 5.5f)) c += ice * (.21f * sq(fr(a * .315f)));
            if (near(a - 71, .48f)) c = gold * .74f;
            if (near(a - 53, 1.5f)) c += steel * .24f;
        }
        if (t > 64 && t < 86) {
            c = steel * (.07f * grain);
            if (near(t - 67, 1.1f) || near(t - 84, .7f)) c = steel * .31f;
            if (near(t - 76, 4.5f) && a < 76) c = glazing(p.x, y, 53 + gate);
            if (center(x / 11) < .065f) c = soot * .026f;
        }
        if (t > 86) {
            c = steel * (.089f * grain);
            if (near(t - 88, .46f)) c = brass;
            if (near(t - 93, 2.1f) && a < 78 && center(x / 9) < .402f) c = brass * 1.72f;
            if (t > 98) c *= .2f + .53f * fr(p.x * .46f);
        }
    }
    P q = r.at(6);
    float body = bevel(q.x - gx, q.y);
    if (body < 80 || d < 77) {
        c = steel * (.052f * concrete(q.x, q.y));
        float u = a > b ? y : x;
        float l = fabsf(u) - 36;
        if (near(l, 14) && d > 72) {
            c *= .22f;
            if (fr(u * .83f) > .46f) c += steel * .132f;
            if (near(l, 8.1f) && near(body - 76, 1.97f)) {
                c = steel * (.024f + .058f * grain);
                if (near(l, 7.41f) && near(body - 76, 1.17f) && center(l * .33f) < .44f)
                    c = gold * (1.72f + 1.34f * line(body - 76, .56f));
            }
            c += brass * (.16f * line(l, 9.1f) * line(body - 76, 3));
        }
        if (body > 77) c *= .48f;
        if (d > 71) c += ice * (.055f * grain);
    }
    if (d < 73) {
        float u = station(x, y, fmaxf(1, d));
        float k = h2(floorf(u / 8 + .5f), gate);
        float spot = .16f + .54f * sm(-41, 54, y) + .29f * sm(49, 17, x);
        float lamp = line(d - 41, 20);
        c = (steel * .073f + ice * (.39f * lamp)) * grain;
        if (d > 69) c = steel * (.21f * grain) * (1.2f - .74f * sm(69, 71, d));
        if (d > 66 && d < 69) {
            c += ice * (spot * .16f * grain);
            if (center(u / 16) < .049f) c *= .23f;
            if (sq(d - 67.76f) + sq(cycle(u, 4)) < .17f) c = steel * .39f;
        }
        if (d > 71) c *= .27f;
        if (d < 66 && d > 59) {
            c = soot * .017f;
            if (fr(u / 2) > .42f) c += steel * (.047f + .17f * grain * fr(u * .5f));
            if (k > .21f) c += brass * (.23f * line(d - 62, 2.33f));
            if (near(d - 62, 1.17f) && center(u / 8) < .405f && k > .21f)
                c = gold * (1.23f + 2.64f * k) * (.8f + .61f * sm(61, 63, d)) *
                    (.78f + .33f * line(cycle(u, 8), 2.4f));
        }
        if (near(d - 66, .45f) || near(d - 56, .34f)) c += frost * ((.31f + .53f * spot) * grain);
        if (near(d - 58, .68f)) {
            c *= .21f;
            if (fr((u - .64f * d) * .25f) < .46f && center(u / 112) < .21f) c += brass * .47f;
        }
        if (d < 57 && d > 47) {
            c *= .39f + .74f * k;
            if (near(d - 55.2f, .18f)) c += ice * .36f;
            if (center(u / 8) < .029f) c *= .12f;
            if (center(u / 8) > .477f && near(d - 52, 2.21f)) c += ice * .47f;
            float bolt = sq(d - 52) + sq(center(u / 8) * 8 - 1.93f);
            if (bolt < .76f) c = steel * (.037f + .58f * sm(52.49f, 51.37f, d) * line(bolt, .52f));
            c += ice * (.32f * spot * line(d - 49, 3) * grain);
            if (near(d - 48, .84f)) c += ice * .49f;
        }
        if (d < 47) {
            c = lapis * (.56f * grain);
            if (d > 46) c = soot * .04f;
            if (near(d - 44.6f, .59f)) c = turquoise * (1.01f + .81f * spot + .39f * grain);
            if (near(d - 45.5f, .22f) && center(u / 4) > .18f) c = ice * .72f;
            if (d < 43) {
                c = ice * (.39f + .44f * grain + .47f * sq(fr(d * .59f)));
                c += frost * (.77f * sm(42, 35, d));
            }
        }
    }
    return c;
}

// Advect fine threads and lights along three ballistic spines. Inverting
// the perspective gives depth from distance along the image of the jet.
// The underside spreads as it loses the confines of the gate.
struct Jet {
    P base, dir, across;
    float dist, radius;
    int id;
    void init(int gate) {
        id = gate;
        base = project(gate * span, 0, lip);
        dist = length(base - Z);
        dir = (base - Z) * (1 / dist);
        across = perp(dir);
        P x = project(gate * span + 1, 0, lip) - base;
        P y = project(gate * span, 1, lip) - base;
        radius = 40 * sqrtf(sq(dot(x, across)) + sq(dot(y, across)));
    }
    float fall(float t) const { return 68 * sq(fmaxf(0, t)) / (1 + fmaxf(0, t)); }
    float width(float t) const { return radius * (1 + t) * (1 + .18f * t); }
    P point(float t, float v) const {
        return base + dir * (dist * t) + P{0, fall(t)} + across * (v * width(t));
    }
    V3 paint(P p, const Ray &ray, V3 c) const {
        P q = p - base;
        float along = dot(q, dir);
        if (along < -122) return c;
        float t = along / dist, g = fall(t);
        t = (along - dir.y * g) / dist;
        float w = width(t);
        float off = dot(q - P{0, fall(t)}, across);
        float v = off / w;
        if (fabsf(v) > 2.55f) return c;
        float depth = t / (1 + t);
        float z = depth * 560, r = sm(-.16f, .56f, depth);
        P face = ray.at(lip);
        float mouth = bevel(face.x - id * span, face.y);
        float start = fminf(-along, mouth - 39);
        float pulse = sm(-75, -21, along) * sm(101, 37, along);
        float mist = 0;
        float n = noise(p.x * .033f + 43 * id, p.y * .034f);
        float h = noise(p.x * .12f + 3.2f * n, p.y * .12f, 5);
        float f = noise(p.x * .54f, p.y * .54f, 4);
        float puff = noise(p.x * .017f + 1.87f * n, p.y * .019f + 2 * h, 6);
        float height = v + (.29f * n + .17f * h + .056f * f) * (.4f + r);
        float slip = sm(72, 5, start) * sm(2.39f, 1.95f, fabsf(v));
        float froth = sm(-.24f, .26f, puff + .7f * n + .34f * h + .18f * f);
        float edge = fabsf(height);
        mist = line(edge - .96f, .34f + .31f * r) * slip * (.27f + 1.18f * froth);
        mist += pulse * line(edge - .89f, .39f) * (.26f + .97f * froth);
        V3 vapor = mix(ice, frost, froth) * (.066f + .24f * sq(froth));
        if (edge < 1.34f && start < 8) {
            float stream = v * 53 + 111 * id;
            float a = noise(z * .027f, stream * .063f, 6);
            float b = noise(z * .049f + 1.4f * a, stream * .22f + 1.67f * a, 6);
            float agitation = (.54f + .96f * r) * (.55f + .84f * sm(.17f, .96f, edge));
            float phase = stream + agitation * (a * 17 + b * 5 + n * 2.9f + h * 1.42f + f * .78f);
            phase += r * (4.36f * noise(z * .031f + id, stream * .047f, 5) +
                          1.23f * sinf(.059f * z + .14f * stream));
            float flume = noise(phase * .087f, z * .012f, 5);
            float lobe = noise(phase * .319f, z * .024f + flume * .66f, 6);
            float wake = noise(phase * 1.04f + lobe * 3, z * .078f + 1.1f * b, 4);
            float sharp = sm(.18f, .31f, fabsf(lobe + flume * .37f + .32f * wake));
            float ribs = line(center(phase * .113f + .43f * lobe), .035f);
            float veil = sm(-.13f, .23f, a + b * .48f + .28f * f);
            float rough = (.056f + .18f * r) * (b + flume + .36f * wake);
            float mask = sm(1.032f, .973f, edge + rough) * sm(3, -1, start);
            float rim = line(edge + .29f * rough - .86f, .135f);
            float turn = sm(-.98f, .79f, v);
            float flux = sm(-.29f, .23f, flume + .39f * lobe + .44f * a);
            float rad = .15f + 1.27f * sq(flux + .16f) + 1.11f * sharp + .37f * veil;
            float gain = .35f + .62f * turn + .69f * rim + .88f * line(z + 37, 58);
            V3 jet = mix(lapis, ice, .15f + .81f * flux) * ((rad + .96f * lobe + .55f * wake) * gain);
            jet += turquoise * (.47f * sq(veil) * sm(-.26f, .21f, lobe));
            jet += frost * ((.21f + .44f * veil) * (sharp + 2.05f * ribs) + .53f * rim) * gain;
            float foam = sm(.07f, .44f, .68f * h + .61f * f + .49f * n + .43f * b - .15f * wake);
            jet += frost * ((rim * .95f + .53f * sq(edge) + .32f * r) * foam * 4.6f);
            float cut = sm(-.64f, .31f, v);
            jet +=
                frost * ((.71f + foam + 1.56f * rim) * (.39f + cut) * pulse * (.47f + sharp + 1.36f * ribs));
            // A narrow red-gold reflection hugs the pressure frame.
            float glint = sm(.09f, .31f, lobe + wake * .47f + f * .45f);
            jet += gold * (line(v + .72f, .23f) * line(z, 97) * glint * (.43f + .6f * ribs));
            c = mix(c, jet, mask);
        }
        c += vapor * mist;
        float scatter = sm(.19f, .41f, .79f * f + .47f * h + .7f * n);
        c += frost * (scatter * sq(mist) * .72f);
        return c;
    }
};
static Jet jets[3];

// Short exposures of the spray. A drop is illuminated by its own
// stream or by the next one. The larger glints stay in the current
// and carry a faint declining trail.
struct Drop {
    P start, tail;
    V3 color;
    float length2, invRadius;
    bool pulse;
};
static constexpr int S = 6;
static std::vector<Drop> bins[540 / S][960 / S];
static void add(P p, P tail, float radius, V3 intensity, bool pulse = false) {
    float l2 = dot(tail, tail);
    if (l2 < 1e-7f) return;
    int x0 = std::max(0, int((p.x + fminf(tail.x, 0) - radius) / S));
    int y0 = std::max(0, int((p.y + fminf(tail.y, 0) - radius) / S));
    int x1 = std::min(960 / S - 1, int((p.x + fmaxf(tail.x, 0) + radius) / S));
    int y1 = std::min(540 / S - 1, int((p.y + fmaxf(tail.y, 0) + radius) / S));
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++)
            bins[j][i].push_back({p, tail, intensity, 1 / l2, 1 / sq(radius), pulse});
}
static void spray(const Jet &j, Rng &r) {
    for (int i = 0; i < 1830; i++) {
        float t = .037f + .98f * sq(r.f());
        float side = (i % 5 < 3 ? -1.f : 1.f);
        float v = side * (.83f + .33f * r.f() + .25f * sq(r.f()));
        float rise = r.f() * 1.83f - 1.1f;
        float age = r.f();
        float a = age * (6 + 43 * r.f());
        P p = j.point(t, v) + P{0, a * (age + rise)};
        P vel = j.point(t + .006f, v) - j.point(t, v) + P{0, (age * 2 + rise) * .9f};
        float size = (.11f + .26f * sq(r.f())) * (.84f + t);
        float br = (.37f + 4.8f * sq(r.f())) * (1 - .49f * age);
        add(p, vel * (.03f + .49f * sq(r.f())), size, mix(frost, ice, r.f()) * br);
    }
    for (int i = 0; i < 310; i++) {
        float t = .057f + .83f * r.f(), v = (r.f() - .5f) * 1.68f;
        P p = j.point(t, v);
        float intensity = .51f + 5.3f * sq(r.f());
        P tail = j.point(t - .026f * r.f() - .011f, v) - p;
        add(p, tail, (.14f + .25f * sq(r.f())) * (.86f + t), mix(frost, turquoise, r.f()) * intensity, true);
    }
}
static V3 drops(P p, V3 c) {
    for (const auto &d : bins[int(p.y) / S][int(p.x) / S]) {
        P q = p - d.start;
        float u = sat(dot(q, d.tail) * d.length2);
        q = q - d.tail * u;
        float k = dot(q, q) * d.invRadius;
        if (k < 1) {
            float fade = d.pulse ? sm(1, .05f, u) * (.26f + .74f * sm(.34f, .15f, u)) : .93f - .31f * u;
            c += d.color * (sm(1, .05f, k) * fade);
        }
    }
    return c;
}

// Under the falling spray the blue light is broken into its colours.
static V3 spectrum(float v) {
    const V3 band[] = {warning, signal, brass, sun, unit(GREEN * GREEN), turquoise, ice, lapis, dusk};
    float t = sat(v) * 7.999f;
    return mix(band[int(t)], band[int(t) + 1], fr(t));
}
static V3 haze(P p, V3 c) {
    float x = p.x, y = p.y;
    float n = noise(x * .014f, y * .019f, 6);
    float a = noise(x * .031f + 1.31f * n, y * .053f + n, 6);
    float b = noise(x * .076f + n, y * .14f + 1.43f * a, 4);
    float mist = sm(-.39f, .37f, 1.15f * n + a + .39f * b);
    float pool = line(x - 138, 418) * line(y - 407, 156);
    float air = .37f * pool * (.42f + mist * .72f);
    air += .081f * sm(258, 576, y) * (.58f + mist);
    c = c * (1 - .76f * air) + (ice * (.21f + .37f * mist) + steel * .09f) * air;
    float d = sqrtf(sq(x - 427) + sq(y - 678));
    float bow = line(d - 365, 18) * sm(304, 363, d) * line(x - 158, 152) * (.39f + .74f * mist);
    c += spectrum(.5f - (d - 365) / 45) * (.82f * bow);
    c += turquoise * (.09f * pool * mist * sm(380, 341, d));
    c += brass * (line(x - 675, 285) * line(y - 462 + .12f * (x - 620), 44) * (.018f + .062f * mist));
    return c;
}

// Looking lengthwise down a separate, much nearer inspection walk.
// The lower edges of the handrails pick up the light of the wall lamps.
static V3 walk(P p, V3 c) {
    if (p.y < 330 || p.x > 740) return c;
    constexpr P foot{0, 477};
    P a = Z - p, b = Y - p;
    float inv = 1 / det(a, b);
    float u = 771 * det(p - foot, b) * inv - 7, v = 745 * det(a, p - foot) * inv;
    if (v > 160 || v < -200) return c;
    float scale = 771 / (778 + u);
    float seed = h1(int(floorf((u + 108) / 216)) + 9);
    float w = cycle(u, 216);
    float r = cycle(u, 18);
    float lamp = 41 + 4 * seed;
    float cap = lamp - v, lx = w - 8;
    float beam = sm(.4f, 3.5f, cap) * line(cap, 33) * line(lx, 1.7f + fabsf(cap) * .27f);
    float glow = expf(-sq(lx / 13) - sq(cap / 11));
    float atm = sm(1, .18f, scale);
    V3 light = ice * (.22f + .61f * line(w, 12)) + gold * (1.37f * beam + .81f * glow);
    V3 metal = soot * (.009f + .052f * atm);
    V3 shaded = metal + light * (.13f + .053f * noise(u * .57f, v * .64f, 3));
    V3 deck = c;
    if (v > 0) {
        if (v < 18.3f) {
            float e = v - 3.7f;
            if (e > 0 &&
                (near(e - 14, .62f) || near(e - 7, .35f) || (near(cycle(u - 7, 18), .47f) && e < 14)))
                deck = metal + ice * .027f;
        }
        if (v < 4.37f) {
            deck = metal;
            if (v > 3.94f) deck = shaded;
            if (v < 2.91f) deck += steel * .055f;
        }
        if (v < 14.6f) {
            if (near(r, .63f) || near(v - 7, .39f) || near(v - 14, .69f)) deck = metal;
            if (near(r - .5f, .14f) || near(v - 14.57f, .16f) || near(v - 7.34f, .13f)) deck = shaded;
            if (v < 2.3f) deck = shaded * (.39f + .81f * sm(1.6f, 2.3f, v));
            if (v < 1.7f && center((u + .67f) / 6) < .054f) deck = metal;
        }
        // Catenary and tap-offs on the back edge.
        float lead = cycle(u + 108, 216) / 108;
        float cable = v - 27 - 8 * sq(lead);
        if (near(cable, .29f) || near(cable - 1.92f + .76f * sq(lead), .16f)) deck = metal;
        if (near(w, .91f) && v < lamp) deck = metal;
        if (near(w - .71f, .19f) && v < lamp) deck = shaded * .77f;
        if (near(w, 2.05f) && near(v - 32.74f, 1.78f)) deck = metal;
        if (near(w, 1.73f) && v < 11) deck = shaded;
        if (near(w - 1.3f, .22f) && v < 11) deck = metal;
        if (near(w - 3.32f, 5) && near(cap + 1.3f, .95f)) deck = metal;
        if (near(w - 3.32f, 5) && near(cap + 2.17f, .19f)) deck = ice * .24f;
        if (near(w, .91f) && near(cap, .87f)) deck = metal;
        if (w < 7.9f && w > 0 && near(cap - 2.97f + w * .68f, .46f)) deck = metal;
        if (near(lx, 4.09f) && near(cap + 1.32f, 1.89f)) {
            deck = metal + ice * .044f;
            if (cap < -.57f) deck *= .67f + .33f * fr(u * 1.14f);
            if (cap < -2.77f) deck += steel * .25f;
        }
        if (near(lx, 3.26f) && near(cap - .56f, .89f)) deck = gold * (3.7f + 4.61f * sm(3, 0, fabsf(lx)));
        if (near(lx, 4.37f) && near(cap - .23f, .34f)) deck = brass * 1.79f;
        if (near(w, 4.28f) && v < 16.53f && v > 7) {
            deck = metal;
            if (near(w, 3.61f) && near(v - 12, 3.4f)) deck = shaded * .38f;
            if (near(w + 1, .29f) && near(v - 14, 1.38f)) deck = signal * 2;
            if (near(w - 2, .55f) && center(v * .79f) < .28f) deck = metal;
        }
    } else {
        if (v > -11) {
            float rust = .68f + .74f * noise(u * .24f, v * .32f);
            deck = metal;
            if (near(v + 5, 2.71f)) deck = shaded * (rust * .86f);
            if (near(v + 3, .22f) || near(v + 9, .27f)) deck = ice * (rust * .23f);
            if (near(v + 7, .55f)) deck = brass * (.59f * rust);
            if (near(r, 1.24f)) {
                deck = metal;
                if (near(v + 3, .47f) || near(v + 6, .47f)) deck = steel * .26f;
            }
        } else {
            float post = cycle(u, 72);
            if (v > -27) {
                if (near(r, 2.2f) || near(fabsf(r) - (v + 27) * .59f, 1.16f)) deck = metal;
                if (near(r - 1.4f, .31f)) deck = ice * .17f;
                if (near(v + 15, .64f) || near(v + 18, .72f)) deck = metal;
            }
            if (near(v + 28, 2.44f)) deck = metal;
            if (near(v + 29.75f, .32f)) deck = steel * .13f;
            if (near(post, 3.2f) || near(fabsf(post) - (v + 61) * 1.2f, 2.61f)) deck = metal;
            if (near(post - 2, .26f)) deck = shaded;
            if (near(post, 6.25f) && near(v + 29, 3.84f)) deck = metal;
            if (near(post - 13, 3.33f) && near(v + 31, 2.21f)) {
                deck = metal;
                if (near(post - 13, 2.86f) && near(v + 31, 1.08f))
                    deck = gold * (1.17f + 1.36f * line(v + 31, .91f));
            }
        }
    }
    deck = mix(deck, c, .16f * atm);
    deck += gold * (beam * .44f + glow * .74f);
    return deck;
}

static void init() {
    Rng r{153735};
    for (int i = 0; i < 3; ++i) {
        jets[i].init(i - 1);
        spray(jets[i], r);
    }
}
static V3 paint(P p) {
    Ray ray(p);
    V3 c = wall(p, ray.origin);
    c = gallery(c, ray);
    c = hoist(c, ray);
    for (int i = -1; i <= 1; ++i) c = hatch(c, ray, i);
    for (auto &j : jets) c = j.paint(p, ray, c);
    c = drops(p, c);
    c = haze(p, c);
    c = walk(p, c);
    return c * (1 - .89f * sm(94, 0, p.y));
}
} // namespace spillway

static void build_scene() {
    spillway::init();
    TOP_CALM = .87f;
    BLOOM = .61f;
    EXPOSURE = .445f;
}
static V3 valley(float x, float y) { return spillway::paint({x, y}); }
