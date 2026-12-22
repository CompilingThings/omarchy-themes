// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
static const V3 run = norm({1, .045, .86}), nearSide = norm(cross(UP, run)), high = cross(run, nearSide);
static V3 pipe(float x, float y = 0, float z = 0) {
    return v3(0, 28.7, 21) + run * x + high * y + nearSide * z;
}
static V3 rim(float x, float a, float r) {
    return pipe(x, r * sinf(a), r * cosf(a));
}
static void sleeve(float x, float len, float r) {
    cyl(pipe(x - len * .5), pipe(x + len * .5), r);
}
static void collar(float x, bool live) {
    pen(IRONWORK, DARK * .5);
    sleeve(x, 1.16, 2.19);
    for (float s : {-1.f, 1.f}) {
        pen(IRONWORK, RUST, .11, .43);
        sleeve(x + s * .46, .22, 2.42);
        pen(IRONWORK, STEEL, .12, .32);
        sleeve(x + s * .59, .064, 2.31);
        sleeve(x + s * .74, .07, 2.19);
        if (live)
            lit(AMBER, 4.2);
        else
            paint(BRASS);
        sleeve(x + s * .29, .076, 2.32);
        for (int j = 0; j < 32; j++) {
            float a = 2 * PI * (j + .5) / 32;
            pen(IRONWORK, DARK);
            cyl(rim(x + s * .44, a, 2.27), rim(x + s * .61, a, 2.27), .094);
            pen(IRONWORK, BRASS, .19, .32);
            cyl(rim(x + s * .61, a, 2.27), rim(x + s * .68, a, 2.27), .069);
        }
    }
    for (int j = 0; j < 32; j++) {
        float a = 2 * PI * j / 32;
        pen(IRONWORK, j % 2 ? STEEL : PATINA);
        cyl(rim(x - .4, a, 2.2), rim(x + .4, a, 2.2), .085);
        if (j % 4 == 1) {
            paint(DARK);
            cyl(rim(x, a, 2.18), rim(x, a, 2.4), .18);
            lit(live ? HOT : JADE, 3);
            cyl(rim(x, a, 2.4), rim(x, a, 2.43), .121);
        }
    }
}
static void fracture(int side) {
    int first = verts.size();
    pen(IRONWORK, PATINA, .1, .48);
    Prim casing = base();
    pen(TORN, RUST);
    Prim metal = base();
    pen(IRONWORK, DARK);
    Prim black = base();
    // A ripped wall with the thickness visible at each torn edge.
    int N = 240;
    for (int i = 0; i <= N; i++) {
        float a = side * 2 * PI * (i % N) / N;
        V3 d = nearSide * cosf(a) + high * sinf(a);
        float h = fbm3(d * 3.1f + v3(8 * side, 1, 2), 5);
        float edge = side * (-.33f + 5.41f * h + 1.17f * cosf(a) + .43f * sinf(7 * a));
        float radius = 2.05f + .26f * sq(sinf(3 * a + side)) + .051f * h;
        auto v = [&](float x, float r, V3 n) { verts.push_back({rim(x, a, r), n, {a, x, r}}); };
        v(6 * side, 2.05, d);
        v(edge, radius, d);
        v(edge - .025 * side, radius - .15, d * .2f - run * side);
        v(6 * side, 1.9, -d);
        if (i) {
            int ix = first + (i - 1) * 4;
            // Both inside and outside of the pipe can be seen at the break.
            quad(ix, 4, casing);
            quad(ix + 1, 4, metal);
            quad(ix + 2, 4, black);
        }
    }
}
static void lashing(float x, float start, int turns, float drift, float r) {
    float a0 = roll(-.6, .6);
    // Cinch the free ends through two studs in the shell.
    for (int j : {0, turns}) {
        float a = a0 + j * 2 * PI;
        float x0 = x + j * .16 + drift * cosf(a + start) + .08f * sinf(1.7f * a + start);
        V3 pin = rim(x0, a, 2.01), top = rim(x0, a, r + .12);
        pen(IRONWORK, STEEL, .08, .43);
        cyl(pin, top, .121);
        paint(BRASS);
        cyl(rim(x0, a, r + .036), top, .154);
        paint(DARK);
        cyl(top, rim(x0, a, r + .144), .078);
    }
    V3 prev;
    float distance = 0;
    for (int i = 0; i <= turns * 100; i++) {
        float a = a0 + i * (2 * PI / 100);
        V3 p = rim(x + i * .0016 + drift * cosf(a + start) + .08f * sinf(1.7f * a + start), a, r);
        if (i) {
            pen(HEMP, BROWN * v3(3.3, 3.46, 2.6), .016, .79);
            auto &rope = prims[rcone(prev, p, .078, .078)];
            rope.par = distance;
            distance += len(p - prev);
            rope.Wv = norm(cross(rope.U, run));
            rope.Vv = cross(rope.Wv, rope.U);
        }
        prev = p;
    }
}
static void cabling() {
    seeds.s = 754;
    for (int i = 0; i < 59; i++) {
        float a = roll(0, 2 * PI), b = a + roll(-1.28, 1.28), r = roll(.25, 1.77);
        float drop = i < 47 ? roll(.4, 3.2) : roll(4.1, 6.4);
        float w = roll(.04, .18);
        V3 p = rim(-6, a, r), q = rim(6, b, r);
        V3 s = nearSide * roll(-1.82, 1.82) - UP * drop;
        V3 u = mix(p, q, .25) + s, v = mix(p, q, .75) + s * roll(.45, 1.16);
        if (i % 5 == 1)
            lit(i % 4 == 1 ? JADE : AMBER, roll(3.14, 10.4));
        else {
            pen(INSULATION, i % 2 ? DARK * .54 : RUST, .12, .39);
            if (i % 4 == 0) penEmis = HOT * .27;
        }
        wire(p, u, v, q, w, 64);
    }
    // New conduit outside the damaged jacket, routed down round the break.
    for (int end : {-1, 1}) {
        float x = end < 0 ? -7.f : 8.f, y = end < 0 ? 0 : .47f;
        float z = end < 0 ? 2.21f : 2.18f;
        // Terminal blocks bolt the parallel fibres to the existing pipe.
        pen(IRONWORK, DARK);
        beam(pipe(x, y, z - .22), pipe(x + .62 * end, y, z - .22), 1.025, .47);
        paint(BRASS);
        beam(pipe(x - end * .078, y, z), pipe(x + end * .12, y, z), .99, .196);
        pen(IRONWORK, PATINA);
        beam(pipe(x + .07 * end, y, z + .27), pipe(x + .56 * end, y, z + .27), .94, .064);
        for (int j = 0; j < 13; j++) {
            V3 p = pipe(x, y - .79f + j * .134f, z);
            paint(STEEL);
            cyl(p, p - run * (.12f * end), .067);
            paint(BRASS);
            cyl(p + run * (.31f * end) + nearSide * .335, p + run * (.31f * end) + nearSide * .366, .048);
        }
        for (int sign : {-1, 1}) {
            V3 p = pipe(x + end * .31f, y + sign * .87f, z);
            paint(DARK);
            cyl(p + nearSide * .31f, p + nearSide * .391f, .111);
            lit(AMBER, 3.5);
            cyl(p + nearSide * .391f, p + nearSide * .409f, .066);
        }
    }
    for (int i = 0; i < 13; i++) {
        float y = -.79f + i * .134f;
        V3 p = pipe(-7, y, 2.21), q = pipe(8, y + .47f, 2.18);
        V3 u = pipe(-1.8, y - 3.4, 3.3), v = pipe(1.6, y - 2.1, 2.9);
        if (i == 2 || i == 9)
            lit(AMBER, 8);
        else if (i == 5)
            lit(JADE, 7);
        else
            pen(INSULATION, i % 3 ? DARK : RUST);
        wire(p, u, v, q, .057, 92);
    }
    for (int i = 0; i < 9; i++) {
        V3 p = pipe(-12, i * .13 - 1.34f, 1.81), q = pipe(28, i * .13, 1.64);
        // Ease the upper lines less and keep the long spans apart in depth.
        float sag = 12.6f - i * .79f + roll(-.26, .26);
        V3 drift = nearSide * (i % 3 - 1) * .63f;
        if (i == 2 || i == 6)
            lit(HOT, 3.6);
        else
            paint(DARK);
        wire(p, p + run * 14 - UP * sag + drift, q - run * 16 - UP * sag + drift, q, roll(.036, .06), 100);
    }
    for (int i = 0; i < 8; i++) {
        V3 a = pipe(-5.7, .57 + i * .092, 1.42), b = pipe(5.83, -.21 + i * .08, 2.06);
        if (i == 2 || i == 5)
            lit(i == 2 ? JADE : AMBER, 6.75);
        else
            pen(INSULATION, i % 3 ? DARK : STEEL, .092, .39);
        wire(a, pipe(-3, -1.56, 2.31) + UP * (i * .12), pipe(1.48, .14, 2.46) + UP * (i * .071), b, .036, 92);
    }
    for (float x : {-3.f, 2.f, 6.f})
        lamp(pipe(x, -1.1, 2.16), HOT * 12, .65);
}
static void catwalk() {
    for (int j : {-1, 1}) {
        pen(OAK, BROWN);
        beam(pipe(-16, 2.5, j * .8), pipe(47, 2.5, j * .8), .18, .11);
        V3 last = {};
        for (int k = 0; k < 14; k++) {
            float x = -12 + 4.2f * k;
            V3 p = pipe(x, 2.64, j * .89);
            V3 q = p + UP * roll(.97, 1.44) + jitter(.12);
            pen(OAK, BROWN * 1.75);
            beam(p, q, .074, .084);
            if (k) {
                pen(HEMP, BROWN * 2.41);
                wire(last, last + run - UP * .64, q - run - UP * .63, q, .046, 28);
            }
            for (int t = 0; t < 4; t++) {
                V3 a = q - UP * (.08 + t * .048);
                paint(BRASS);
                cyl(a, a - UP * .039, .136);
            }
            last = q;
        }
    }
    for (int i = 0; i < 113; i++) {
        float x = -13 + .51 * i;
        if (i == 29 || i == 69) continue;
        V3 p = pipe(x, 2.72, roll(-.23, .23));
        V3 axis = nearSide + run * roll(-.12, .12) + UP * roll(-.06, .06);
        float r = roll(1.08, 1.42);
        pen(OAK, mix(BROWN, ORANGE, roll(.02, .73)));
        beam(p - axis * r, p + axis * r, .073, roll(.13, .246));
        for (int j : {-1, 1}) {
            paint(DARK);
            V3 a = pipe(x, 2.76, j * .77);
            cyl(a, a + high * .1, .035);
        }
    }
    for (int k = 0; k < 7; k++) {
        V3 a = pipe(6.3 + k * .53, -1.38, 1.79), b = pipe(5.17 + k * .62, 1.83, 1.81);
        pen(OAK, mix(BROWN, ORANGE, roll(.06, .92)));
        beam(a, b, roll(.15, .24), .125);
    }
}
static void trunk_line() {
    seeds.s = 585;
    for (int side : {-1, 1}) {
        pen(IRONWORK, PATINA, .084, .54);
        cyl(pipe(5.5 * side), pipe(54 * side), 2.07);
        pen(HAZARD, BRASS);
        sleeve(side * 5.25, .84, 2.11);
        fracture(side);
        for (int j = 0; j < 5; j++) {
            float x = side * (5.91 + 9.2 * j);
            collar(x, j != 2);
            for (int i = 0; i < 4; i++) {
                float a = i * .19 - .36;
                pen(INSULATION, i % 2 ? STEEL : DARK);
                cyl(rim(x + .6 * side, a, 2.13), rim(x + 8.6 * side, a, 2.13), .12);
                if (i == 2)
                    lit(HOT, 3);
                else
                    paint(BRASS);
                cyl(rim(x + .6 * side, a, 2.24), rim(x + 8.6 * side, a, 2.24), .024);
            }
        }
    }
    // Strain relief on the sockets from which the long loop hangs.
    V3 plug = pipe(-12, -.86, 1.93);
    pen(IRONWORK, DARK);
    beam(plug - run * .48, plug + run * .25, .86, .43);
    for (int j = 0; j < 10; j++) {
        V3 q = plug + UP * (-.7 + j * .15) + nearSide * .45;
        pen(IRONWORK, BRASS);
        beam(q - run * .46, q + run * .21, .037, .036);
        lit(j % 4 ? AMBER : JADE, 1.94);
        beam(q - run * .4 + nearSide * .06, q - run * .26 + nearSide * .06, .024, .019);
    }
    cabling();
    catwalk();
    lashing(-8.6, 1, 4, .76, 2.34);
    lashing(-9.3, 3.8, 4, .56, 2.33);
    lashing(7.4, 1, 5, .91, 2.41);
    lashing(8.46, 3, 4, .94, 2.43);
    seeds.s = 786;
    for (int i = 0; i < 130; i++) {
        float x = roll(-15, 40);
        if (x > -6 && x < 10) continue;
        float a = roll(.35, 1.41);
        V3 p = rim(x, a, 2.13);
        shrub(p, roll(.27, 1.18), 17);
        if (i % 6 == 0) fern(p, roll(.71, 1.34));
        if (i % 2) garland(pipe(x, 1.41, 1.99), roll(2.2, 8.1), roll(.11, .31));
    }
}

static void clamp(float t) {
    auto track = [](float a, float h) {
        V3 p = pipe(-7, h, 2.21), q = pipe(8, h + .47f, 2.18);
        V3 u = pipe(-1.8, h - 3.4, 3.3), v = pipe(1.6, h - 2.1, 2.9);
        return mix(mix(mix(p, u, a), mix(u, v, a), a), mix(mix(u, v, a), mix(v, q, a), a), a);
    };
    V3 along = norm(track(t + .01, 0) - track(t - .01, 0));
    for (int i : {-1, 1}) {
        V3 offset = nearSide * (i * .11f);
        V3 a = track(t, -.99) + offset, b = track(t, 1.0) + offset;
        pen(IRONWORK, BRASS, .18, .35);
        beam(a, b, .15, .057);
        for (V3 q : {a, b}) {
            paint(DARK);
            cyl(q - nearSide * .17, q + nearSide * .17, .127);
            paint(STEEL);
            cyl(q + nearSide * .16, q + nearSide * .19, .081);
        }
        for (int k = 0; k < 7; k++) {
            V3 q = mix(a, b, (k + 1) / 8.f) + nearSide * .167f;
            if (i == 1)
                lit(k % 2 ? HOT : AMBER, 3.5);
            else
                paint(DARK);
            beam(q - along * .04, q + along * .04, .045, .019);
        }
    }
}
static void station() {
    seeds.s = 7134;
    V3 c = pipe(27, 0, 0);
    pen(IRONWORK, DARK);
    V3 p = c + run * 4 - nearSide * 2.7f;
    cyl(p - UP * 15, p + UP * 7.5, 5.6);
    for (float y : {-5.4f, -3.8f, 1.77f, 5.2f, 7.26f}) {
        paint(STEEL);
        cyl(p + UP * y, p + UP * (y + .34f), 6.13);
        lit(AMBER, 2.8);
        cyl(p + UP * y, p + UP * (y - .094f), 5.81);
    }
    for (int i = 0; i < 63; i++) {
        V3 d = radial(i * 2 * PI / 63);
        pen(IRONWORK, PATINA);
        V3 q = p + d * 5.56;
        cyl(q - UP * 8, q + UP * 7.6, .15);
        for (int j = 0; j < 7; j++) {
            if (roll() < .67)
                lit(j % 3 ? JADE : AMBER, roll(.75, 4));
            else
                paint(BRASS);
            cyl(q + UP * (2.57 + j * .33), q + UP * (2.75 + j * .33), .18);
        }
        V3 top = p + d * 5.7 + UP * 7.64;
        shrub(top, roll(.53, 1.44));
        if (i % 3 == 0) garland(top + d * .51f, roll(1, 6), .24);
    }
    for (int i = 0; i < 11; i++) {
        V3 q = p + UP * 7.58 + jitter(3);
        paint(STEEL);
        cyl(q - UP * 4, q + UP * 4, .42);
        lit(HOT, 3);
        cyl(q + UP * 4, q + UP * 4.19, .44);
    }
    for (float x : {-11.8f, -6.14f, -2.52f, 5.61f, 13.5f}) {
        V3 q = pipe(x, 2.74, -.91);
        paint(STEEL);
        cyl(q, q + UP * 1.73, .045);
        for (float h : {1.36f, 1.74f}) {
            paint(DARK);
            cyl(q + UP * h, q + UP * (h + .077f), .173);
        }
        lit(AMBER, 6);
        cyl(q + UP * 1.4, q + UP * 1.76, .13);
        for (int k = 0; k < 6; k++) {
            V3 u = radial(2 * PI * k / 6) * .128f;
            paint(DARK);
            cyl(q + UP * 1.39 + u, q + UP * 1.77 + u, .014);
            paint(BRASS);
            cyl(q + UP * (1.81 + k * .024), q + UP * (1.84 + k * .024), .158 - .019 * k);
        }
        lamp(q + UP * 1.58 + nearSide * .39, HOT * 7, .24);
    }
    for (float t : {.16f, .27f, .615f, .635f, .91f})
        clamp(t);
    for (int j = 0; j < 42; j++) {
        V3 a = pipe(roll(-15, -10.1), roll(.47, 1.28), roll(1.5, 1.99));
        V3 b = a + UP * roll(.26, .86) + jitter(.31);
        pen(LEAF, MOSS);
        rcone(a, b, .016, .01);
        shrub(a, .34, 14);
        for (int k = 0; k < 5; k++) {
            V3 v = radial(2 * PI * k / 5);
            leaf(b, b + v * .12 + UP * roll(.034, .124), .042, CYAN);
            prims.back().emis = HOT * .38;
        }
        lit(AMBER, 2.17);
        sph(b + UP * .033, .03);
    }
    seeds.s = 77;
    for (int i = 0; i < 450; i++) {
        lit(i % 3 ? SUN : JADE, roll(.5, 3.2));
        sph({roll(-18, 19), roll(19, 39), roll(12, 30)}, roll(.004, .022));
    }
}
