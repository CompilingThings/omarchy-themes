// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// 3 child: parent and child, seen from high above. Just past a fork the two streams cross the land side
// by side with exactly the same shape, bend for bend and island for island, the child one step behind.
#include "river.h"

static const V3 PAR = mix(BBLU, BCYA, .4f), CHI = mix(BMAG, BRED, .6f);
static const float HEAD = -PI * .5f; // the flow runs towards -x, which is to the right of the picture
// one stream of the pair: the same list of bends and islands whoever runs it
static void twin(float x, float z, float s0, V3 c0, V3 col, float w) {
    std::vector<SPt> pts;
    run(pts, x, z, HEAD, 2700, w, w * .87f, c0, col, 145, 2.64f, .0052f, 2.9f, 1, 10);
    add_line(pts, s0);
    const float at[4] = {270, 760, 1330, 1900}, len[4] = {230, 300, 250, 330}, sd[4] = {1, -1, 1, -1};
    for (int k = 0; k < 4; k++) {
        size_t i0 = (size_t)(at[k] / 1.5f), n = (size_t)(len[k] / 1.5f);
        std::vector<SPt> q;
        for (size_t i = 0; i <= n; i++) {
            const SPt &a = pts[i0 + i], &b = pts[i0 + i + 1];
            float dx = b.x - a.x, dz = b.z - a.z, l = hypotf(dx, dz);
            float t = i / float(n);
            float off = sd[k] * (46 + 9 * k) * sq(sinf(PI * t));
            q.push_back(
                {a.x + dz / l * off, a.z - dx / l * off, a.hw * (.5f + .22f * sinf(PI * t)), a.col, 1});
        }
        add_line(q, s0 + i0 * 1.5f);
        forks.push_back({pts[i0].x, pts[i0].z, w * .6f, col});
    }
}
// Track discharge across a section of each river. Across an island the
// integral stays constant, so a streak meets its own continuation downstream.
static void flow_map() {
    std::vector<float> coord(cells.size());
#pragma omp parallel for
    for (int i = 0; i < MU; i++) {
        float sum[2] = {};
        for (int j = 0; j < MV; j++) {
            size_t idx = size_t(j) * MU + i;
            const Cell &c = cells[idx];
            int k = c.col.x > c.col.y;
            float k0 = sm(1.4f, -2.2f, c.d);
            coord[idx] = sum[k] + .5f * k0;
            sum[k] += k0;
        }
        for (int j = 0; j < MV; j++) {
            size_t idx = size_t(j) * MU + i;
            const Cell &c = cells[idx];
            float width = sum[c.col.x > c.col.y];
            coord[idx] = 32 * (.5f - coord[idx] / fmaxf(1, width));
        }
    }
    int radius = int(7 * MU / (FX1 - FX0));
#pragma omp parallel for
    for (int j = 0; j < MV; j++)
        for (int i = radius; i < MU - radius; i++) {
            size_t idx = size_t(j) * MU + i;
            Cell &c = cells[idx];
            if (c.d > 5) continue;
            float x = FX0 + (i + .5f) / MU * (FX1 - FX0);
            float total = 0, weights = 0;
            for (int a = -radius; a <= radius; a++) {
                float w = radius + 1 - abs(a);
                total += coord[idx + a] * w;
                weights += w;
            }
            c.lat = mixf(c.lat, total / weights, sm(625, 525, x));
            c.s = 1500 - x;
        }
}
static void build_scene() {
    river_init();
    L_SCALE = .45f;
    L_FLOOR = 5;
    DEPTH_K = 1.5f;
    RS = 110;
    OPEN_R = 38;
    MESA_H = 42;
    MESA_C = .5f;
    CRAG = 4;
    LIGHT_E = 60;
    KL = 11;
    DOT_CELL = 6;
    DOTS = 1.45f;
    view(v3(91, 894, 360), v3(91, 0, 32), 42);
    // the river comes in from the left and forks; the child swings out, then copies the parent
    {
        std::vector<SPt> pts;
        float x = 1500, z = -190;
        run(pts, x, z, HEAD, 720, 36, 34, WHITEW, WHITEW, 10, .5f, .004f, .4f, 1, 120);
        float s1 = add_line(pts, 0);
        forks.push_back({x, z, 34, WHITEW});
        twin(x, z, s1, WHITEW, PAR, 32);
        std::vector<SPt> c;
        float cx = x, cz = z;
        c.push_back({cx, cz, 16.f, WHITEW, 1});
        int n = 256;
        for (int i = 1; i <= n; i++) {
            float t = i / float(n);
            float a = HEAD - 1.35f * sinf(PI * t) * (1 - .1f * t);
            cx += sinf(a) * 1.5f;
            cz -= cosf(a) * 1.5f;
            c.push_back({cx, cz, 16.f, mix(WHITEW, CHI, .3f * t), 1});
        }
        float s2 = add_line(c, s1);
        twin(cx, cz, s2, mix(WHITEW, CHI, .3f), CHI, 32);
    }
    LAND_ADD = [](float x, float z, float d) {
        float a = ridged(x * .0045f + 5, z * .008f + 1, 6);
        return (88 * sq(a) + 18 * ridged(x * .014f, z * .03f, 4)) * sm(3, 66, d);
    };
    map_flat(-1100, 1290, -780, 535, MAPRES * 5 / 4);
    // Both banks share a common depth even where an inlet narrows.
    BANK_NOISE = 1.15f;
    CELL_FIX = [](float, float, Cell &c) { c.hw = 14; };
    river_bake();
    flow_map();
    CURRENT = [](V3 p, const Cell &c, float) {
        float chop = fbm2(p.x * .49f, p.z * .76f, 4);
        float power = fbm2(p.x * .12f + 2, p.z * .31f, 3);
        float core = sm(.1f, -6, c.d);
        float u = c.lat * .69f + .74f * (chop - .46f) + 1.41f * (power - .44f);
        V3 e = current(c.col, u, c.s * .8f, core, p, .36f * c.spray);
        float crest = sm(.55f, .82f, chop + .5f * (power - .43f));
        return e * (.78f + .37f * power) + mix(c.col, BRIGHT_FOREGROUND, .48f) * (.83f * crest);
    };
    forest(9541, 13700, -90, 1040, 10, .45f);
    EXPOSURE = 1.1f;
    moon(v3(.75f, .42f, -.5f), .013f, 5.f);
    FOG_S = .00004f;
    MIST_K = .0013f;
    W_CLOSE0 = 1500;
    W_CLOSE1 = 3000;

    W_CLOSEG = .92f;
    SPRAY_K = .006f;
    MIST_FAR = 3000;
    T_FAR = 6000;
    WL_LO = -25;
    WL_HI = 10;
    BLOOM = .6f;
    TOP_CALM = .5f;
}
