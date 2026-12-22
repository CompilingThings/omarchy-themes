// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

static void chip(V3 c, Axes a, V3 r, int type, Rng &rng, bool detailed) {
    pen(type == STAR ? PLATE : type, ink * (.52f + .78f * rng.f()), .049f, .42f);
    a.add(c, r);
    if (!detailed)
        return;
    auto P = [&](float x, float y, float z) { return c + a.pt(r.x * x, r.y * y, r.z * z); };
    bool live = rng.f() > .26f;
    // Thin layers of black enamel separated by conductive collars.
    pen(PLATE, DARK_FOREGROUND, .047f, .47f);
    a.add(P(0, -.72f, 0), r * v3(1.013f, .017f, 1.013f));
    a.add(P(0, .88f, 0), r * v3(1.012f, .018f, 1.012f));
    pen(PLATE, ink, .04f, .43f);
    a.add(P(0, 1, 0), r * v3(.978f, .023f, .977f));
    for (int k : {-1, 1}) {
        pen(PLATE, DARK_FOREGROUND, .038f, .63f);
        a.add(P(.962f * k, .1f, 0), r * v3(.056f, .61f, .845f));
        pen(PLATE, ink * .61f, .023f, .46f);
        a.add(P(0, .17f, .96f * k), r * v3(.87f, .483f, .062f));
        for (int j = 0; j < 9; j++) {
            float x = (j - 4) * .182f;
            if (j < 6) {
                pen(CHIP, DARK_FOREGROUND * (.5f + rng.f()), .023f, .62f);
                a.add(P(.97f * k, .07f, (j - 2.5f) * .271f), r * v3(.07f, .54f, .106f));
                if (live && rng.f() > .24f) {
                    luminous(k == 1 ? ice * .21f : brass * .76f);
                    a.add(P(1.05f * k, .46f, (j - 2.5f) * .271f), r * v3(.011f, .012f, .063f));
                }
            }
            if (j % 3 == 0) {
                pen(PLATE, ink * 1.5f, .071f, .51f);
                a.add(P(x + .15f, .093f, k * .99f), r * v3(.249f, .31f, .049f));
            }
            pen(PLATE, brass * .9f, .047f, .53f);
            a.add(P(x, -.82f, k * .977f), r * v3(.053f, .133f, .044f));
        }
        pen(CHIP, ink * 1.5f, .05f, .54f);
        a.add(P(.808f * k, 1.026f, 0), r * v3(.076f, .028f, .619f));
        if (live && rng.f() < .36f) {
            luminous(k > 0 ? ice * .58f : alarm * 1.6f);
            a.add(P(.808f * k, 1.06f, -.22f), r * v3(.013f, .008f, .301f));
        }
    }
    pen(type == STAR ? STAR : MEMORY, ink * (.54f + rng.f()), .043f, .56f);
    a.add(P(0, 1.012f, 0), r * v3(.669f, .042f, .77f));
}

static void drift() {
    Rng rng{7512};
    for (int i = 0; i < 370; i++) {
        float z = 74 + 426 * sq(rng.f());
        Cut f = divide(z);
        float k = rng.f() < .5f ? -1 : 1;
        float frac = .44f + rng.f() * .57f;
        V3 c = {f.x + f.r * k * frac, -8 - rng.f() * 38, z};
        float l = .12f + sq(rng.f()) * 1.79f;
        if (i % 14 == 0)
            l *= 1.76f;
        Axes a = GRID;
        a.tilt(3 * rng.f(), 4 * rng.f());
        a.turn(5 * rng.f());
        chip(c, a, {l, l * (.45f + rng.f()), l}, CHIP, rng, l > 1.4f && z < 210);
    }
    auto fall = [&](V3 p, V3 r, float pitch, float roll, float yaw, bool lead) {
        Axes a = GRID;
        a.tilt(pitch, roll);
        a.turn(yaw);
        chip(p, a, r, lead ? STAR : MEMORY, rng, true);
    };
    fall({-17, 3, 71}, {7.6f, 6.2f, 7.6f}, -.52f, .23f, .21f, true);
    fall({-3, -16, 83}, {3, 5, 3}, -1.09f, -.69f, 1.21f, false);
    fall({29, -11, 81}, {4.6f, 4.5f, 4.6f}, .58f, .51f, .81f, false);
    fall({40, -3, 93}, {3.1f, 4.8f, 3.3f}, 1.05f, .27f, .02f, false);
    fall({-11, -2, 114}, {3, 3, 3}, -.52f, 1.15f, .94f, false);
    fall({24, -16, 181}, {6, 5, 6}, 1.42f, .31f, .43f, false);
}
