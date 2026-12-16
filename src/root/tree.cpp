// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 1 tree: the whole filesystem as one tree in its cavern over the lake. The trunk is "/", every great bough
// carries the name of a top folder, the lit chambers are folders and the small lights are files.
#include "grove.h"

static void build_scene() {
    grove_init();
    view(v3(-47, 16, 426), v3(-16, 115, 0), 43);
    atmosphere();
    STRANDS_TRUNK = 23;
    STRANDS_BOUGH = 8;
    BARK_K = 2.8f;
    PANE_K = .68f;
    NAME_K = .52f;
    STRAND_K = .82f;
    LIT_W = .9f;
    LIT_K = 3.2f;
    BLOOM = .48f;
    cavern();
    WorldOpt O;
    O.scene = 1;
    O.names = 1u << B_HOME | 1u << B_ETC | 1u << B_VAR | 1u << B_DEV | 1u << B_USR | 1u << 18;
    world(O);
    cave_light(4.3e6f, .86f);
    lamp(v3(-40, 82, 168), mix(AMBER, FG, .22f) * 1.4e5f, -UP, -2, -2, 0, 12);
    boat(v3(-108, 0, 176));
    // A cold wash of reflected lake light on the side walls.
    lamp(v3(260, 95, -70), BLUE * BLUE * 1.25e6f, X, .03f, .74f, 0, 19);
    lamp(v3(-268, 72, -88), BLUE * BLUE * 1.47e6f, -X, .07f, .72f, 0, 18);
    // rocks close by, left and right, to look past
    Rng R{5};
    for (int s = -1; s <= 1; s += 2) {
        V3 c = v3(cam.pos.x + s * 70.f, 0, cam.pos.z - 74);
        for (int k = 0; k < 7; k++) {
            V3 q = c + v3(s * (k * 5.f - 6) + (R.f() - .5f) * 6, 0, (R.f() - .5f) * 22);
            float L = (s > 0 ? 24 : 15) * (.35f + .65f * R.f()) * (1 - k * .08f);
            rock_pen(ROCKC * .7f, .12f, mix(BLUE, CYAN, .4f) * .3f);
            wetset(rcone(q + v3(0, -2, 0), q + v3((R.f() - .5f) * 3, L, (R.f() - .5f) * 3), 3 + 5 * R.f(), .5f),
                   .9f);
        }
        lamp(c + v3(-s * 20.f, 10, -20), mix(AMBER, GREEN, .3f) * 900, v3(0, -1, 0), -2, -2, 0, 3);
    }
}
