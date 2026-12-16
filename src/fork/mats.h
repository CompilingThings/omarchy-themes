// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Materials for the forest and the water's edge.
#pragma once
#include "engine.h"
#include "palette.h"

static const V3 BG = BACKGROUND, DBG = DARK_BACKGROUND, LBG = LIGHTER_BACKGROUND, FG = FOREGROUND,
                DFG = DARK_FOREGROUND;
static const V3 BYEL = BRIGHT_YELLOW, BRED = BRIGHT_RED, BBLU = BRIGHT_BLUE, BMAG = BRIGHT_MAGENTA,
                BCYA = BRIGHT_CYAN;
static const V3 STONE = mix(MUTED, BLUE, .22f) * .40f, UP = {0, 1, 0};
enum { M_PLAIN, M_GLOW, M_BLOCK, M_PINE };

static void needles(const Prim &pr, V3 p, Surf &s) {
    float nd = .55f + .9f * fbm3(p * 5.f + v3(pr.seed, 0, 0), 3);
    s.alb = pr.col * nd;
    s.rough = .9f;
    s.refl = 0;
    V3 bump = v3(n3(p * 9.f) - .5f, .5f * (n3(p * 9.f + v3(3, 3, 3)) - .5f), n3(p * 9.f + v3(7, 1, 2)) - .5f);
    s.n = norm(s.n + bump * .8f);
}

// Sample the strata in world space so that they wrap over the hull edges.
static void stone(const Prim &pr, V3 p, float footprint, Surf &s) {
    float fine = sm(.085f, .013f, footprint);
    float mottling = fbm3(p * 1.6f + v3(pr.seed * .37f, 0, 0), 4);
    float band = fbm2(.57f * p.x + .82f * p.z, 4 * p.y + mottling * 1.3f, 3);
    float tone = .78f + .44f * h1(pr.seed * 7u + 1u);
    s.alb = pr.col * (tone * (.68f + .6f * mottling) * (.76f + .5f * band));
    if (fine > 0) {
        V3 bump = v3(n3(p * 8.f) - .5f, n3(p * 8.f + v3(7, 3, 1)) - .5f, n3(p * 8.f + v3(2, 9, 5)) - .5f);
        s.n = norm(s.n + bump * (.32f * fine));
    }
    s.rough = .8f;
    s.refl = .01f;
}
