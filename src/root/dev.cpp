// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 4 dev. Three instruments are wired into the same bough. A dark cave
// behind them lets the copper, phosphor and spinning platters stand out.
#include "grove.h"

static void build_scene() {
    grove_init();
    STRANDS_TRUNK = 18;
    STRANDS_BOUGH = 7;
    STRAND_K = .42f;
    NAME_K = .32f;
    BARK_K = 2.6f;
    LIT_K = 2.5f;
    LIT_W = .45f;

    V3 a = bough_at(B_DEV, 0), d = bough_dir(B_DEV), sd = norm(cross(d, UP));
    V3 m = a + d * 65;
    view(m - sd * 73 + d * 24 + UP * (49 - m.y), m + UP * (61 - m.y), 43);
    atmosphere();
    BLOOM = .29f;
    EXPOSURE = .86f;
    FOG_AMB = BLUE * BLUE * .22f;
    FOG_ALB = mix(BLUE, CYAN, .15f);
    cavern();

    WorldOpt options;
    options.scene = 4;
    options.names = (1u << B_DEV) | (1u << 16);
    options.houses = false;
    options.graft = false;
    world(options);
    // Leave the instrument faces free of drifting lights at the lens.
    prims.erase(std::remove_if(prims.begin(), prims.end(),
                               [](const Prim &p) { return p.mat == M_ORB && len(cam.pos - p.c) < 48; }),
                prims.end());
    cave_light(2.4e6f, .47f);
    lamp(m - sd * 66 + d * 43 + UP * 21, mix(AMBER, FG, .22f) * 6.8e4f, -UP, -2, -2, 0, 5);
    lamp(m + sd * 48 - d * 47 + UP * 23, BLUE * BLUE * 3.3e5f, -UP, -2, -2, 0, 6);
    lamp(m + sd * 160 - UP * 11, BLUE * BLUE * 1.8e6f, sd - UP * .43f, .61f, .97f, 0, 25);
}
