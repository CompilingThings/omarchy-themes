// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// A steel cradle under the main intake and a control cabin overlooking
// the work platform. The front and return faces project in different planes.
namespace pier {
static V3 mast(V3 c, float x, float y) {
    if (fabsf(x) > 14 || y < -51 || y > 8) return c;
    float d = fabsf(x);
    if (y > -42 && (d < .38f || (d < .94f && y > -34 && y < -29))) c = steel * (x > 0 ? .017f : .17f);
    if (y > -19 && d < .47f - .177f * y) c = steel * (.026f + .12f * fr(x * .47f));
    if (y > -16 && fabsf(x + 6) < .24f) c = steel * .16f;
    if (fabsf(y + 5) < 1.8f && d < 7) c = steel * (.13f + .088f * fr(x * .19f));
    if (fabsf(y + 5) < .63f && d < 6) c = gold * 1.47f;
    if (y > -26 && d < 2 && center(y * .087f) < .046f) c = steel * .061f;
    c += signal * (.44f * gauss(x / 4.6f) * gauss((y + 41) / 5));
    c += signal * (8 * gauss(x / .83f) * gauss((y + 41) / 1.37f));
    return c;
}
static V3 cabin(V3 c, float x, float y) {
    if (x < 756 || y < 200) return c;
    float n = fbm2(.29f * x, .17f * y, 5);
    float rust = fbm2(.16f * x, .048f * y, 6);
    // Three cast supports and the diagonal bracing between them.
    float u = (x - 828) / 51;
    float v = y - 251 + .053f * (x - 828);
    float p = (fr(u + .5f) - .5f) * 51;
    float d = fabsf(p);
    if (v > 0 && x > 797 && v < 289) {
        float w = 7 + 7 * sm(1, 106, v) + 14 * gauss(v / 28);
        float a = d - w;
        if (a < 0) {
            c = wet(p, v, rust) * (.068f + .11f * n);
            if (a > -3.1f) c *= .32f;
            if (a > -1.3f && p < 0) c += ice * (.28f + .32f * n);
            if (a < -4 && d > 3) {
                c *= .41f + .23f * fr(v * .84f);
                if (center(v / 26) < .07f) c += steel * .064f;
            }
            if (d < 2) c += steel * (.067f + .12f * fr(p * .77f));
            if (p < -6 && p > -6.7f && v < 116) c += brass * 1.41f;
        }
        if (v < 104 && u > 0) {
            float beam = fabsf(d - fabsf(fr(v / 63) - .5f) * 51);
            if (beam < 2.4f) c = steel * (.022f + sm(2, 2.4f, beam) * .177f);
        }
    }
    // Narrow access jetty and gear landing. Open braces at its outer end.
    float dx = x - 782;
    float dy = y - 356 - .117f * dx;
    if (dx > 0 && dy > -14 && dy < 68) {
        if (dy < 2 && dy > -10 && (fabsf(dy + 9) < .51f || fabsf(dy + 4.5f) < .36f || center(dx / 7) < .061f))
            c = steel * .096f;
        if (dy < -8 && center(dx / 21) < .043f) {
            if (dy > -12.1f) c = steel * .21f;
            if (dy > -11.45f && dy < -8.71f) c = gold * 4.57f;
        }
        if (dy < -8.64f && dy > -9.26f) c += ice * .41f;
        if (dy > 0 && dy < 10) {
            c = steel * (.027f + .081f * n);
            if (dy < 1.27f) c += frost * (.44f + .33f * n);
            if (fabsf(dy - 5) < .82f && fr(dx / 11) > .11f) c += brass * 1.38f;
            if (center(dx / 21) < .071f && dy > 1.5f) c *= .23f;
            if (dy > 7) c *= .19f;
        }
        float brace = fabsf((dx - 10) * .79f - (dy - 9));
        if (dy > 8 && dx > 6 && dx < 52 && brace < 1.73f) c = steel * (.067f + .081f * brace);
        if (dy > 8 && dx > 44) {
            if (dy < 11 && center(dx / 21) < .085f) c = gold * 2.96f;
            c *= .37f + .63f * sm(15, 42, dy);
            float falloff = gauss((dy - 8) / 26) * sm(68, 51, dy);
            c += gold * (.46f * falloff * gauss((fr(dx / 21 + .5f) - .5f) * 21 / (.61f + dy * .19f)) *
                         (.7f + .42f * rust));
        }
    }
    if (dx > 0 && dy < 0 && dy > -65 && dx < 43) {
        if (fabsf(dx - 9) < .86f && dy > -38) c = steel * (.12f + .18f * fr(dx));
        if (fabsf(dy + 37) < .58f && fabsf(dx - 6) < 4) c = steel * .12f;
        float beam = gauss((dx - 3) / (1.21f + fabsf(dy + 37) * .19f)) * gauss((dy + 37) / 22);
        c += gold * (.18f * beam);
        if (fabsf(dy + 36) < .76f && fabsf(dx - 3) < 1.57f) c = gold * 7.4f;
    }
    float px = x - 856;
    float h = y - 296 + (px > 0 ? -.103f * px : .21f * px);
    float a = px > 0 ? px : px * 1.71f;
    float depth = px > 0 ? .68f : 1.26f;
    c = mast(c, x - 849, y - 282);
    c = mast(c, x - 918, y - 284);
    if (a > -52 && h > -13 && h < 71) {
        if (h < 0 && a > -39 && fr(a / 31 + .5f) < .49f && h > -7 - 3 * fr(a * .041f)) {
            c = steel * (.07f + .18f * fr(a * .37f));
            if (h < -7) c += frost * .21f;
        }
        if (a > -43 && h > 0 && h < 58) {
            c = wet(a, h, n) * (.047f + .063f * rust) * depth;
            if (h > 5 && h < 19) {
                c = brass * (.34f + .26f * n + .28f * sm(19, 6, h));
                if (fr(a / 7) < .87f) {
                    float bulb = h1(63 + int(floorf(a / 7)));
                    float glow = gauss((h - 8) / 8) * gauss((fr(a / 7) - .48f) * 1.73f);
                    c += gold * (.28f + sq(bulb) * 2.71f) * (.43f + glow);
                    if (h > 13 + 2 * sin(a * .33f) && fr(a * .71f) > .36f) c *= .62f;
                }
                if (center(a / 7) < .069f || fabsf(h - 9) < .37f || center(a / 35) < .061f) c = steel * .034f;
                if (h > 16) c *= .35f;
                if (h < 6.2f || fr(a / 7) < .13f) c *= .71f;
            }
            if (h > 22 && h < 39 && center(a / 19) < .39f) {
                c *= .19f + .48f * fr(h * .83f);
                if (h < 27) c += window(a, h, 93) * .69f;
            }
            if (fabsf(h - 42) < .97f) c += brass * (1.52f + .57f * fr(a * .64f));
            if (h > 27 && h < 40 && fr(a / 17) < .092f) c += steel * (.14f * fr(a * .58f));
            if (center(a / 35) < .049f || fabsf(a) < 1.61f) c *= .47f;
            if (h > 46) c = steel * (.016f + .048f * fr(a * .23f));
        }
        if (h < .48f && h > -12 && a > -48) {
            if (center(a / 7.5f) < .037f || fabsf(h + 7.9f) < .31f || fabsf(h + 11.54f) < .39f)
                c = steel * (.064f + .13f * n);
            if (h < -11.57f) c += frost * .21f;
        }
        if (fabsf(h) < 3.2f || fabsf(h - 20) < 1.74f) {
            c = steel * (h < 0 ? .14f : .047f);
            if (h < -1.7f + 1.43f * n) c += frost * (.37f + .32f * n);
            if (fabsf(h - 1.5f) < .62f) c += gold * 1.73f;
        }
    }
    if (px > -29 && h < 1 && h > -5.2f + 1.61f * rust) {
        c += frost * (.18f + .54f * sq(n)) * sm(.4f, -3, h);
    }
    return c;
}
} // namespace pier
