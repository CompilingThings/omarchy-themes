// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
// The last surface current is caught by the offshore wind. Emit narrow
// flights of glints and glass out of broader areas of illuminated vapour.
static void spray(const Path &lip, float amount, float energy, int seed) {
    Rng r{unsigned(seed)};
    for (int i = 0; i < int(410 * amount); i++) {
        float a = r.f();
        P p = lip(a), d = norm(lip(a + .002f) - lip(a - .002f)), n = pt(d.y, -d.x);
        float b = fbm2(a * 16, seed * .03f, 5);
        float hot = sm(.29f, .75f, b);
        float h = (.35f + hot) * (.15f + sq(r.f()));
        float toss = h * 43;
        float wind = (r.f() - .47f) * (.41f + hot) * 133;
        float trail = r.f() * .68f + .32f;
        V3 dye = mix(jade, ice, .18f + .82f * r.f());
        if (r.f() < .076f)
            dye = mix(amber, ice, r.f() * .52f);
        float strength = (.4f + hot) * (.26f + sq(r.f())) * energy;
        P anchor = p + n * ((b - .5f) * 34 + 9 * dust(r));
        dotlight(anchor, 7 + 9 * r.f(), dye * (.031f * strength));
        float seed = r.f() * 618;
        for (int j = 0; j < 5; j++) {
            float off = dust(r);
            float speed = dust(r);
            float size = .37f + .84f * r.f();
            P last = anchor;
            for (int k = 0; k < 66; k++) {
                float u = (k + r.f() * .56f) / 66, t = u * trail;
                float rag = fbm2(seed + j * .41f, t * 5.4f, 4) - .5f;
                P q = anchor + d * ((wind + 11 * off) * t) +
                      n * ((1.48f * t - 1.21f * t * t) * toss + off * 6 + rag * 12 + t * speed * 12);
                q.y += 16 * t * t;
                float power = strength * sm(1, .15f, u) * sm(16, 45, q.y) * (.64f + rag);
                if (j == 0 && i % 3 == 0 && k > 0)
                    silk(last, q, .16f, dye * (power * 1.5f));
                last = q;
                q += pt(dust(r), dust(r)) * (1.21f + t * 9);
                float rnd = r.f();
                if (rnd < .006f && power > .32f)
                    cargo(q, 1.4f + 3 * r.f(), t * 9, dye, .76f, power * 1.55f, r);
                else if (rnd > .998f)
                    gem(q, .63f, dye * (power * 10), 1.4f);
                else if (rnd > .64f) {
                    dotlight(q, size * (.12f + .68f * sq(r.f())), dye * (power * 2.3f));
                }
            }
        }
    }
}
static void spindrift() {
    spray({{83, 202}, {109, 174}, {132, 151}, {162, 139}, {197, 143}, {213, 160}, {210, 183}}, .26f, .82f,
          67);
    spray({{282, 146}, {330, 112}, {385, 88}, {419, 85}, {446, 97}, {455, 119}}, .32f, 1.11f, 615);
    spray({{565, 98}, {616, 87}, {670, 99}, {705, 126}, {727, 169}, {720, 196}}, .26f, .99f, 40);
    spray({{-80, 240},
           {67, 194},
           {136, 167},
           {193, 170},
           {272, 147},
           {333, 113},
           {406, 90},
           {470, 76},
           {546, 72},
           {608, 89},
           {669, 124},
           {702, 172},
           {700, 219},
           {682, 245}},
          1.28f, 1.19f, 381);
    spray({{512, 95}, {565, 77}, {638, 94}, {697, 147}, {703, 194}, {686, 225}, {666, 233}}, .51f, .76f, 735);
    flare(pt(684, 225), amber, 1.31f);
    flare(pt(548, 75), jade, 1.15f);
    flare(pt(377, 96), ice, .86f);
    flare(pt(169, 148), lime, .77f);
    flare(pt(286, 236), ice, .67f);
    spray({{219, 169}, {293, 136}, {357, 127}, {417, 132}, {464, 158}}, .24f, .8f, 98);
}
} // namespace tide
