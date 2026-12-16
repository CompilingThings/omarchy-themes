// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 3 home. Look up from the edge of the branch into the open reading room.
#include "grove.h"

static void home_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == dwellings::FINISH) {
        // Fine wood grain follows the long direction of each board. Bevels
        // around the sawn edges catch a small reflection from the cave.
        V3 q = p;
        if (pr.type == BOX) {
            V3 axes[] = {pr.U, pr.Vv, pr.Wv};
            int i = h.face % 3;
            float bevel = fminf(.048f, .32f * fminf(axis(pr.h, (i + 1) % 3), axis(pr.h, (i + 2) % 3)));
            for (int j = 0; j < 3; j++)
                if (i != j) {
                    float x = axis(h.lp, j), k = sm(bevel, 0, axis(pr.h, j) - fabsf(x));
                    s.n += axes[j] * copysignf(k, x);
                }
            s.n = norm(s.n);
            q = h.lp + v3(h1(pr.seed), h2(21, pr.seed), 0) * 15;
            int k = pr.h.x > pr.h.y ? (pr.h.x > pr.h.z ? 0 : 2) : (pr.h.y > pr.h.z ? 1 : 2);
            q = q * (k == 0 ? v3(.15f, 1, 1) : k == 1 ? v3(1, .15f, 1) : v3(1, 1, .15f));
        }
        float stain = fbm3(q * 3.6f, 4);
        if (pr.refl > .1f) {
            V3 reflected = rd - s.n * (2 * dot(rd, s.n));
            float y = dot(reflected, cam.up);
            float highlight = expf(-sq((y + .48f) * 7)) + .32f * expf(-sq((y - .7f) * 12));
            s.emis += pr.col * (highlight * (.33f + .92f * stain) + .065f);
            s.alb = pr.col * (.35f + .9f * stain);
        } else {
            float band = sm(.036f, .006f, fabsf(stain - .39f));
            float grain = fbm3(q * 19 + v3(.11f, .63f, 1.03f) * stain, 3);
            s.alb = pr.col * (.28f + stain * 1.33f) * (1 - .42f * band) * (.72f + .65f * grain);
        }
        return;
    }
    grove_surf(pr, h, p, rd, dist, s);
    if (pr.mat == M_PANE && pr.type == CYL) {
        float radial = sqrtf(sq(h.lp.x) + sq(h.lp.z)) / pr.h.x;
        float cloud = fbm3(p * 1.2f, 4);
        s.emis =
            mix(pr.emis, ORANGE * 3.5f, radial * radial) * (1.96f - 1.64f * radial) * (.48f + 1.2f * cloud);
    } else if (pr.mat == M_PANE) {
        float x = h.lp.x / pr.h.x, y = h.lp.y / pr.h.y;
        // Fibres and a pool of light crossing the paper screens.
        float scatter = .36f + 1.42f * expf(-1.8f * x * x - 2.1f * sq(y - .16f));
        float paper = fbm3(p * 4, 3) - .42f;
        s.emis = s.emis * (scatter * (1 + .5f * paper));
    }
    // Let the distant canopy recede behind the lanterns.
    s.emis = s.emis * (1 - .92f * sm(77, 120, dist));
}

static void build_scene() {
    grove_init();
    USER_SURF = home_surface;
    STRANDS_TRUNK = 18;
    STRANDS_BOUGH = 7;
    STRAND_K = .36f;
    NAME_K = .24f;
    PANE_K = .33f;
    BARK_K = 2.1f;
    LIT_K = 2.5f;
    LIT_W = .45f;

    V3 a = bough_at(B_HOME, 0), d = bough_dir(B_HOME);
    V3 along = norm(v3(d.x, 0, d.z)), side = norm(cross(d, UP));
    view(a + along * 38 - side * 58 + UP * (65 - a.y), a + along * 46 + UP * (84.9f - a.y), 46);
    atmosphere();
    BLOOM = .43f;
    EXPOSURE = .91f;
    cavern();

    WorldOpt O;
    O.scene = 3;
    O.names = 1u << B_HOME;
    world(O);
    inlays.front().sz *= .8f;
    for (Prim &part : prims) {
        if (part.mat == M_GLOW && len(part.c - cam.pos) > 85) part.emis *= .065f;
    }
    cave_light(1.8e6f, .58f);
    V3 shaft = a + along * 47 + side * 21 + UP * 29;
    lamp(shaft, BLUE * BLUE * 3.6e5f, -UP - side * .27f, .78f, .915f, 1, 2.3f);
    lamp(a + along * 104 - side * 62 - UP * 20, mix(AMBER, FG, .27f) * 4.3e4f, -UP, -2, -2, 0, 3);
    lamp(a + along * 8 + side * 55 + UP * 46, BLUE * 2.1e5f, -UP, -2, -2, 0, 6);
}
