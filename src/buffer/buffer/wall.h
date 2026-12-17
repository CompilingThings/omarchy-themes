// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The face is laid out in arclength and courses. Vertical supports
// project further down the valley as they flare out at their feet.
static inline bool thin(float x, float w) { return fabsf(x) < w; }
static inline float rect(float x, float y, float w, float h) { return fmaxf(fabsf(x) - w, fabsf(y) - h); }
static float stencil(float x, float y) {
    float a = fabsf(x), b = fabsf(y);
    if (a > 31 || b > 10) return 99;
    float p = fabsf(x + 22.5f);
    float o = fabsf(fmaxf(fmaxf(p - 5, b - 8), (p + b - 10) * .707f)) - 1.1f;
    o = fminf(o, fmaxf(b - 5.7f, fabsf(x + 22.5f + y * .68f) - 1));
    float t = fabsf(x + 7.5f);
    float cross = fmaxf(fabsf(y - 2) - 6, fabsf(t - fabsf(y - 2) * .77f) - 1.25f);
    float u = x < 15 ? x - 7.5f : x - 22.5f;
    float f =
        fminf(rect(u + 4.4, y, 1.1, 9), fminf(rect(u, y + 7.9f, 5.5, 1.1), rect(u - .3, y + .4f, 4.8, 1.1)));
    return fminf(fminf(o, cross), f);
}
static V3 panels(float u, float z, float noise) {
    float X = 17, Y = 7;
    float x = fr(u / X) * X, y = fr(z / Y) * Y;
    float a = h2(floorf(u / X), floorf(z / Y));
    float intensity = .48f + .36f * a + noise * .53f;
    if (x < .19 || y < .17)
        intensity *= .36f;
    else if (x < .26 || y < .25)
        intensity *= 1.32f;
    if (a > .94 && x > .6 && x < 9 && y > 2 && y < 4.8) intensity *= .44f + .4f * fr(y * 2);
    if (a > .7 && center(x / 4.25) < .035 && thin(y - .82f, .14)) intensity *= .32f;
    return steel * intensity;
}
// Windows set behind the louvers of an inspection gallery.
static V3 gallery(float x, float y, float id) {
    float k = h3(floorf(x / 1.3), floorf(y / 2), id);
    float mask = fr(x / 1.3);
    float vert = fr(y / 2);
    V3 col = soot * (.015f + .052f * sm(0, 1, vert));
    if (mask < .73 && vert < .48) {
        if (k > .35)
            col = (k < .42 ? ice : gold) * (.25f + sq(k) * 2.15f);
        else
            col *= .44f;
    }
    return col;
}
static V3 wall(float x, float y, float c, float b) {
    float h = b - c, v = y - c, t = v / h;
    float r = (x - 566) / (1 - .042f * t - .037f * sq(t));
    float a = fabsf(r), scale = 1 + .32 * sq(r / 400);
    float u = asinhf(r / 428) * 428, z = v / scale;
    float s = u / 39 + .5f, id = floorf(s + .5f);
    float l = (fr(s + .5f) - .5f) * 39, p = fabsf(l);
    float j = h1(int(id) + 31);
    float n = fbm2(x * .29, y * .32, 4);
    float q = fbm2(r * .18 + 11, y * .012, 5);
    float side = sm(-330, 330, r);
    float spill = gauss((x - 184) / 80);
    float light = gauss((a - 40) / 88) + .44f * spill;
    float top = sm(16, 70, z) * sm(1, .6, t);
    float wet = sm(.41, .7, q);
    V3 col = panels(u, z, n);
    col *= (.015f + .055f * top + .022f * side + .024f * wet) * (.51f + .44f * j);
    col += ice * (.088f * light * (.52f + n) * (.16f + top));
    col *= .87f + .52f * (q - .5f);
    // Buttress with recessed service runs and a beveled leading edge.
    float ridge = p - (2.5f + sq(t) * 5.8f + sm(39, 22, z) * 2.7f);
    float brightSide = l * r < 0;
    if (ridge < 0) {
        col = panels(r, z, q) * (.047f + .037f * top + .024f * wet + .018f * j);
        col += ice * (light * .115f * wet);
        if (ridge > -.8) col *= brightSide ? 1.74f : .43f;
        if (p < 1.42f) {
            col *= .25f;
            if (z > 30 && z < 48 + 49 * j && p < .26)
                col += mix(brass, ice, sm(.64, .7, j)) * (.19 + .38 * sm(.34, .82, fr(z / 20)));
            if (z > 22 && z < 28 && fr(z * 1.4f) < .35) col += gold;
            if (p > .84f) col += steel * sq(fr(l * 1.72)) * .13f;
        }
        if (t > .74 && t < .87) col *= .56f;
        if (t > .74 && t < .748) col += steel * .25f;
    } else {
        float d = 1 + sq(t) * 5;
        col *= mixf(.46f, .079f, brightSide) * sm(d + .6f, d - .8f, ridge) + sm(d - .8f, d + .6f, ridge);
        if (ridge < d && !brightSide) col += ice * ((.04f + .33f * light) * (n + .5f));
        col *= .34f + .66f * sm(d, d + 3, ridge);
        if (z < 28 && z > 16 && p < 17) {
            col *= .22f;
            if (fr(l * .61) < .26f)
                col += steel * .06;
            else if ((p < 13 || j > .5) && z > 19 && z < 24)
                col = gallery(u, z, id);
        }
        // Vertical joints in the facing and darker runoff below the joints.
        float fx = fr((l - 2.3f) * .23f);
        if (z > 28 && fx < .34f) col *= .43f + fx * 1.65f;
        if (z > 28 && fx > .91f) col += steel * (.018f + .043f * wet);
        if (p > 15 && t > .41f && t < .66f && j > .38f) {
            col *= .45f;
            if (l > 16 && l < 19 && fr(z / 2) < .61) col += steel * .096f;
            if (l < -17.2 && l > -17.7) col += brass * .47f;
        }
        if (t > .91 && t < .955 && p < 17 && j > .35) col += gallery(u, v, id) * .52f;
        if (t > .578 && t < .59) col *= .27f;
    }
    if (t > .81f) {
        col *= .36 + .64f * sm(.98f, .85f, t);
        float apron = b - y;
        if (apron < 7.5f) col = soot * (apron > 3.4f ? .095f : .019f);
        if (thin(apron - 7.1f, .27f)) col = steel * .31f;
        if (thin(apron - 4, .37f)) col = brass * (.5f + 1.81f * thin(p - 8, .75f));
        if (p < 6 && apron < 15) col = steel * (apron < 11 ? .047f : .22f);
        if (p < 4 && apron < 10) col = soot * (.012f + .054f * fr(apron * .87f));
    }
    // A narrow service deck runs along the lower ribs.
    if (t > .693 && t < .754) {
        float deck = v - h * .703f;
        if (deck > 2 && deck < 6) col *= .14f;
        if (deck > 6) col *= .26f + .74f * sm(6, 8, deck);
        if (deck >= 0 && deck < 2) col = steel * (.19f + n * .23f);
        if (deck < 0 && (deck < -1.23f || fr(u * .53) < .14f)) col = steel * .038f;
        if (col.x < .4f && thin(deck - 2, .16f)) col = ice * .56f;
        if (thin(deck - 3, .51f) && center(u / 9.75) < .048f) col = gold * (1 + 2.3f * j);
        if (p < 1.9f) col = steel * .057f;
    }
    // Pools from the sodium floodlights on the upper catwalk.
    float lampX = l > 0 ? l - 8 : l + 8;
    float angle = lampX / (1.8f + fabsf(z - 31) * .29);
    float glow = gauss((z - 31) / 22) * gauss(angle);
    if (id != 0 && id != 1) {
        col += brass * (glow * (.13f + .33f * j) * sm(27, 31, z) * sq(q + .51f));
        if (thin(z - 29, .56) && fabsf(lampX) < 1.3) col = gold * 4;
    }
    // Cantilevered road and amber pressure cells.
    if (z < 16) {
        col = soot * .022f;
        if (z < 2) col = steel * .26f;
        if (z < .52f) col = ice * 1.22;
        if (z > 2 && z < 6) {
            col = steel * (.15f + n * .055f);
            if (thin(z - 4, .12) && fr(u * .35) < .56) col = FOREGROUND * .66;
        }
        if (z > 6 && z < 7.2) col = steel * .28f;
        if (thin(z - 6.7, .22)) col += gold * (.83f + 3 * thin(center(u / 7), .072));
        if (z > 9 && z < 12.8) {
            float charge = fr(u / 4.875f);
            if (charge > .096 && charge < .94 && p > 1.5) {
                col = mix(gold, signal, sm(224, 318, -u)) * (1.6f + 1.17f * sm(12, 9, z));
                if (r > 342 && r < 365) col = brass * .087f;
            }
        }
        if (thin(z - 14, .46)) col = steel * .42f;
        if (thin(z - 14.5, .14)) col = brass;
    }
    // Service plate. The four glyphs read 0xFF.
    float tx = u + 155, ty = z - 64;
    float border = rect(tx, ty, 39.1, 18);
    if (ty >= 15 && ty < 28 && fabsf(tx) < 41) col *= .33f + .67f * sm(19, 28, ty);
    if (border < 3 && ty < -14) col = steel * .34f;
    if (border < 2) {
        col = soot * .018;
        if (border < 1) col = steel * .12;
        if (border < .28) col = soot * .045f;
        if (border < -1.6) col = soot * (.022f + .05f * q + .021f * n);
        if (border < -2 && fr(z * .84) < .27f) col *= .37f;
        if (fabsf(tx) > 35 && fabsf(tx) < 38 && fr(ty * .38) < .36) col += steel * .24f;
        if (ty > 13 && thin(fr(tx * .5f) - .5f, .34f) && ty < 14.7 && tx > -32 && tx < 26)
            col += brass * .84f;
        if (thin(border + 1.3, .19) && fabsf(tx) > 26) col = brass * .72f;
        float d = stencil(tx, ty);
        col += gold * (2.8f * sm(.2, -.1, d) + .09f * gauss(d / 3));
    }
    return col;
}

// Railings, expansion joints and maintenance traffic on the crown.
static V3 crestline(float x, float y, float c, V3 col) {
    float r = x - 566, u = asinhf(r / 428) * 428;
    float z = (y - c) / (1 + .32f * sq(r / 400));
    if (z < -21 || z > 30) return col;
    float p = center(u / 39 + .5) * 39;
    if (z < 1) {
        if ((p < 4 && z > -3) || (p < 3 && z > -4)) {
            col = soot * (.11f + .26f * sm(2.5, 4, p));
            if (z < -3.6) col += frost * .45;
            if (z > -2.9 && z < -1.7 && p < 2.4 && fr(u * 1.65) < .81) col = gold * 1.86;
        }
        if (z >= -1.2 && (z < -1 || center(u / 2) < .05)) col = soot * .036;
        if (z >= -5 && p < .18) col = soot * .049;
        if (z > -6 && z < -4.8 && p < .41) col = signal * 4;
        col += brass * (gauss((z + 5.5) / 2) * gauss(p / 2) * .33);
    }
    if (thin(z - 4.9f, .64) && center((u - 33) / 132) < .088) {
        col = soot * .034f;
        if (fr(u / 132) > .32 && thin(z - 4.72, .23)) col = signal * 4;
        if (fr(u * 1.36) < .62) col += frost * .51f;
    }
    return col;
}

static V3 pylon(float x, float y, V3 col) {
    float u = x - 566, a = fabsf(u);
    if (a > 103 || y < 121 || y > 380) return col;
    float z = y - 203;
    float v = z + 2;
    float n = fbm2(x * .22, y * .37, 4);
    float f = fbm2(x * .54, y * .064, 5);
    V3 plate = panels(x, y, f);
    float b = a - 57 + v * .029f;
    // The three valves are retracted together. Light catches their lips
    // and spills back onto the concrete between openings.
    if (a < 50 && z > -9 && z <= -3) {
        if (z > -5 && (z < -4.66 || center(u * .63) < .096)) col = soot * .03f;
        if (center(u / 28 - .5f) < .082f) {
            col = steel * (z < -7 ? .22f : .04f);
            if (thin(z + 6.3f, .34f)) col += frost * .73f;
        }
    }
    if (a < 52 && z > -3 && z < 60) {
        if (z < 30) {
            col = plate * (.052f + n * .025f);
            if (z < 2) col = plate * .27f;
            if (z < -2.5) col += ice * .6f;
            if (z > 4 && z < 11 && center(u / 28) < .38) col = gallery(x, z, 15);
            if (z >= 11 && z < 12.2) col = gold * 1.74;
            if (z > 13 && z < 17) col *= .31f + .38f * fr(z * 1.5);
            if (z > 19) col = plate * .014f;
            if (z > 20 && z < 28 && center(u / 28) < .4)
                col = ice * (.15 + .34 * fr(z * .66f) + .75f * sm(20, 28, z));
            if (z > 28) col = melt * 2;
            if (z >= -2.1f && z < .8f) col *= .5f + .48f * fr(u * .3);
            if (z > 3 && z < 11) {
                if (thin(z - 3.2, .21)) col = frost;
                if (center(u / 7.f) < .04) col = soot * .041;
            }
            if (z > 11.7f && z < 13) col = soot * .12f;
            if (thin(z - 18, .52)) col = steel * .41f;
        }
        float p = center(u / 28 + .5) * 28;
        if (p < 3.6f && z > 12 && z < 46 - 3 * p) {
            col = plate * (.07f + .17f * sm(20, 43, z));
            if (p > 2.7) col += ice * (.15 + sm(19, 33, z));
            if (p < 1) col *= .26;
            if (thin(z - 20, .6)) col = gold * 2;
        }
    }
    // Flank each end of the sluice with a hoist house on a battered pier.
    float levels = sm(14, 105, v);
    float w = 9.f + 3.f * sm(-16, 0, v) + 8.f * levels;
    float p = fabsf(b);
    if (p < w + 3 && v > -32 && v < 169) {
        float side = b > 0 ? 1.f : -1.f;
        float d = w - p;

        V3 bounce = ice * (.41f * sm(9, 65, v) + .13f * sm(16, -26, v));
        col = plate * (.11f + n * .034f + .07f * levels);
        if (d < 2) col = soot * .025f + bounce * (b < 0 ? .54f : .07f);
        if (d < -1.15) col = soot * .04f + bounce * (b < 0 ? 1.01f : .09f);
        if (b < -w + 4) col += bounce * (.52f + .38f * sq(f));
        if (thin(d - 2, .33)) col += frost * .32f;
        if (thin(d - 1.1, .25)) col += ice * 1.25f;
        if (b > w - 3) col *= .32f;
        if (v < -26) col = plate * .33f;
        if (v > -24 && v < -18) col = gallery(x, y, 43);
        if (v > -17 && v < -15) col = brass * (1.48f + .52f * side);
        if (v >= -12 && v < 8) col *= .17f + .43f * fr(v * .83f);
        if (v >= 8 && v < 11) col = plate * .39;
        if (v >= 11 && v < 16) col = soot * .045;
        if (v >= 16 && v < 17.1) col = gold * .62;
        if (v >= 20 && v < 132 && p < 6) {
            col = soot * .041;
            if (p > 4.5) col = plate * .2;
            if (p < 2.8) col = plate * (.14 + .32 * sq(fr(b * .56)));
            if (p < 1.9 && v < 69 && fr(v / 4) > .25) {
                float level = h2(int(v / 4), u < 0 ? 31 : 32);
                col = gold * (1.16f + .64f * level + .38f * fr(v / 4) - .009f * v);
                col += bounce * (.43f * sm(1.9f, -1.9f, b));
            }
            if (p > 3 && p < 3.4f) col = brass * .83;
        }
        if (v > 20 && v < 151 && p > 6.8 && d > 2) {
            float gap = p - (w - 6);
            float joints = fr(v / 14);
            if (thin(gap, 2.3f)) col *= .32f;
            if (thin(gap, 1.84f)) {
                float t = fr(gap * .77f);
                col = soot * (.05f + .26f * sq(t)) + bounce * (.35f * sq(t));
                if (joints < .07) col = steel * .26f;
                if (joints < .042f) col = soot * .047f;
            }
            if (thin(gap - 2.16f, .14f) && v < 123) col = gold * .65f;
        }
        if (v >= 112 && v <= 118) {
            col = steel * (v < 114 ? .39f : .052f);
            if (thin(v - 115.7f, .72f) && fr(b * .59f) < .56f) col = gold * 2.1f;
        }
        if (v >= 134) col *= .62;
        if (v > 146 && v < 151 && d > 3) col += gallery(x, y, 87) * .57;
        if (v > -27 && v < -14) {
            if (v < -25 || thin(v + 14.6f, .39f)) col = steel * .35;
            if (b > 6 || b < -7) col *= .26;
            if (center(b * .245) < .042f) col = soot * .03;
        }
        if (v > -12 && v < 12) {
            if (p < 4) col = steel * (.05f + .14f * fr(v));
            if (p < 2.5f && v < 6 && v > -9 && fr(v * .55) < .42) col = gold * .86f;
            if (p < .42f || thin(p - 5, .25)) col = soot * .017;
            if (thin(p - 5.7, .2)) col = melt * .95;
        }
        if (d < -1.8f && v < -28) col = steel * .14f;
    }
    if (v < -23.7 && v > -34 && p < 14 &&
        (thin(v + 24.5, .34) || (v < -32 && (v < -33.64 || fr(b * .76) < .18f))))
        col = soot * .05f;
    if (v < -31 && v > -33 && p < 11.7) col = steel * (.18f + fr(b * .53f) * .18f);
    if (v > -40 && v < -28 && fabsf(b) < 6) {
        col = plate * (v < -36 ? .32f : .061f);
        if (v >= -36 && v < -34) col = gold * 1.7;
        if (b > 3) col *= .35;
    }
    if (v > -45 && v < -38 && p < 2.9) col = plate * (p < 1 ? .28f : .095f);
    if (v < -39) {
        if (v > -54 && thin(b + 2, .12f)) col = steel * .09f;
        if (v > -50 && v < -47 && thin(b + 2, .41f)) col = soot * .018f;
        if (v > -57 && v < -45 && thin(b - 1.9f, .19f)) col = soot * .026f;
        if (thin(v + 45, .38f) && p < 4) col = steel * .127f;
        float top = u < 0 ? -66 : -58;
        float m = b + (v + 40) * .017;
        if ((v > top && fabsf(m) < .27f) || (v > -49 && fabsf(m - 6.4f) < .18)) col = soot * .019;
        if (v > top + 5 && v < top + 10 && fabsf(m) < .57f) col = soot * .034f;
        float lens = sq(m / .85f) + sq((v - top) / .98f);
        if (lens < 1) col = signal * (3 + 6 * (1 - lens));
        col += signal * (.71f * gauss(m / 2) * gauss((v - top) / 2.5));
    }
    return col;
}
