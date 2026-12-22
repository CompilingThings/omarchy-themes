// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static void cast(V3 tone, float smooth = .32f) {
    pen(BRONZE, tone, .0015f, smooth);
}
static void hoop(V3 c, float r, float thick, int count) {
    V3 last = c + RIGHT * r;
    for (int j = 1; j <= count; ++j) {
        V3 p = c + radial(j * (2 * PI / count)) * r;
        rcone(last, p, thick, thick);
        last = p;
    }
}

// The heater is folded back upon itself on a set of radial supports.
// A wire control grid and a spring-loaded cathode pass up the centre.
static void valve(V3 c, float r, float power, int bights) {
    valves.push_back({c, r, power});
    int near = power > .9f;
    int res = near ? 192 : 96;
    auto loc = [&](float a, float w, float y) { return c + (radial(a) * w + UP * y) * r; };
    auto barrel = [&](float y, float h, float w) { cyl(c + UP * (y * r), c + UP * ((y + h) * r), w * r); };
    auto rim = [&](float y, float w, float t) { hoop(c + UP * (r * y), r * w, r * t, res); };

    cast(DARK * .53f);
    barrel(-1, 1.09f, 1.014f);
    cast(COPPER * .5f);
    barrel(-.48f, .24f, 1.105f);
    cast(BRASS);
    rim(-.484f, 1.07f, .044f);
    rim(-.265f, 1.1f, .023f);
    paint(DARK * .74f);
    barrel(-.16f, .31f, 1.058f);
    cast(COPPER, .11f);
    barrel(-.13f, .245f, 1.071f);
    cast(BRASS, .09f);
    rim(-.1f, 1.073f, .02f);
    rim(.125f, 1.038f, .037f);
    lit(EMBER, 2.64f * power);
    rim(-.19f, 1.018f, .016f);
    rim(.157f, 1.005f, .006f);

    for (int i = 0; i < 52; i++) {
        float a = i * (2 * PI / 52);
        cast(i % 4 ? STEEL : COPPER);
        V3 p = loc(a, 1.125f, -.36f);
        boxY(p, {r * .033f, r * .093f, r * .022f}, a);
        if (i % 2) {
            cast(BRASS);
            cyl(loc(a, 1.052f, .012f), loc(a, 1.108f, .012f), r * .038f);
            cast(DARK);
            cyl(loc(a, 1.107f, .012f), loc(a, 1.113f, .012f), r * .022f);
        } else {
            paint(DARK * .2f);
            boxY(loc(a, 1.072f, .018f), {r * .006f, r * .051f, r * .062f}, a);
            for (int j = -1; j <= 1; j++) {
                if ((j + i) % 3)
                    lit(AMBER, power * roll(.85f, 3.17f));
                else
                    cast(BRASS);
                boxY(loc(a + j * .037f, 1.079f, .016f), {r * .003f, r * .03f, r * .009f}, a);
            }
        }
    }
    paint(DARK);
    barrel(.1f, .065f, .981f);
    paint(IVORY);
    barrel(.163f, .052f, .74f);
    cast(STEEL);
    barrel(.211f, .18f, .26f);
    cast(BRASS);
    rim(.21f, .58f, .018f);
    rim(.172f, .884f, .016f);
    paint(DARK);
    barrel(.339f, .13f, .55f);
    barrel(2.55f, .083f, .635f);
    cast(COPPER, .105f);
    rim(.33f, .544f, .022f);
    rim(.477f, .529f, .016f);
    rim(2.54f, .632f, .019f);
    rim(2.635f, .605f, .027f);
    cast(BRASS);
    barrel(2.605f, .124f, .247f);
    for (int j = 0; j < 7; j++) {
        cast(j % 2 ? COPPER : STEEL);
        barrel(2.71f + j * .073f, .075f, j % 2 ? .209f : .15f);
    }
    cast(DARK);
    barrel(3.2f, .27f, .134f);
    cast(COPPER);
    barrel(3.302f, .065f, .255f);
    cast(BRASS);
    rim(3.336f, .261f, .022f);
    lit(EMBER, power * 2.2f);
    rim(3.391f, .134f, .009f);
    paint(DARK);
    V3 tip = c + UP * (3.446f * r);
    V3 hanger = {c.x + 2.5f, 15, c.z - 1.4f};
    for (int k = -1; k < 2; k++) {
        V3 shift = RIGHT * (k * r * .041f);
        wire(tip + shift, tip + UP * 1.5f + shift, hanger - UP * 3 + shift * 4, hanger + shift * 4,
             r * (k == 0 ? .031f : .018f), 42);
    }

    lit(EMBER, power * 3.24f);
    barrel(.42f, 2.11f, .117f);
    for (int j = 0; j < 39; j++) {
        cast(COPPER);
        float y = .48f + j * .054f;
        barrel(y, .019f, .149f);
    }
    for (int i = 0; i < bights; i++) {
        float a = i * (2 * PI / bights) - .93f;
        V3 p = loc(a, .25f, .43f);
        cast(COPPER);
        cyl(p, loc(a, .25f, 2.59f), .016f * r);
        for (int k : {-1, 1}) {
            float phi = a + k * .212f;
            cast(BRASS);
            cyl(loc(phi, .457f, .176f), loc(phi, .457f, .493f), r * .029f);
            paint(IVORY);
            cyl(loc(phi, .457f, .214f), loc(phi, .457f, .29f), r * .047f);
        }
        cast(STEEL);
        cyl(loc(a, .469f, 2.141f), loc(a, .469f, 2.581f), r * .017f);
        cast(BRASS);
        cyl(loc(a, .469f, 2.347f), loc(a, .469f, 2.599f), r * .042f);

        // A little refractory hook where the hairpin turns.
        float h = 2.29f - (i % 2) * .14f;
        V3 hook = loc(a + .18f, .435f, h);
        cast(COPPER);
        V3 jaw = loc(a, .469f, 2.242f);
        wire(jaw, jaw - UP * .26f, hook - radial(a) * .08f, hook, .012f * r);
        cast(BRASS);
        sph(hook, .031f * r);

        V3 prev = {};
        int n = near ? 180 : 90;
        float heat = power * roll(.92f, 1.14f);
        for (int j = 0; j <= n; ++j) {
            float angle = PI * j / n, s = sinf(angle);
            float t = 1 - powf(1 - s, .72f);
            float bend = cosf(angle);
            float phi = a + .18f * t + bend * (.212f + .11f * s);
            float w = .457f + .245f * sinf(t * PI) - .025f * t;
            V3 q = loc(phi, w, .48f + (h - .48f) * t);
            if (j > 0) {
                float core = sm(.14f, .68f, s) * sm(1.05f, .94f, s);
                V3 tungsten = mix(HOT, SUN, .28f * core * power);
                float energy = 1.14f + 3.96f * sm(0, .33f, s) + 6.17f * core;
                lit(tungsten, heat * energy);
                rcone(prev, q, .014f * r, .014f * r);
            }
            prev = q;
        }
    }
    // The grid's brass end rings and the finer windings in between.
    cast(BRASS);
    rim(.56f, .842f, .013f);
    rim(2.423f, .842f, .014f);
    for (int i = 0; i < 18; i++) {
        float h = .575f + i * .108f;
        cast(COPPER, .12f);
        penEmis = HOT * power * (.04f + .18f * sinf(i * .19f));
        rim(h, .837f, .0036f);
    }
    for (int i = 0; i < 4; ++i) {
        float a = i * PI * .5f + .42f;
        cast(DARK);
        cyl(loc(a, .848f, .18f), loc(a, .848f, 2.59f), .022f * r);
        cast(BRASS);
        cyl(loc(a, .848f, 2.58f), loc(a, .51f, 2.58f), .018f * r);
        for (float h : {.55f, 2.42f})
            cyl(loc(a, .848f, h - .085f), loc(a, .848f, h + .085f), .038f * r);
    }
    // Extended sources for the soft orange shadows of the heater.
    for (int i = 0; i < 3; i++) {
        float a = i * 2 * PI / 3 - 1.76f;
        lamp(loc(a, .55f, 1.31f + .21f * i), EMBER * (sq(r) * power * 8), r * .29f);
    }
}
