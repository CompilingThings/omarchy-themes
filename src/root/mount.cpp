// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 6 mount. From the high branches, the rose-coloured tree growing over the
// water and the jewelled copper coupling that holds the two woods together.
#include "grove.h"

static decltype(USER_SURF) grove_material;

static void mount_surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == M_COPPER)
        copper_surface(pr, h, p, rd, s);
    else if (pr.mat == M_PETAL)
        petal_surface(pr, h, rd, s);
    else
        grove_material(pr, h, p, rd, dist, s);
    // Only the near tree is awake. The farther branches are seen through
    // the water vapour suspended over the lake.
    float shade = sm(116, 140, dist);
    s.emis *= 1 - .995f * shade;
    s.alb *= 1 - .88f * shade;
}

static void build_scene() {
    grove_init();
    STRANDS_TRUNK = 18;
    STRANDS_BOUGH = 9;
    STRAND_K = .55f;
    NAME_K = .42f;
    PANE_K = .16f;
    BARK_K = 2.1f;
    LIT_K = 2.1f;
    LIT_W = .44f;
    MOSS = .4f;
    V3 d = bough_dir(B_MNT), b = bough_at(B_MNT, BSPEC[B_MNT].L0);
    V3 side = norm(cross(d, UP)), along = norm(v3(d.x, 0, d.z));
    view(b + side * 79 + along * 28 + UP * 47, b + UP * 13 + along * 12, 43);
    atmosphere();
    BLOOM = .31f;
    EXPOSURE = .88f;
    MIST_E = .009f;
    MIST_R = 445;
    FOG_AMB = BLUE * .102f;
    FOG_ALB = BLUE;
    MIST_TOP = 40;
    MIST_C1 = BLUE * BLUE * 2;
    MIST_C2 = mix(BLUE, BG, .4f);
    cavern();
    WorldOpt o;
    o.scene = 6;
    o.names = 1u << B_MNT;
    o.houses = false;
    o.tmp_fall = 0;
    world(o);
    // Keep the close motes inside the frame where they can shine in full.
    prims.erase(std::remove_if(prims.begin(), prims.end(),
                               [](const Prim &p) {
                                   if (p.mat != M_ORB || p.type != SPH) return false;
                                   V3 rel = p.c - cam.pos;
                                   return (fabsf(dot(rel, cam.up)) + p.h.x) * cam.focal >
                                          .46f * dot(rel, cam.fwd);
                               }),
                prims.end());
    grove_material = USER_SURF;
    USER_SURF = mount_surface;
    cave_light(2.2e6f, .6f);
    for (UW &r : uws)
        r.col *= .06f;
    for (Prim &p : prims)
        if (p.mat == M_GLOW) p.emis *= 1 - .997f * sm(121, 146, len(p.c - cam.pos));
    lamp(b + side * 53 - along * 29 + UP * 57, mix(BLUE, FG, .2f) * 4e4f, -UP, -2, -2, 0, 5);
    lamp(b - side * 38 + UP * 28, mix(BLUE, FG, .3f) * 6e4f, -UP, -2, -2, 0, 6);
    lamp(b + side * 27 + along * 12 - UP * 8, mix(AMBER, ORANGE, .55f) * 3100, -UP, -2, -2, 0, 3);
}
