// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Work in a sheared elevation. Tube coordinates run from the mouth back
// up the mountain. The visible half of a sleeve is elliptical in projection.
struct Feed {
    float x, y, size, dir, fall;
    int id;
};
static std::vector<Feed> feeds;

static V3 window(float x, float y, int id) {
    float mask = fr(x * .26f);
    float t = fr(y * .49f);
    float a = h3(floorf(x * .26f), floorf(y * .49f), id);
    if (mask < .18f || t < .35f || a < .21f) return steel * (.013f + .07f * a);
    return mix(gold, frost, sm(.88f, .96f, a)) * (.29f + sq(a) * 2.7f);
}
static V3 wet(float x, float y, float n) {
    float a = fr(x / 22), b = fr(y / 12);
    float plate = h2(floorf(x / 22), floorf(y / 12));
    float v = (.68f + .33f * n + .27f * plate);
    if (a < .012f || b < .018f)
        v *= .31f;
    else if (a < .027f || b < .041f)
        v *= 1.57f;
    if (center(a * 4) < .027f && fabsf(b - .075f) < .026f) v *= .23f;
    return mix(steel, brass, .054f * plate) * v;
}
static V3 pipe(V3 c, float x, float y, int id) {
    if (x < -86 || y < -163 || y > 153) return c;
    float u = x / .73f;
    float r = sqrtf(sq(u) + sq(y));
    float a = atan2f(y, u);
    float t = a * (.5f / PI);
    float v = fabsf(y);
    float n = fbm2(x * .194f + id * 82, y * .225f, 4);
    float streak = fbm2(.4f * x, .024f * y + id, 5);
    float bounced = sm(4, 103, y);
    float b = sqrtf(fmaxf(0, sq(92) - sq(y)));
    float s = x - .73f * b;
    if (x > 0 && v < 93) {
        float z = atan2f(y, b) * 92;
        float sky = gauss((y + 66) / 27);
        float graze = gauss((y + 72) / 4);
        float rim = sm(79, 92, v);
        float light = (.026f + .08f * sky + .096f * graze + .103f * rim) * (.75f + .52f * streak);
        c = wet(s, z, n) * light + ice * ((.048f + .091f * rim) * bounced);
        if (center(z / 43) < .098f) {
            c *= .24f;
            float line = fr(z / 43 + .5f) * 43;
            c += steel * (.2f * gauss((line - 19) / .7f));
            if (fabsf(line - 22) < .41f && fr(s / 47) > .071f) c += gold * 1.36f;
        }
        float band = fr((s + 9) / 76) * 76;
        if (band < 13) {
            c *= .28f;
            if (band < 9) c += steel * (.068f + .24f * sky) * (.45f + n);
            if (fabsf(band - 1) < .46f || fabsf(band - 6) < .48f) c += frost * (.11f + .33f * sky);
            if (center(z / 9) < .21f && band < 7) c *= .5f;
        }
        if (s < 16) c *= .18f + .82f * sm(6, 16, s);

        // Inspection gallery, conduits and amber windows along the barrel.
        if (y > -13 && y < 18) {
            float v = y + 13;
            c *= .2f + .8f * sm(16, 31, v);
            if (v < 17) c = steel * ((.026f + .051f * streak) * (.52f + .48f * fr(2 * v)));
            if (v < 1) c += frost * .48f;
            if (v > 1.5f && v < 7) c = window(s, v, id);
            if (v > 8 && v < 10) c += brass * 2.64f;
            if (v > 11 && v < 13) c += steel * .17f;
            if (center(s / 31) < .057f && v < 19) c = steel * (.019f + .094f * fr(s));
        }
        for (float j : {-53.f, 42.f, 48.f}) {
            float d = (y - j) / 2.4f;
            if (fabsf(d) < 1) {
                c = steel * (.018f + .21f * gauss((d + .51f) * 3));
                if (fr(s / 19) < .12f) c += steel * .094f;
            }
        }
    }
    // Raised clamp. The rear wall of the flange slopes away to the right.
    if (x > 0 && v < 108) {
        float q = x - .73f * sqrtf(sq(108) - sq(y));
        if (q < 15 && q >= 0) {
            c = steel * (.029f + .093f * sm(94, -95, y) + .13f * bounced) * (.5f + n);
            if (q < 1.5f || (q > 8 && q < 11)) c *= .29f;
            if (q < .46f || q > 14.3f) c += frost * (.062f + .12f * bounced);
            if (center(asinf(y / 108) * 13) < .21f) c *= .56f;
        }
    }
    if (r < 108) {
        // Bolt holes and a stepped, machined rim. Broad blue bounce under
        // the bore, stronger sky reflection on shoulders facing the pass.
        float d = fr(t * 36 + .5f) - .5f;
        float p = fr(t * 12);
        float sector = h2(floorf(t * 36 + .5f), id);
        float key = sat(.49f - .003f * y - .002f * u);
        float grain = fbm2(.24f * x + 2.1f * n, 1.63f * y, 4);
        float base = (.033f + .091f * key) * (.26f + .65f * streak + .41f * n + .55f * grain);
        c = steel * base * (.79f + .46f * sector);
        c += ice * (.13f * bounced + .11f * gauss((r - 80) / 5));
        c += frost * gauss((u + .3f * y - 31) / 8) * (.07f + .21f * n);
        if (r > 105) c *= .43f + .47f * (r - 105);
        if (r > 107 || (r > 103.7f && r < 104.4f)) c += frost * (.13f + .26f * key);
        if (r < 102 && r > 95.8f) {
            c *= .16f;
            if (fabsf(d) < .44f && r > 97 && r < 101 && sector > .067f)
                c += mix(brass, gold, sector) * (.83f + 2.21f * sector + 1.41f * sm(97, 100, r));
            if (fabsf(d) < .15f && r > 98 && r < 99) c += gold * .8f;
        }
        if (fabsf(d) > .473f && r > 86) c *= .14f;
        if (r < 95 && r > 86) {
            float dist = sqrtf(sq(d * 16) + sq(r - 91));
            if (dist < 2.3f) c *= .22f;
            if (dist < 1.72f)
                c = steel * (.031f + .18f * sm(-1.4f, 1.4f, (r - 91) * sinf(-a) - d * 16 * cosf(a)));
            if (dist < .74f) c *= .36f;
            if (center(t * 6) < .028f && fabsf(r - 92) < 2.6f) c += steel * (.13f * fr(r));
        }
        if (r > 86 && r < 95) {
            if (fabsf(r - 94.5f) < .22f) c += frost * .22f;
            if (fabsf(r - 92) < 1 && fabsf(fabsf(d) - .31f) < .039f) c *= .13f;
            if (fabsf(r - 89) < 1.6f && center(t * 6) < .021f) c += brass * (.28f + 1.47f * fr(d * 6));
        }
        if (r < 87) {
            c = steel * (.018f + .08f * fr((r - 80) / 4)) + ice * (.11f + .36f * bounced);
            if (r > 85.5f) c += frost * (.29f * key);
            if (r < 83.7f && r > 82.6f && p > .069f) c += ice * 1.57f;
        }
        if (r < 79) {
            float h = u + sqrtf(fmaxf(0, 79 * 79 - y * y));
            float depth = sm(2, 111, h);
            float theta = asinf(y / 79);
            float groove = fr(theta * 14);
            float shadow = gauss((h - 21) / 19);
            c = steel * (.008f + .032f * n) + ice * ((.03f + .19f * n) * shadow);
            c += ice * (.21f * gauss((r - 78) / 4));
            if (groove < .37f) c *= .31f;
            if (groove > .94f) c += ice * .24f;
            float ring = fr((h + 14) / 34);
            if (ring < .17f) {
                c = abyss * (.17f + .29f * ring);
                if (ring < .052f && fr(theta * 6) > .21f) c += ice * (1.57f - .71f * depth);
            }
            c *= .27f + .73f * sm(131, 2, h);
            c += frost *
                 (gauss((y + 14 - 24 * sm(.12f, .82f, h1(id + 43)) * (id != 0)) / 16) * (.26f + .22f * n));
            c += ice * (.18f * gauss((y + 14) / 29));
        }
    }
    // Rime builds on top of the rim. Thawing runnels freeze into icicles.
    if (y < -20 && x > -80) {
        float cover = fbm2(.062f * x, 3 + id, 5);
        float top = -sqrtf(fmaxf(0, sq(109) - sq(u)));
        if (x > 0) top = fminf(top, -93.f);
        float h = y - top + (2.2f + 6 * cover + .83f * n) * sm(-79, -42, x);
        float far = 6 + 8 * cover + 2 * streak;
        float melt = sm(-78, -49, x) * sm(-32, -80, y);
        float grain = fbm2(.73f * x, .78f * y, 4);
        float g = h / far;
        if (h > 0 && h < far) {
            float l = (.27f + .94f * n) * (.23f + .62f * sm(1, 0, g) + .18f * grain);
            V3 snow = mix(steel, frost, .63f) * l + BRIGHT_FOREGROUND * (.23f * gauss((g - .18f) / .21f));
            c = mix(c, snow, melt);
        }
        for (int j = 0; j < 2; j++) {
            float seed = x * (j ? .94f : .34f) + 37 * j;
            float r = h2(floorf(seed), id + 39);
            float q = h2(floorf(seed), id + 73);
            float drip = (h - far + 2.3f) / (2 + 24 * sq(q) * (.46f + .74f * r) * (j ? .4f : 1.f));
            float shaft = fr(seed) - .5f + (r - .5f) * .33f + .047f * drip;
            if (drip <= 0 || drip >= 1 || q < .37f) continue;
            float width = (.15f + .17f * r) * powf(1 - drip, 1.41f);
            if (fabsf(shaft) < width) {
                V3 glaze =
                    mix(steel, frost, r) * (.32f + .74f * gauss((shaft + .46f * width) * 14) + .39f * grain);
                c = mix(c, glaze, (.21f + .73f * sq(q)) * melt * sm(0, .16f, drip + .048f));
            }
        }
    }
    return c;
}

// Aqueduct chain. The reciprocal of distance from the vanishing point
// counts spans. Every bay narrows and lowers as it nears the pass.
static V3 arcade(float x, float y, V3 c) {
    bool east = x > 375;
    float k = east ? (x - 382) / 373 : (365 - x) / 297;
    if (k < .05f) return c;
    float u = (1 / k - 1) / (east ? .79f : .40f);
    int id = floorf(u + .5f);
    float v = (y - 296) / k;
    float a = fr(u + .5f) - .5f;
    float d = fabsf(a);

    float n = fbm2(x * .19f, y * .28f, 5);
    float q = fbm2(.27f * x, .019f * y, 5);
    V3 col = c;
    float top = east ? -159 + 43 * sm(1, 1.53f, k) : -184;
    float deck = v - top;
    float wall = v - (east ? -41 : -24);
    float radial = sqrtf(sq((.5f - d) / .36f) + sq(fminf(0, wall - 44) / 44));
    if (deck > 0 && radial > .99f && v < 159) {
        float t = .41f + q * .76f + n * .43f;
        col = wet(a * 128, v, n) * (.034f * t);
        col += ice * (.057f * sm(37, 119, v) * (.4f + .76f * q));
        if (radial < 1.29f) {
            col *= .25f + .67f * sm(1, 1.29f, radial);
            if (radial < 1.10f && a < 0) col += ice * (.072f * t);
            if (fabsf(radial - 1.13f) < .018f || fabsf(radial - 1.22f) < .01f) col += steel * .17f;
            if (radial < 1.084f && fr(wall * .16f) > .41f) col *= .73f;
        }
        float rib = d - .126f - .026f * sm(72, 139, v);
        if (rib < 0) {
            col *= 1.34f;
            if (a < -.098f) col += ice * .077f;
            if (a > .083f) col *= .29f;
            if (d < .05f) {
                col *= .3f;
                if (d < .037f) col += steel * (.048f + .12f * fr(a * 36));
                if (d < .008f && fr((v - 7) / 19) > .18f) col += brass * .96f;
            }
            if (fabsf(v - 81) < 3 || fabsf(v - 37) < 1.6f) col = steel * (.18f * n);
            if (d > .059f && d < .072f) {
                col = steel * (.014f + .097f * fr(v * .67f));
                if (fr(v * .07f) < .19f) col += frost * .21f;
            }
            if (v > 81) {
                float level = fr((v - 81) / 9);
                col *= .56f + .44f * sm(1, 0, level);
                if (level < .1f && d < .073f) col += steel * .27f;
            }
        }
        if (wall < 7 && wall > -13) {
            col = steel * (.016f + .052f * q);
            if (wall < -11) col += frost * .22f;
            if (wall < -8 && wall > -9.5f) col += brass * 1.35f;
            if (wall < -1 && wall > -6 && d > .19f && d < .47f) col = window(u * 137, wall, 83);
            if (wall > 2) col *= .4f;
        }
        if (wall < -12 && wall > -16 && center(u * 8) < .068f) col += gold * 2.3f;
        // Pairs of pipes feed a broad glowing open channel.
        if (deck < 41) {
            float r = fr(deck / 8);
            col = steel * (.014f + .14f * gauss((r - .31f) / .21f));
            if (deck < 18) {
                col = ice * (.13f + .12f * n);
                if (deck < 11) {
                    float lane = deck + 2.3f * (q - .48f) + 1.26f * (n - .49f);
                    float g = fbm2(u * 4.8f, .48f * lane, 4);
                    col += ice * (.27f + .91f * g + .61f * fr(lane * .49f));
                    col += frost * (.81f * gauss((g - .48f) * 37) + .25f * gauss((lane - 5.4f) / 1.4f));
                    float s = fr(u * 5.6f + floorf(lane * .4f) * .71f);
                    col += frost * (3.16f * gauss((s - .78f) / .094f) * gauss((fr(lane * .4f) - .5f) * 4));
                }
                if (deck < 2.6f * n + 1.1f) col += frost * (1.48f + sq(q));
                if (deck > 13) col *= .34f;
            }
            if (center(u * 3) < .063f) col = steel * (.025f + .15f * fr(u * 3 + .5f));
            if (fabsf(deck - 11.5f) < .62f) col += frost * .37f;
            if (fabsf(deck - 19.3f) < .88f) col += gold * 1.2f;
        }
        float lamp = (d - .29f) * 125;
        if (deck > 41 && deck < 109 && d > .16f) {
            col += brass * (.37f * gauss(lamp / (1.6f + .23f * (deck - 41))) * gauss((deck - 41) / 31) * t);
            if (deck < 44 && fabsf(lamp) < 1.6f) col += gold * 6;
            if (deck < 45 && fabsf(lamp) > 1.6f && fabsf(lamp) < 2.41f) col = steel * .12f;
            if (deck > 45 && center(a * 11) < .057f) col *= .61f;
        }
    }
    if (deck < 1 && deck > -11) {
        if (deck < -9 || center(u * 16) < .061f || fabsf(deck + 5) < .37f || fabsf(deck + 2.5f) < .22f)
            col = steel * (.026f + .082f * n);
        if (deck < -10) col += frost * .27f;
        if (center(u * 5) < .042f && deck < -8) col += gold * 5.2f;
    }
    // Hoist houses with observation windows, marker lights and antennae.
    if (deck < 36 && deck > -99 && d < .22f) {
        float house = (id % 3 == 1 ? -51 : -32) - 8 * h1(id + 34);
        float dy = deck - house;
        float dx = a * 135;
        float p = fabsf(dx);
        float h = p - 11 - .046f * dy;
        if (dy > 0 && h < 1) {
            col = wet(dx, dy, n) * (.084f + .078f * q);
            if (dx > 7) col *= .42f;
            if (dy > 2 && dy < 12 && p < 8) col = window(dx, dy, id) * 1.82f;
            if (dy > 13 && dy < 15) col = brass * 2.36f;
            if (dy > 17 && p < 7) col *= .33f + .34f * fr(dy * .81f);
            if (h > -1.7f && dx < 0) col += frost * .22f;
            if (p < 1 && dy > 20) col += ice * .76f;
        }
        if ((fabsf(dy - 14) < 1.8f || fabsf(dy) < 2.7f) && p < 15) {
            col = steel * (.078f + .1f * fr(dy * .52f));
            if (dy < -1.6f) col += frost * .47f;
            if (fabsf(dy - 13) < .71f) col += gold * .78f;
        }
        if (dy < 0 && dy > -30) {
            if ((p < 4 && dy > -10) || (p < 7 && dy > -5)) col = steel * .058f;
            if (fabsf(dx + 2) < .37f || (fabsf(dx - 4) < .24f && dy > -16)) col = steel * .016f;
            if (dy > -23 && dy < -18 && fabsf(dx + 2) < .7f) col = steel * .037f;
            col += signal * (5 * gauss((dx + 2) / 1.02f) * gauss((dy + 29) / 1.6f));
        }
    }
    float fog = (.042f + .78f * sm(.78f, .043f, k)) * (.65f + .7f * n);
    if (col.x != c.x) c = mix(col, mix(steel * .13f, frost * .195f, sm(.68f, .05f, k)), sat(fog));
    return c;
}

static V3 generators(float x, float y, V3 c) {
    if (x < 190 || x > 517 || y < 164 || y > 313) return c;
    float alt = 294 - y;
    for (int i = 0; i < 3; i++) {
        float u = (x + 57 * i) / (5 + 4.1f * i);
        float r = h2(floorf(u), i);
        float s = h2(741, floorf(u));
        float d = fabsf(fr(u) - .5f);
        float h = (8 + 62 * sq(r)) * (1 + .19f * i) *
                  (.4f + .58f * gauss(((floorf(u) + .5f) * (5 + 4.1f * i) - 57 * i - 343) / 112));
        if (alt > 0 && alt < h && d < .22f + .24f * s) {
            V3 block = steel * (.059f + .078f * s);
            if (alt < h - 3 && d < .31f) block += window(x * 3.2f, y * 1.7f, 83 + i) * 1.16f;
            if (alt > h - 2) block += frost * .21f;
            c = mix(block, c, .86f - .193f * i);
        }
        if (r > .71f && d < .22f && alt > h - 3) {
            float antenna = 6 + 11 * s;
            float v = alt - h;
            if (v < 2 || (v < 5 && d < .14f) || (v < antenna && d < .024f)) c = mix(c, steel * .093f, .49f);
            if (v > 1 && v < 2) c += gold * .44f;
            c += signal * (2.54f * gauss((v - antenna) / 1.03f) * gauss(d / .061f));
        }
    }
    return c;
}

static float shore(float x) { return 304 + .33f * fabsf(x - 372) + 4.8f * (fbm2(x * .16f, 41, 4) - .5f); }
static void stations() {
    for (int i = 19; i >= 0; i--) {
        float k = 1 / (1 + .99f * i);
        float lift = i == 0 ? 132 : (i % 3 == 1 ? 187 : 113 + 29 * h1(i));
        float scale = i == 0 ? 1 : i % 3 == 1 ? .67f : .89f;
        feeds.push_back({382 + 373 * k, 296 - lift * k, k * scale, 1, (lift + 90) / scale, i});
        if (i % 3 == 1) feeds.push_back({382 + 358 * k, 296 - 25 * k, k * .54f, 1, 211, i + 50});
        k = 1 / (1 + .515f * i);
        lift = i == 0 ? 81 : i % 3 == 1 ? 48 : 75 + 19 * h1(53 + i);
        scale = i % 3 == 1 ? .36f : .47f;
        feeds.push_back({365 - 297 * k, 296 - lift * k, k * scale, -1, (lift + 81) / scale, i + 21});
    }
#pragma omp parallel for
    for (int j = 0; j < pass::H; j++)
        for (int i = 0; i < pass::W; i++) {
            float x = float(i) / pass::S, y = float(j) / pass::S;
            auto &c = pass::backdrop.p[i + j * pass::W];
            c = generators(x, y, c);
            c = arcade(x, y, c);
        }
}
