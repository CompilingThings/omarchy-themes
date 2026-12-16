// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 3 allowed: from the protected side, low on the avenue, looking back out
// through gate 443. The frame of light stands in the fire, the fire runs away
// on both sides, and the traffic that may pass sweeps by the camera.
#include "city.h"

// A lane converges on the avenue in the distance. It stays straight inside
// the throat of the gate, then banks past the viewer on the protected side.
static void lane(float x, float h, float turn, float lift, float width, float head, int seed) {
    Rng rng{uint32_t(seed * 109 + 5)};
    const V3 colour = mix(OKC, GREEN, seed % 2 ? .27f : .06f);
    auto point = [&](float t, float offset) {
        float bend = sq(fmaxf(0, (t - 9) / 111));
        return v3(x * (1 + t * .001f) + turn * bend, h + t * .012f + lift * bend + offset, -t);
    };
    auto trail = [&](float a, float b, float offset, float thin, float thick, V3 tint) {
        int steps = b <= 9 ? 1 : std::max(1, int(ceilf((b - a) * .55f)));
        gl(tint);
        V3 p = point(a, offset);
        float r = thin;
        for (int i = 1; i <= steps; i++) {
            float u = float(i) / steps;
            V3 q = point(mixf(a, b, u), offset);
            float radius = mixf(thin, thick, u);
            rcone(p, q, r, radius);
            p = q;
            r = radius;
        }
    };

    // A faint continuous path and the swept trails of data passing along it.
    for (int rail = -1; rail <= 1; rail++) {
        float offset = rail * 1.55f * width;
        if (rail == 0) {
            float radius = width * .24f;
            trail(-860, 9, offset, radius, radius, colour * 1.5f);
            trail(9, 165, offset, radius, radius, colour * 1.5f);
        }
        for (float t = head - rail * 11.f; t > -800;) {
            float size = width * (rail == 0 ? .74f : .20f) * (.75f + .4f * rng.f());
            float speed = 1 + fmaxf(-t * .004f, 0);
            float length = (rail == 0 ? 30 : 21) * speed;
            trail(t - length, t - 5 * speed, offset, .025f, size * .73f, colour * (rail == 0 ? 3.5f : 1.9f));
            trail(t - 4 * speed, t - 3 * speed, offset, size * .6f, size * .7f, colour * 4.5f);
            trail(t - 2.2f * speed, t, offset, size * .84f, size, colour * 6);
            gl(mix(FG, BCYA, .65f) * 11);
            sph(point(t, offset), size * 1.13f);
            t -= (34 + 24 * rng.f()) * speed;
        }
    }
}

static void build_scene() {
    city_init();
    cview(v3(-20, 9, -178), v3(20, 66, 0), 60);
    VOL_LAMP_MIN = 1e9f;
    FIRE_BASE = .38f;
    FIRE_FALL = .74f;
    FIRE_SCALE = 2.6f;
    FIRE_THICK = .45f;
    FH = 190;
    AVE_RIPPLE = .05f;
    GATE_LAMP = 1.2e4f;
    BLOOM = .37f;
    EXPOSURE = .8f;
    FIRE_I = .5f;
    FIRE_COOL = .1f;
    FIRE_EDGE = .04f;
    FIRE_FINE = .25f;
    SKYFIRE_DIR = v3(0, 0, 1);
    SKYFIRE = .6f;
    AVE_REFL = .3f;
    AVE_I = .6f;
    STREET_COL = GREEN;
    STREET_I = .02f;
    SUN_ON = true;
    SUN_DIR = norm(v3(-.4f, .5f, -.75f));
    SUN_COL = mix(CYAN, LBG, .5f) * .3f;
    SUN_SOFT = .03f;
    GATE_WASH = 3e4f;
    gate("443", .3f);
    // Diffuse light spilling back from the two high lanes onto the gate.
    lamp(v3(-42, 52, -60), OKC * 3400, v3(-.38f, .15f, 1), .18f, .72f, 7);
    lamp(v3(44, 67, -61), OKC * 4800, v3(.38f, .15f, 1), .18f, .72f, 8);
    fire_wall(6e4f, 125, 900);
    // ---------- outside, through the gate: the avenue and the dark city,
    {
        Rng R{21};
        WIN_ALT = mix(RED, MAGENTA, .5f);
        for (int iz = 0; iz < 20; iz++)
            for (int ix = -9; ix <= 9; ix++) {
                float x = ix * 46.f + (R.f() - .5f) * 8, z = 90 + iz * 46.f + (R.f() - .5f) * 8;
                float r1 = R.f(), r2 = R.f(), r3 = R.f(), r4 = R.f(), r5 = R.f();
                if (fabsf(x) < 58)
                    continue;
                float h = 26 + 110 * r1 * r1;
                Tw t;
                t.col = CONC * (.8f + .4f * r3);
                t.win = (r4 < .7f ? MAGENTA : mix(MAGENTA, RED, .5f)) * (1.6f + 2 * r5);
                t.lit = .1f + .2f * r5;
                t.detail = z < 400 ? 1 : 0;
                tower(v3(x, 0, z), 12 + 7 * r2, 12 + 7 * r3, h, iz * 100 + ix + 5000, t);
            }
        for (int k = 0; k < 10; k++)
            for (int s = -1; s <= 1; s += 2) {
                V3 q = v3(s * 38.5f, 0, 70 + k * 52.f);
                ave_post(q, 15, BMAG * .7f, k < 4 ? 600.f : 0.f);
            }
    }
    // ---------- inside: the avenue's lamp posts, the first towers of the protected city at the edges of the
    // view
    {
        const V3 gc = GATEC;
        for (int k = 0; k < 4; k++)
            for (int s = -1; s <= 1; s += 2) {
                V3 q = v3(s * 40.f, 0, -34 - k * 30.f);
                if (len(q - v3(cam.pos.x, 0, cam.pos.z)) < 16)
                    continue;
                ave_post(q, 13, gc, k < 3 ? 2500.f : 900.f);
            }
        Tw in;
        in.win = mix(GREEN, gc, .3f) * 4;
        in.lit = .34f;
        in.alt = .25f;
        in.detail = 2;
        in.beacon = gc * 20;
        in.col = CONC * 1.1f;
        WIN_ALT = gc;
        const float tx[] = {-250, 262, -200, 196, -150, 160, -300, 310},
                    tz[] = {-70, -64, -120, -130, -190, -200, -140, -150},
                    th[] = {64, 82, 120, 96, 150, 170, 150, 130};
        for (int i = 0; i < 8; i++)
            tower(v3(tx[i], 0, tz[i]), 17 + 3 * (i % 3), 16 + 2 * (i % 2), th[i], 40 + i, in);
    }
    // Four separate lanes, staggered so the brightest packets clear the sign.
    lane(10, 57, 52, -5, 1.22f, 114, 2);
    lane(-32, 43, -42, 1, .88f, 91, 3);
    lane(28, 24, 50, -2, .67f, 94, 4);
    lane(-26, 21, -31, -3, .50f, 107, 5);
    embers(1700, 900, 60, 55, .45f);
}
