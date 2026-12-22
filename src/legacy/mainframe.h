// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "decor.h"
static void ring(V3 c, float r, float t, int n = 96) {
    V3 prev = c + RIGHT * r;
    for (int i = 1; i <= n; i++) {
        float a = i * (2 * PI / n);
        V3 p = c + v3(cosf(a), sinf(a), 0) * r;
        rcone(prev, p, t, t);
        prev = p;
    }
}
static void spool(V3 c, bool full) {
    auto disc = [&](float r, float z, float d) { cyl(c + FRONT * z, c + FRONT * (z + d), r); };
    auto polar = [&](float a, float r, float z) { return c + v3(cosf(a) * r, sinf(a) * r, -z); };
    paint(DARK * .33f);
    disc(1.79, 0, .42);
    paint(BRASS);
    disc(1.66, .42, .04);
    pen(REEL, DARK);
    penEmis = AMBER * 1.9f;
    disc(1.61, .46, .01);
    paint(DARK * .35f);
    disc(full ? 1.32f : .95f, .47, .15);
    for (int i = 0; i < (full ? 26 : 14); i++) {
        paint(i % 6 == 2 ? BRASS : DARK);
        ring(c + FRONT * .62f, .55f + i * .031f, .011f);
    }
    paint(IVORY);
    disc(.57, .63, .11);
    ring(c + FRONT * .685f, 1.66, .069);
    lit(AMBER, 13);
    ring(c + FRONT * .722f, 1.58, .045);
    ring(c + FRONT * .719f, .55, .032);
    for (int i = 0; i < 3; i++) {
        float a = i * 2 * PI / 3 + (full ? .46f : -.22f);
        paint(IVORY);
        beam(polar(a, .3, .66), polar(a, 1.66, .66), .178, .07);
        paint(BRASS);
        beam(polar(a, .54, .739), polar(a, 1.52, .739), .046, .018);
        lit(AMBER, 2);
        beam(polar(a, .91, .76), polar(a, 1.42, .76), .021, .01);
    }
    paint(STEEL);
    disc(.4, .74, .07);
    paint(BRASS);
    disc(.27, .81, .035);
    paint(IVORY);
    disc(.19, .85, .02);
    paint(DARK);
    disc(.08, .87, .01);
    for (int i = 0; i < 9; i++) {
        float a = i * 2 * PI / 9 + .23f;
        paint(BRASS);
        cyl(polar(a, .33, .8), polar(a, .33, .84), .036);
        paint(IVORY);
        cyl(polar(a, .33, .84), polar(a, .33, .86), .024);
    }
    paint(BRASS);
    ring(c + FRONT * .74, .508, .021);
    for (int i = 0; i < 40; i++) {
        float a = i * PI / 20;
        if (i % 5 == 0)
            lit(HOT, 2.8);
        else
            paint(IVORY);
        cyl(polar(a, 1.705, .43), polar(a, 1.705, .57), i % 5 ? .015 : .035);
    }
    lamp(c + FRONT * 1.53f, HOT * 1.6, .35f);
}
static void mainframe() {
    size_t start = prims.size(), l0 = lights.size();
    paint(DARK);
    box({0, .33, 1.4}, {5.6, .65, 2.6});
    for (int i = 0; i < 3; i++) {
        paint(i % 2 ? STEEL : DARK);
        box({0, .88f + i * .09f, 1.25}, {5.79f - i * .15f, .052f, 2.8f - i * .13f});
        lit(HOT, .95);
        box({0, .82f + i * .09f, -1.555f + i * .13f}, {5.67f - i * .15f, .012, .01});
    }
    paint(IVORY);
    box({0, 4.8, 1.86}, {4.36, 3.77, 1.86});
    paint(STEEL);
    box({0, 4.76, .05}, {4.22, 3.61, .22});
    paint(DARK * .23f);
    box({0, 5.87, .0}, {4.06, 2.33, .2});
    paint(IVORY);
    box({0, 8.57, 1.62}, {4.57, .225, 2.04});
    paint(DARK);
    box({0, 8.8, 1.77}, {4.4, .07, 1.91});
    lit(HOT, 5);
    box({0, 8.34, -.4}, {4.38, .028, .019});
    for (int side : {-1, 1}) {
        paint(IVORY);
        box({side * 4.28f, 4.76, .0f}, {.19, 3.59, .42});
        paint(DARK);
        box({side * 4.27f, 4.76, -.41f}, {.125, 3.5, .027});
        for (int i = 0; i < 48; i++) {
            if (i < 3 || i >= 42 || i % 9 == 3)
                lit(AMBER, 2);
            else
                paint(BRASS);
            box({side * 4.27f, 1.36f + i * .144f, -.45f}, {.093, .032, .025});
        }
        spool({1.976f * side, 6.22f, -.19f}, side == 1);
        paint(STEEL);
        box({side * 4.88f, 3.32, 1.76}, {.49, 2.43, 1.47});
        paint(DARK);
        box({side * 4.88f, 3.32, .31}, {.425, 2.22, .075});
        for (int i = 0; i < 29; i++) {
            if (i % 7 == 0)
                lit(HOT, 4);
            else
                paint(STEEL);
            box({side * 4.88f, 1.32f + i * .142f, .236f}, {.38, .034, .055});
        }
        // Read heads and guide rollers
        for (int i = 0; i < 3; i++) {
            V3 q = v3(side * (1.02f + i * 1.1f), 4.03f + .22f * (i % 2), -.19);
            paint(BRASS);
            cyl(q, q + FRONT * .55, .23);
            paint(DARK);
            cyl(q + FRONT * .55, q + FRONT * .59, .145);
            lit(AMBER, 2);
            cyl(q + FRONT * .59, q + FRONT * .6, .072);
        }
    }
    paint(BRASS);
    penEmis = HOT * .14f;
    wire({-3.55, 5.86, -.71}, {-3.6, 3.16, -.71}, {-2, 4.2, -.71}, {-1, 3.81, -.71}, .045);
    wire({3.55, 5.86, -.71}, {3.6, 3.16, -.71}, {2, 4.2, -.71}, {1, 3.81, -.71}, .045);
    beam({-1, 3.81, -.71}, {1, 3.81, -.71}, .045, .046);
    paint(DARK);
    box({0, 4, -.48}, {.6, .42, .37});
    for (int k = 0; k < 9; k++) {
        paint(STEEL);
        box({0, 4.44f + k * .06f, -.3f}, {.215, .014, .066});
    }
    run_state();
    // Alternating groups of small lamps recessed in the case
    paint(DARK * .4f);
    box({0, 2.38, -.22}, {4.05, 1.03, .077});
    for (int i = 0; i < 5; i++) {
        float x = (i - 2) * 1.58f;
        paint(STEEL);
        box({x, 2.8, -.295}, {.758, .475, .062});
        paint(DARK);
        box({x, 2.8, -.355}, {.73, .436, .039});
        for (int j = 0; j < 10; j++) {
            float px = x + (j - 4.5f) * .142f;
            for (int k = 0; k < 5; k++) {
                if (roll() < .54)
                    lit(k % 3 == 1 ? AMBER : HOT, roll(2, 12));
                else
                    paint(BROWN);
                box({px, 2.49f + k * .146f, -.406f}, {.051, .048, .027});
            }
            paint(j % 5 ? IVORY : ORANGE);
            box({px, 2.04f, -.39f}, {.061, .105, .102});
            if (j % 2 == 0) {
                if (roll() < .48)
                    lit(HOT, 4);
                else
                    paint(BRASS);
                box({px + .07f, 1.69, -.34}, {.112, .08, .03});
            }
        }
        lamp({x, 2.66, -1.15}, HOT * 1.48, .2f);
    }
    paint(IVORY);
    box({0, 2.236, -.37}, {4.11, .03, .31});
    paint(STEEL);
    box({0, 3.47, -.35}, {4.09, .06, .28});
    lit(AMBER, 3);
    box({0, 3.431, -.63}, {4.01, .027, .01});
    for (int i = 0; i < 22; i++) {
        float x = roll(-3.95, 3.95);
        paint(i % 4 ? DARK : BROWN);
        wire({x, 1.46, -.32}, {x, 1.51, -1.44}, {x + roll(-1, 1), .22, -.92}, {x + roll(-2, 2), .22, -3},
             roll(.035, .095));
    }
    // Rain through the roof has turned the top into a nursery.
    for (int k = 0; k < 95; k++) {
        float x = roll(-4.5f, 4.5f);
        V3 c = {x, 8.78f, roll(-.2f, .9f)};
        float s = roll(.18f, .85f) * (.52f + .5f * sq(sinf(x * .98f + 1)));
        pen(STONE, MOSS);
        ell(c, v3(1, .5, 1) * s);
        shrub(c + UP * .23f, s * 1.28f, 25);
        if (k % 5 == 0) garland({x, 8.81f, -.44f}, roll(.52, 2.12), .099f);
        if (k % 8 == 0) fern(c, s * 1.69f);
    }
    for (int side : {-1, 1}) {
        for (int k = 0; k < 19; k++) {
            V3 c = {side * roll(4.4f, 5.5f), 5.72f, roll(.2f, 1.5f)};
            shrub(c, roll(.18, .75));
            if (k % 3 == 0) garland({c.x, c.y, .11f}, roll(1, 3), .12f);
        }
    }
    details();
    rotY(start, {}, .48);
    rotY_lights(l0, {}, .48);
    V3 translate = {-2.46, 0, 24.1};
    move(start, translate);
    for (size_t i = l0; i < lights.size(); i++)
        lights[i].pos += translate;
}
