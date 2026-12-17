// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "harbour.h"
#include "nocturne.h"

namespace oldtown {
using namespace port;
static V3 from(float x, float h, float d) {
    return v3((x - 480) * d / 635, h, -d);
}
enum { FLAG = M_USER + 2, TILE, CYPRESS };
static const V3 asphalt = mix(BG, BLUE, .24f), ochre = mix(ORANGE, MAGENTA, .38f) * .27f;
static void materials(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat < FLAG) {
        glazing(pr, h, p, rd, dist, s);
        return;
    }
    if (pr.mat == CYPRESS) {
        float b = fbm3(v3(p.x * 2.6f, p.y * 1.39f, p.z * 2.6f), 5);
        float rim = sm(.61f, .15f, fabsf(dot(h.n, rd)));
        float rimL = .16f + .84f * sq(sat(.5f + .5f * dot(h.n, SUN_DIR)));
        s.alb *= .21f + 2.3f * sq(b);
        s.emis += mix(BLUE, ORANGE, .48f) * (.089f * rimL * rim * sq(b) * 3);
        s.n = norm(h.n + v3(n3(p * 7) - .5f, b - .5f, n3(p * 11.9f) - .5f) * .71f);
        return;
    }
    if (pr.mat == TILE) {
        float u = h.lp.x * 3.28f, v = h.lp.z * 4.15f;
        float ridge = .5f + .5f * cosf(v * 2 * PI);
        float shade = .61f + .38f * h3(floorf(u), floorf(v), pr.seed);
        float line = sm(.024f, .21f, fr(u));
        float tile = .37f + .42f * line + .39f * ridge + .34f * fr(u);
        s.alb *= tile * shade * (.71f + .62f * fbm2(h.lp.x * .86f, h.lp.z * 1.13f, 4));
        s.n = norm(s.n + pr.Wv * (sinf(v * 2 * PI) * .27f) + pr.U * (.37f * (1 - line)));
        s.rough = .59f;
        return;
    }
    float x = p.x, z = p.z;
    float drift = fbm2(.58f * x, .66f * z, 4);
    float v = z * 1.27f, u = x * .94f + .5f * floorf(v);
    float k = h2(int(floorf(u)), int(floorf(v)));
    float cut = sm(.014f, .053f, fminf(fabsf(fr(v + .5f) - .5f), fabsf(fr(u + .5f) - .5f)));
    float shine = sq(.28f + .82f * drift);
    s.alb *= cut * (.59f + .3f * drift + .48f * k);
    float back = night::gauss((x + 75) / 55) * night::gauss((z + 276) / 20);
    float front = night::gauss((x - 48) / 29) * night::gauss((z + 296) / 29);
    float light = .47f * back + .72f * front;
    float bars = fbm2(x * .47f + drift * .98f, z * .127f, 4);
    float radiant = light * sq(sq(bars + .33f)) * (.62f + .76f * k);
    s.emis = mix(night::coral, ORANGE, drift) * ((.12f + .78f * cut) * shine * radiant);
    float trace = .69f + .31f * sin(4.6f * x + .7f * drift);
    float turn = night::gauss((z + 281 + .075f * x + .00054f * x * x) / 3.8f);
    float rim = night::gauss((z + 289 + .068f * x + .00058f * x * x) / .38f);
    float shine2 = .46f + 1.72f * sq(bars);
    s.emis += ORANGE * ((.13f * turn * trace + .096f * rim) * cut * shine * shine2);
    s.n = norm(s.n + v3(.13f * (k - .5f), 0, .19f * (drift - .5f)));
    s.rough = .29f;
}
static void cypress(V3 o, float h, Rng &r) {
    pen(M_PLAIN, metal);
    rcone(o, o + UP * h, .032f * h, .004f * h);
    pen(CYPRESS, mix(BG, LBG, .53f) + GREEN * .035f, .014f, .81f);
    for (int i = 0; i < 25; i++) {
        float t = i / 25.f;
        V3 q = o + UP * (h * (.34f + .59f * t));
        float w = (.69f + .33f * r.f()) * (1.06f - .73f * t) * h * .089f;
        q += spoke(i * 2.4f) * (w * .55f);
        ell(q, v3(w, h * (.16f - .086f * t), w * .91f));
    }
}
static void sconce(V3 q, V3 color, bool near) {
    pen(M_PANEL, metal);
    float h = near ? 5.37f : 3.71f;
    V3 p = q + UP * h;
    rcone(q, p, .145f, .077f);
    cyl(q, q + UP * .82f, .24f);
    cyl(p - UP * .12f, p + UP * .13f, .28f);
    q = p + UP * .61f;
    light(color * 5.7f);
    ell(q, v3(.39f, .68f, .39f));
    pen(M_PANEL, brass);
    dome(q + UP * .37f, v3(.42f, .37f, .42f));
    rcone(q + UP * .72f, q + UP * 1.02f, .063f, .018f);
    if (near) {
        for (int i = 0; i < 5; i++) {
            V3 a = spoke(2 * PI * i / 5);
            rcone(p + a * .28f, q + UP * .43f + a * .36f, .021f, .027f);
        }
        lamp(q + Z * .57f, color * 143, -UP, -.61f, .43f, .29f);
    }
}
static void parapet(V3 a, V3 b, bool fine) {
    V3 e = norm(b - a);
    pen(M_STONE, ochre);
    beam(a, b, .29f, .47f);
    for (float h : {1.4f, 1.75f}) {
        pen(M_PANEL, metal);
        beam(a + UP * h, b + UP * h, .08f, .097f);
    }
    for (float j = 0; j <= len(b - a); j += fine ? .73f : 1.17f) {
        V3 q = a + e * j;
        pen(M_PLAIN, slate);
        cyl(q, q + UP * 1.74f, .052f);
        if (fine) {
            rcone(q + UP * .26f, q + UP * .82f, .162f, .09f);
            cyl(q + UP * 1.02f, q + UP * 1.16f, .14f);
        }
    }
}
static void tenement(V3 q, float yaw, float w, float h, Rng &r, bool near) {
    V3 axis = spoke(yaw), outward = spoke(yaw + .5f * PI);
    V3 pigment = mix(ochre, asphalt, r.f());
    V3 wall = pigment * (1.11f + .94f * r.f());
    V3 t = q + UP * h;
    float power = .62f + 1.13f * r.f();
    V3 color = mix(ORANGE, RED, r.f() * .79f);
    flats(q, w, h, yaw, wall, power, .13f + .16f * r.f(), false);
    pen(M_STONE, wall * .71f);
    boxY(t, v3(w + .36f, .26f, w * .79f + .36f), yaw);
    float peak = w * (.38f + .4f * r.f());
    V3 rid = t + UP * peak;
    float len = w + .51f;
    for (int sign : {-1, 1}) {
        V3 g = t + outward * ((w * .79f + .45f) * sign);
        pen(TILE, mix(metal, RED * .28f, r.f() * .82f));
        beam(rid, g, .22f, len);
        pen(M_PANEL, metal);
        beam(g - axis * len, g + axis * len, .16f, .15f);
        for (int s : {-1, 1})
            beam(rid + axis * (s * len), g + axis * (s * len), .24f, .092f);
        if (sign < 0 || r.f() < .51f)
            continue;
        V3 lintel = g - UP * .54f;
        stripe(lintel - axis * (w - .1f), lintel + axis * (w - .1f), .073f, color * (.45f + 1.45f * r.f()));
    }
    pen(M_PANEL, metal);
    cyl(rid - axis * len, rid + axis * len, .26f);
    for (int side : {-1, 1}) {
        pen(M_STONE, wall);
        Prim g = base();
        g.type = TRI;
        g.c = t + axis * (w * side) - outward * (.79f * w);
        g.U = outward * (1.58f * w);
        g.Vv = outward * (.79f * w) + UP * peak;
        g.Wv = axis * side;
        prims.push_back(g);
    }
    for (int i = 0; i < 2; i++) {
        V3 f = rid + axis * (w * (r.f() * 1.48f - .74f)) + outward * (w * (r.f() - .5f) * .93f);
        pen(M_STONE, wall * .45f);
        boxY(f - UP * .89f, v3(.42f, 2.04f, .54f), yaw);
        pen(M_PANEL, metal);
        boxY(f + UP * 1.19f, v3(.55f, .16f, .63f), yaw);
        for (int k = -1; k <= 1; k += 2) {
            V3 a = f + UP * 1.22f + outward * (k * .27f);
            cyl(a, a + UP * (.41f + .64f * r.f()), .142f);
        }
    }
    if (near) {
        if (r.f() < .37f)
            needle(rid, 3 + 4 * r.f(), .12f, false);
        for (float level = 3.2f; level < h - 1; level += 3.3f) {
            if (r.f() > .51f)
                continue;
            V3 j = q + UP * level + outward * (w * .79f + .37f);
            pen(M_STONE, wall * .79f);
            boxY(j, v3(w * .83f, .14f, .76f), yaw);
            parapet(j - axis * (w * .83f) + outward * .66f, j + axis * (w * .83f) + outward * .66f, false);
        }
    }
}
// The copper cupolas have two open drums. A small lantern hangs between
// the columns and a slender pole continues the line of each rib.
static void cupola(V3 o, float w, float h) {
    float k = w / 8;
    V3 plaster = mix(asphalt, ochre, .63f);
    flats(o, w, h, 0, plaster, .91f, .24f, true);
    V3 top = o + UP * h;
    for (int i = 0; i < 16; i++) {
        V3 r = spoke(i * PI / 8) * w;
        pen(M_STONE, plaster);
        cyl(o + r, top + r, .47f * k);
    }
    for (int storey = 0; storey < 2; storey++) {
        float rise = (storey ? 7.4f : 9.7f) * k;
        pen(M_PANEL, slate);
        cyl(top - UP * (1.21f * k), top + UP * (1.37f * k), w + 1.85f * k);
        for (int i = 0; i < 16; i++) {
            V3 e = spoke(i * PI / 8);
            V3 p = top + e * w;
            pen(M_STONE, plaster * 1.2f);
            cyl(p, p + UP * rise, .42f * k);
            cyl(p + UP * (rise - 1.44f * k), p + UP * rise, .79f * k);
            if (i % 2) {
                V3 q = p + UP * (1.61f * k);
                stripe(q, q + UP * ((storey ? 2.8f : 4.7f) * k), .22f * k, ORANGE * 2.2f);
            }
        }
        light(mix(RED, ORANGE, .69f) * 1.72f);
        cyl(top, top + UP * rise, w * .73f);
        for (int i = 0; i < 24; i++) {
            pen(M_PANEL, metal);
            V3 r = spoke(i * PI / 12) * (.74f * w);
            cyl(top + r, top + r + UP * rise, .083f * k);
        }
        for (float t : {.32f, .68f, .76f}) {
            pen(M_PANEL, brass);
            ring(top + UP * (t * rise), UP, .74f * w, .084f * k, 32);
        }
        top += UP * rise;
        pen(M_PANEL, metal);
        cyl(top - UP * (.32f * k), top + UP * (1.12f * k), w + 1.17f * k);
        w *= .81f;
    }
    w *= 1.29f;
    float lift = w * 1.71f;
    pen(M_PANEL, slate);
    dome(top, v3(w, lift, w));
    for (int i = 0; i < 32; i++) {
        float ang = i * PI / 16;
        V3 a = spoke(ang), last = top + a * w;
        for (int j = 1; j <= 12; j++) {
            float t = j * PI / 24;
            V3 b = top + a * (w * cosf(t)) + UP * (lift * sinf(t));
            if (i % 2 == 0)
                stripe(last, b, .079f * k, amber * (i % 4 ? .47f : 1.09f));
            else {
                pen(M_PANEL, brass * .59f);
                rcone(last, b, .132f * k, .132f * k);
            }
            last = b;
        }
    }
    for (float a : {.1f, .19f, .84f, 1.36f}) {
        pen(M_PANEL, brass);
        ring(top + UP * (lift * sinf(a)), UP, w * cosf(a), .13f * k, 64);
    }
    top += UP * lift;
    pen(M_PANEL, brass);
    sph(top, 1.14f * k);
    needle(top, w * 1.37f, .21f * k, false);
}
static void stairs(V3 o, int count, float width) {
    for (int j = 0; j < count; j++) {
        V3 q = o + Z * (.48f * j) - UP * (.228f * j);
        pen(M_STONE, ochre * .67f);
        box(q - UP * .19f, v3(width, .19f, .254f));
        for (int s : {-1, 1}) {
            V3 edge = q + X * (s * width);
            box(edge, v3(.46f, .7f, .42f));
            if (j % 10 == 0)
                pin(edge + UP * .81f, .197f, ORANGE * 2.8f);
        }
    }
}

// Holm oaks on the corners of the steps. Small clusters break up
// the edges of the dense canopies against the lit ground.
static void oak(V3 base, float h, Rng &r) {
    pen(M_PLAIN, metal);
    float yaw = 2 * PI * r.f();
    V3 fork = base + UP * (.46f * h) + spoke(yaw) * (.041f * h);
    rcone(base, fork, .043f * h, .028f * h);
    for (int i = 0; i < 7; i++) {
        V3 radial = spoke(yaw + i * 2.4f);
        float t = (i + .5f) / 7;
        V3 b = fork + (radial * (.13f + .19f * t) + UP * (.47f - .32f * t)) * h;
        pen(M_PLAIN, metal);
        rcone(fork, b, .019f * h, .007f * h);
        V3 c = mix(BG, BLUE, .086f) + mix(GREEN, RED, r.f() * .74f) * .105f;
        pen(CYPRESS, c, .01f, .76f);
        for (int k = 0; k < 19; k++) {
            V3 u = spoke(k * 2.4f);
            V3 p = b + h * (u * (.176f * r.f()) + UP * ((r.f() - .5f) * .16f));
            float a = (.043f + .098f * r.f()) * h;
            ell(p, v3(a, a * .69f, .87f * a));
            if (k % 2 == 1) {
                for (int j = 0; j < 5; ++j) {
                    float z = .19f + .22f * r.f();
                    ell(p + (u + UP * (.68f * night::dust(r))) * a, v3(z, z * .83f, z));
                }
            }
        }
    }
}
static void garden(V3 o, float radius, int side, Rng &r) {
    pen(M_STONE, slate);
    for (int i = 0; i < 6; i++) {
        cyl(o - UP * 5, o + UP * (.24f * (i + 1)), radius + 2 - .43f * i);
    }
    V3 top = o + UP * 5;
    cyl(o, top, radius - .43f);
    pen(M_PANEL, ochre);
    cyl(top - UP * .59f, top, radius);
    auto edge = [&](float u) { return top + spoke(.5f * PI + side * u) * radius; };
    for (int i = 0; i < 20; i++) {
        float t = -.1f + i * .12f;
        V3 q = edge(t);
        parapet(q, edge(t + .12f), false);
        if (i % 4 == 1) {
            sconce(q, amber, true);
            stripe(q - UP * 1.1f + norm(q - top) * .2f, q - UP * 3.2f + norm(q - top) * .2f, .124f, ORANGE);
        }
        if (i % 3 == 0) {
            V3 base = mix(top, q, .75f);
            oak(base, 8.3f + 6 * r.f(), r);
        }
    }
    for (int i = 0; i < 8; i++) {
        V3 q = mix(top, edge(r.f() * 2.5f), .33f + r.f() * .27f);
        if ((i % 2) == 0)
            cypress(q, 16 + 8 * r.f(), r);
        else
            oak(q, 13 + 7 * r.f(), r);
    }
}
static void steps() {
    Rng r{6203};
    // Broad stone piazza where the hillside levels off.
    pen(FLAG, asphalt);
    box(v3(0, 28, -349), v3(310, 30, 101));
    for (int side : {-1, 1}) {
        for (int i = 0; i < 8; i++) {
            float d = 276 + 25 * i, h = 74 - 5 * i;
            float x = 155 + 10 * sinf(.56f * i);
            V3 p = v3(side * (x + 72), h, -d);
            pen(M_STONE, ochre);
            box(p - UP * 39, v3(72, 39, 12.5f));
            V3 q = p - X * (side * 72);
            parapet(q + Z * 12.5f, q - Z * 12.5f, false);
            sconce(q, mix(amber, RED, r.f() * .46f), true);
            if (i % 2 == 1)
                cypress(q + Z * 6.6f, 11 + 12 * r.f(), r);
            for (float z = 10; z < 130; z += 17.9f) {
                float w = 5.43f + 1.93f * r.f();
                V3 g = q + X * (side * z) + Z * (r.f() - .5f) * 5;
                tenement(g, .35f * r.f() * side, w, 10.2f + 3.36f * floorf(r.f() * 4), r, i < 4);
                sconce(g + Z * 9.8f, amber, false);
            }
        }
    }
    cupola(from(872, 45, 428), 11.2f, 73);
    for (int k = 0; k < 2; k++) {
        V3 o = from(56 + k * 32, 44, 378 + 17 * k), q = o + UP * (61 - 17 * k);
        flats(o, 6, 61 - 17 * k, .21f, asphalt, .63f, .37f, false);
        pen(M_PANEL, metal);
        boxY(q, v3(7, .62f, 6), .21f);
        for (int j = 0; j < 8; j++) {
            V3 r = spoke(j * .25f * PI) * 5.2f;
            pen(M_PANEL, metal);
            rcone(q + r, q + UP * 19, .68f, .12f);
            stripe(q + r * 1.06f, q + UP * 17, .079f, amber * 1.4f);
        }
        needle(q + UP * 15, 8, .31f, false);
    }

    auto border = [](float x) {
        float d = 241 + .00116f * x * x + sin(x * .024f) * 6.8f;
        return v3(x, 58, -d);
    };
    for (float x = -186; x <= 186; x += 12.4f) {
        V3 q = border(x), a = border(x - 6.2f), b = border(x + 6.2f);
        pen(M_STONE, slate);
        beam(a - v3(.57f, 9, 5), b - v3(-.57f, 9, 5), 9, 8);
        if (fabsf(x) >= 37) {
            parapet(a, b, true);
            sconce(q, mix(ORANGE, YELLOW, r.f() * .47f), true);
            if (r.f() < .45f)
                cypress(q + X * 3.1f, 10 + 9 * r.f(), r);
        } else
            stairs(q, 32, 6.18f);
    }
    garden(v3(-162, 58, -281), 22, -1, r);
    garden(v3(150, 58, -303), 32, 1, r);
    for (int j = 0; j < 4; j++) {
        V3 a = v3(121 + 13 * j, 58, -269 - 11 * j);
        if (j < 2)
            oak(a, 9 + r.f() * 6, r);
        V3 b = v3(-114 - 11 * j, 58, -264 + 2 * j);
        oak(b, 7 + 5 * r.f(), r);
    }
    for (int j = 0; j < 3; j++) {
        float d = 218 - j * 22;
        for (float x = -185; x < 180; x += 18) {
            if (x > -55 && x < 42)
                continue;
            float w = r.f() * 1.6f + 6.3f;
            V3 o = v3(x, 51 - j * 8, -d - .00068f * x * x);
            tenement(o, .24f * r.f() - .0011f * x, w, 11 + 3.32f * floorf(4 * r.f()), r, true);
        }
    }
    cupola(from(42, 55, 198), 11, 43);
    // The evening lamps brush the faces of the houses and the stones
    // below the lanterns of the stair.
    for (int side : {-1, 1}) {
        for (int j = 0; j < 6; j++) {
            V3 q = v3(side * (151 + 10 * sinf(.56f * j)), 76 - 4.1f * j, -276 - 25 * j);
            lamp(q, ORANGE * 281, -UP, -1, -1, .86f);
            if (j % 2) {
                V3 p = q + X * (side * 61) + Z * 11;
                lamp(p, RED * 276, -UP, -1, -1, .78f);
            }
        }
    }
    for (float x = -165; x < 176; x += 21) {
        V3 q = border(x) + v3(0, 5, -3);
        lamp(q, amber * (181 + 145 * r.f()), -UP, -.7f, .31f, .33f);
    }
}
} // namespace oldtown
