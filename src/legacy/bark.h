// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Two nearest cambium plates, wrapped around the stem. The bisector gives
// the fissure, and the vector between their centres gives the lip normal.
struct Furrow {
    float depth, edge, tone;
};
static Furrow plates(float u, float v, int period) {
    float best = 10, second = 10, nearX = 0, secondX = 0, tone = 0;
    int a = floorf(u), b = floorf(v);
    for (int y = b - 1; y <= b + 1; ++y)
        for (int x = a - 1; x <= a + 1; ++x) {
            int k = (x + period) % period;
            float dx = x + .09f + .82f * h2(k, y) - u;
            float dy = y + .09f + .82f * h2(k, y + 811) - v;
            float d = sq(dx) + sq(dy);
            if (d < best) {
                second = best;
                secondX = nearX;
                best = d;
                nearX = dx;
                tone = h2(k, y - 17);
            } else if (d < second) {
                second = d;
                secondX = dx;
            }
        }
    float r = sqrtf(second) - sqrtf(best);
    return {sm(.24, .02, r), (secondX - nearX) * sm(.39, .05, r), tone};
}

static void bark(const Prim &pr, V3 uv, V3 p, float wear, Surf &s) {
    float a = atan2f(uv.x, uv.y), z = uv.z;
    float radius = .75f / pr.cutA;
    int count = int(15 + 23 * sqrtf(radius));
    V3 axis = v3(sinf(a), cosf(a), 0);
    V3 loc = axis * (count / (2 * PI)) + v3(9 * h1(pr.seed), 0, z * 1.49f);
    float twist = fbm3(loc * .63f, 4) - .47f;
    float shred = fbm3(loc * 3.7f, 4) - .46f;
    float fine = fbm3(p * 63, 3);
    float u = a / (2 * PI) * count + twist * 1.1f + shred * .32f + .09f * fine;
    float v = z * 1.32f + .26f * twist + .33f * shred + wear * .38f;
    Furrow f = plates(u, v, count), g = plates(3 * u + .95f * shred, v * 2.17f, count * 3);
    float relief = (1 - .86f * f.depth) * (1 - .65f * g.depth);
    float fleck = fbm3(p * 16, 3);
    V3 grain = norm(cross(s.n, pr.U));
    float lift = f.edge * .57f + g.edge * .34f + .83f * (fine - .45f) + .6f * shred;
    V3 wood = mix(BROWN * v3(.9, .84, 1.1), FOREGROUND * v3(.41, .28, .23),
                  sat(.16f + f.tone * .54f + .61f * twist + .48f * shred));
    wood *= (.17f + .84f * relief) * (.50f + .56f * fine + .55f * g.tone) * (.86f + .64f * lift);
    // Tiny pale crusts of lichen with a lighter growing margin.
    float crust = wear * .52f + fleck * .43f + fine * .21f;
    float spots = sm(.613, .662, crust);
    wood =
        mix(wood, IVORY * v3(.6, .7, .34) * (.18 + .65 * relief) * (1.1 - .64 * sm(.66, .702, crust)), spots);
    float shelf = s.n.y * .68f + .14f * sat(-dot(s.n, toSun));
    float moss = sm(.56, .72, wear * .65f + .35f * fleck + fine * .23f + .29f * shelf - .21f * f.depth) *
                 sm(.015, .27, shelf);
    s.alb = mix(wood, MOSS * (fine + 1.42f * fleck) * (.45f + relief), moss);
    s.n = norm(s.n + grain * (lift * (1 - moss * .76f)) + pr.U * (.36f * (fine - .42f)));
    if (pr.tag) {
        float wave =
            a * pr.cutC + z * .85f + .38f * fbm3(axis * 7 + v3(0, 0, z * .7f), 4) + .16f * sinf(z * 4);
        float channel = fabsf(sinf(wave));
        float pulse = sm(.5, .04, channel) * .3f + sm(.17, .063, channel) * 1.9f;
        float trace = sm(.081, .023, fabsf(channel - .42f)) * sm(.6, .86, fabsf(sinf(z * 7 + a * .6f)));
        s.emis = pr.emis * ((.008f + pulse * 1.38f + trace * 1.25f) *
                            (.5f + .6f * wear + sq(sinf(z * 2 + 4 * a))) * (.68f + .46f * relief));
    }
}
