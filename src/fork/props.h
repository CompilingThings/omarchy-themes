// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Trees on the slopes and fractured boulders along the water.
#pragma once
#include "pass.h"

static void pine(V3 p, float h, uint32_t seed, float lean = 0, bool detail = true) {
    Rng R{seed * 9781u + 5u};
    V3 axis = v3(lean, 1, 0);
    pen(M_PLAIN, mix(BROWN, BG, .5f) * .25f, 0, .8f);
    rcone(p - UP * .4f, p + axis * (h * .6f), h * .022f + .03f, .03f);
    V3 gc = mix(mix(BLUE, MUTED, .5f), BG, .5f) * (.26f + .12f * R.f());
    pen(M_PINE, gc, 0, .9f);
    if (!detail) {
        penSeed = seed;
        float width = h * (.105f + .048f * R.f());
        for (int k = 0; k < 7; k++) {
            float f = .14f + .126f * k, r = width * (1.1f - f);
            float a = 2.4f * k + R.f();
            V3 d = v3(cosf(a), 0, sinf(a));
            V3 centre = p + axis * (h * f);
            rcone(centre + d * (r * .14f), centre + axis * (.195f * h), r * .83f, r * .12f);
            if (k < 5) {
                rcone(centre + UP * (r * .48f), centre + d * r * 1.31f - UP * (r * .28f), r * .55f, r * .08f);
                rcone(centre + UP * (r * .29f), centre - d * r * 1.16f - UP * (r * .33f), r * .53f, r * .11f);
            }
        }
        return;
    }
    // Build each tier from a central crown and drooping lateral boughs.
    int tiers = 7 + int(h * .6f);
    for (int k = 0; k < tiers; k++) {
        float f = .13f + .81f * k / tiers;
        float r = h * .19f * (1.06f - f) * (.85f + .3f * R.f()) + .05f;
        V3 centre = p + axis * (h * f);
        penSeed = seed * 17 + k;
        rcone(centre + v3((R.f() - .5f) * .1f, r * .05f, (R.f() - .5f) * .1f), centre + UP * (r * .95f),
              r * .5f, r * .08f);
        int branches = 7 + int(r * 3);
        for (int q = 0; q < branches; q++) {
            float a = q * 2 * PI / branches + k * .7f + R.f() * .5f;
            float length = r * (1.0f + .3f * R.f());
            V3 d = v3(cosf(a), 0, sinf(a));
            rcone(centre + (UP + d) * (r * .2f), centre - UP * (r * .3f) + d * length, r * .24f,
                  .04f + r * .05f);
        }
    }
    rcone(p + axis * (h * .9f), p + axis * (h * 1.06f), .09f, .015f);
}

static void boulder(V3 p, float s, uint32_t seed) {
    Rng R{seed * 31u + 9u};
    V3 pts[10];
    for (V3 &q : pts)
        q = p + v3((R.f() - .5f) * 2.2f * s, (R.f() - .25f) * 1.3f * s, (R.f() - .5f) * 2.2f * s);
    penSeed = seed;
    pen(M_BLOCK, STONE * (.8f + .3f * R.f()), .01f, .8f);
    hull(pts, 10);
}
