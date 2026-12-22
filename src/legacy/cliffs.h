// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Columnar crags. Each course has its own dip, fractured ends and ledges.
static void outcrop(V3 p, float radius, float base, bool garden) {
    V3 tint = mix(STEEL, BROWN, roll(.14, .65));
    float drift = roll(-.17, .17);
    V3 off = {};
    for (float y = p.y; y > base;) {
        float rise = roll(.43, 1.72) * radius;
        V3 c = v3(p.x, y - rise * .5, p.z) + off;
        float r = radius * roll(.8, 1.17);
        std::vector<V3> pts;
        float phi = roll(0, 6.3);
        for (int j = 0; j < 7; j++) {
            V3 v = radial(phi + j * 2 * PI / 7) * r * roll(.89, 1.21);
            pts.push_back(c + v + UP * (rise * .51 + v.x * drift + roll(-.08, .08) * r));
            pts.push_back(c + v * roll(.82, 1.17) - UP * rise * .62);
        }
        pen(SHALE, tint * roll(.56, 1.34), .024, .58);
        hull(pts.data(), pts.size());
        if (garden || roll() < .38) {
            for (int j = 0; j < (garden ? 12 : 3); j++) {
                V3 v = radial(roll(0, 6.3)) * r * roll(.48, 1.05);
                V3 a = c + v + UP * (rise * .49 + v.x * drift);
                pen(SHALE, MOSS);
                float w = roll(.51, 1.39);
                V3 dir = radial(roll(0, 5));
                Rng saved = seeds;
                for (int k = 0; k < 10; k++) {
                    V3 q = a + jitter(.19 * r * w) * v3(1, .37, 1);
                    pen(SHALE, MOSS);
                    ell(q, v3(.22, .105, .15) * r * w * roll(.46, 1.18), roll(0, 6));
                    if (k % 4 == 0) shrub(q + UP * .066 * r, .27 * r, 16);
                    if (k % 5 == 0) garland(q + dir * .13 * r, roll(.57, 1.6) * r, .24);
                }
                seeds = saved;
                shrub(a + UP * .13f * r, roll(.19, .49) * r, 24);
                if (roll() < .28) garland(a + norm(v) * r * .16f, roll(1, 2.2) * r, .22);
            }
        }
        garden = false;
        y -= rise;
        off += jitter(r * .24f) * v3(1, 0, 1);
    }
}
static void cascade(float x, float z, float height, float width) {
    // Quads follow the ballistic arc over the lip. Keep a continuous
    // coordinate down each ribbon for the streaks in the falling water.
    int first = verts.size(), N = int(17 * width);
    pen(FOAM, IVORY);
    auto proto = base();
    for (int j = 0; j <= 72; j++) {
        float t = j / 72.f;
        for (int i = 0; i <= N; i++) {
            float u = i / float(N), h = height * t * t;
            float a = x + width * (u - .5f);
            float b = fbm2(a * 3, t * 7, 4);
            float spread = .55f + 1.24f * t;
            V3 p = {a + t * t * (1.3f * (u - .5f) + .41f * (b - .5f)), height - h + .22f * (b - .42f),
                    z - 6 * t + b * spread + .15f * n2(25 * a, t * 6)};
            verts.push_back({p, FRONT, {a, h, std::min(u, 1 - u) * width}});
            if (i && j) quad(first + (j - 1) * (N + 1) + i - 1, N + 1, proto);
        }
    }
    for (int i = 0; i < 120; i++) {
        float u = roll(-.5, .5), t = roll(.02, .78), r = roll(.006, .023), d = roll(.034, .31);
        V3 q = {x + width * u, height * (1 - t * t), z - 6 * t - roll(.01, .6)};
        pen(DROPS, {}, 0);
        penEmis = FOREGROUND * v3(.94, 1.32, 1.63) * roll(.66, 1.46);
        V3 velocity = {u * .19f, -1, -.066f / t};
        rcone(q, q + velocity * d, r * .23f, r);
    }
}
static void ravine() {
    seeds.s = 6924;
    // Receding rim of the gorge and distant treetops.
    for (int i = 0; i < 36; i++) {
        float x = roll(-74, 68);
        V3 c = {x, roll(40, 66), roll(84, 115)};
        outcrop(c, roll(5, 10), 20, false);
    }
    for (int i = 0; i < 26; i++) {
        float x = -65 + 5.3f * i;
        float valley = sm(21, 4, fabsf(x + 16));
        V3 c = {x, roll(42, 56) - valley * 13, roll(60, 71)};
        outcrop(c, roll(4, 7.5), 0, true);
        for (int j = 0; j < 3; j++) {
            V3 a = c + jitter(3);
            pen(M_BARK, BARK);
            V3 b = a + UP * roll(6, 14) + jitter(2);
            rcone(a - UP * 5, b, .46, .17);
            crown(b, UP * 1.4 + jitter(2), .25, 1);
        }
    }
    for (int i = 0; i < 19; i++) {
        float x = -16.6f + roll(-4.7, 4.7);
        outcrop({x, roll(38, 39.5), 54 + roll(-1, 2)}, roll(1.4, 3), 0, false);
    }
    for (int i = 0; i < 16; i++) {
        float x = -16.6f + roll(-4.75, 4.75);
        cascade(x, 50 + roll(-.6, .46), roll(44.5, 45.4), roll(.26, 1.71));
    }
    cascade(-15.7, 50.7, 44.97, 5.42);
    for (int side : {-1, 1}) {
        for (int i = 0; i < 19; i++) {
            float z = 12 + i * 2.49f;
            float x = side == 1 ? 12 + z * .36f : -10 - z * .48f;
            if (z > 42 && side < 0) x = -25 - (z - 42) * .18f;
            V3 c = {x + roll(-3, 3), roll(22, 43), z};
            if (side == 1 && z < 46) c.y = fminf(c.y, 16 + z * .19f);
            if (side < 0 && z < 26) c.y = fminf(c.y, 28 + z * .19f);
            outcrop(c, roll(2.7, 6.3), -2, true);
            if (i % 2 == 0) crown(c, UP * 4 + jitter(2), .47, 2);
        }
    }
    // Forested shoulder behind the near end.
    for (int j = 0; j < 12; j++) {
        V3 c = {-11 + roll(-2, 1.2), roll(27, 32), roll(3, 12)};
        outcrop(c, roll(1, 3.1), 14, true);
        for (int i = 0; i < 4; i++)
            fern(c + jitter(1.1), roll(.8, 2.5));
    }
    for (int j = 0; j < 7; j++) {
        V3 a = {-13.5f + roll(-2.5, 1), 26, roll(9, 15)}, b = a + UP * 8 + jitter(1.8),
           c = b + UP * 5 + jitter(2);
        wood({a, b, c, c + UP * 6 + jitter(2)}, {1.02, .67, .41, .16});
        for (int i = 0; i < 3; i++)
            crown(c, RIGHT * roll(.5, 2.0) + jitter(1.2), .38, 2);
    }

    // The upper ledge carries a second, denser line of trees and creepers.
    for (int i = 0; i < 32; i++) {
        V3 a = {roll(-9, 18), roll(35, 44), roll(49, 59)};
        V3 b = a + jitter(2) + UP * 3.5f;
        pen(M_BARK, BARK);
        V3 foot = a - FRONT * 17 - UP * 9;
        wire(foot, a - FRONT * 6 - UP * 4, a + UP, b, .34);
        crown(b, FRONT * roll(.8, 3.1) + jitter(2), .34, 2);
        for (int j = 0; j < 6; j++) {
            V3 c = a + jitter(2.9);
            pen(M_BARK, BARK);
            rcone(a + UP, c, .095, .016);
            shrub(c, roll(.7, 1.6), 22);
            garland(c, roll(2, 9), .24);
        }
    }

    // A fan of finer, detached streams where the water strikes a shelf.
    for (int i = 0; i < 12; i++) {
        cascade(roll(-17.8, -14.1), roll(48, 49), roll(26, 30), roll(.12, .48));
    }
}
