// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace crossing {
using namespace tide;
const P pearl = mix(ice, lime, .34f);
const P gilt = mix(amber, sun, .19f);

// Coordinates follow the sheer of the deck. Let the masts rake aft.
static P deck(float x, float y) { return pt(x, y - .145f * (x - 387)); }
static P bez(P a, P b, P c, P d, float t) {
    float s = 1 - t;
    return a * (s * s * s) + b * (3 * s * s * t) + c * (3 * s * t * t) + d * (t * t * t);
}
struct Vertex {
    P pos;
    float u, v;
};
// Smooth textile coordinates for both the leech and the body of a sail.
template <class Shader> static void triangle(Vertex a, Vertex b, Vertex c, Shader &material) {
    P r = b.pos - a.pos, s = c.pos - a.pos;
    float det = r.x * s.y - r.y * s.x;
    if (fabsf(det) < 1e-7f)
        return;
    int l = std::max(0, int(std::min({a.pos.x, b.pos.x, c.pos.x}) * scale));
    int h = std::min(plate.w - 1, int(std::max({a.pos.x, b.pos.x, c.pos.x}) * scale));
    int t = std::max(0, int(std::min({a.pos.y, b.pos.y, c.pos.y}) * scale));
    int d = std::min(plate.h - 1, int(std::max({a.pos.y, b.pos.y, c.pos.y}) * scale));
    for (int j = t; j <= d; j++)
        for (int i = l; i <= h; i++) {
            float x = (i + .5f) / scale - a.pos.x, y = (j + .5f) / scale - a.pos.y;
            float w = (x * s.y - y * s.x) / det, q = (y * r.x - x * r.y) / det;
            if (w >= 0 && q >= 0 && w + q < 1) {
                float u = a.u + (b.u - a.u) * w + (c.u - a.u) * q;
                float v = a.v + (b.v - a.v) * w + (c.v - a.v) * q;
                material(u, v, plate.p[j * plate.w + i]);
            }
        }
}
template <class Mesh, class Shader> static void cloth(Mesh pos, Shader material, int nu = 120, int nv = 190) {
    std::vector<Vertex> prev(nu + 1), row(nu + 1);
    for (int j = 0; j <= nv; j++) {
        for (int i = 0; i <= nu; i++) {
            float u = float(i) / nu, v = float(j) / nv;
            row[i] = {pos(u, v), u, v};
            if (i && j) {
                triangle(prev[i - 1], prev[i], row[i - 1], material);
                triangle(row[i - 1], prev[i], row[i], material);
            }
        }
        prev.swap(row);
    }
}
template <class Curve> static void line(Curve point, float thickness, P col, float dim = 0) {
    P a = point(0);
    for (int i = 1; i <= 96; i++) {
        P b = point(i / 96.f);
        silk(a, b, thickness, col * (1 - dim * sq(1 - i / 96.f)));
        a = b;
    }
}
static void rope(P a, P b, float slack, float r, P hue, int count = 0) {
    auto cord = [&](float t) { return mix(a, b, t) + pt(0, 4 * slack * t * (1 - t)); };
    line(cord, r, hue);
    for (int i = 1; i <= count; i++) {
        P p = cord(float(i) / (count + 1));
        gem(p, .42f + .36f * h1(i), gilt * (1 + 7 * sq(h1(i + 81))), .74f);
        silk(p, p + pt(0, .85f + 1.05f * h1(i)), .22f, amber * 2);
    }
}
static void spar(P a, P b, float rad) {
    P n = norm(pt(b.y - a.y, a.x - b.x)) * rad;
    int count = int(len(a - b) * 4 / rad);
    for (int i = 0; i <= count; i++) {
        P p = mix(a, b, float(i) / count);
        dab(p, rad, rad, ink * .08f, .81f);
    }
    silk(a, b, rad * .73f, sea * .29f);
    silk(a - n, b - n, rad * .18f, amber * 2.4f);
    silk(a + n, b + n, rad * .21f, ice * 1.81f);
    count = int(len(a - b) / (13 * rad));
    for (int j = 0; j < count; j++) {
        P p = mix(a, b, (j + .27f) / count);
        silk(p - n * 1.2f, p + n * 1.2f, .36f, gilt * 1.4f);
        dotlight(p, .73f * rad, amber * .28f);
    }
}
struct Canvas {
    P a, b, c, d, e, f, g, h;
    float belly, fall;
    P operator()(float u, float v) const {
        P aft = bez(a, b, c, d, v), fore = bez(e, f, g, h, v);
        return mix(aft, fore, u) + pt(belly * v * (1 - v), fall * (.13f + v)) * (4 * u * (1 - u));
    }
};
static void sail(Canvas crv, int index, float power) {
    Rng r{251u + unsigned(index)};
    // Light follows the grain around the rounded shoulders. Each of the
    // broad gores has a separate camber and a stitched, double-fold hem.
    auto shader = [&](float u, float v, P &dst) {
        float U = index == 0 ? 1 - u : u;
        float scallop = U * (1 - U) * 4;
        float warp = v + .08f * scallop * (.2f + v) + .16f * (1 - U) * v;
        float w = fbm2(12 * U, warp * 9 + 28, 4) - .5f;
        float f = fbm2(84 * U + 6 * w, warp * 7, 4) - .5f;
        float q = U + .22f * v * (U - .5f) + .04f * sinf(5 * v) + .07f * w;
        float graze = gauss((q - .74f) * 4);
        float edge = 1 - fmaxf(fabsf(2 * v - 1), fabsf(2 * u - 1));
        float seam = fabsf(fr(U * 11) - .5f) * 2;
        float cord = fabsf(fr(v * 7) - .5f) * 2;
        float ripples = sin((24 * U + 5 * v + 2 * w) * PI) + .5f * cosf(57 * U + 4 * v);
        float tension = gauss((v - .98f) * 4) + gauss((U - .08f) * 5) + gauss(v * 4);
        float fibre =
            .87f + .24f * f + .36f * w + .075f * sin(117 * U + 19 * v + f * 4) + tension * .085f * ripples;
        P low = sea * v3(.45f, .76f, .82f);
        P hue = mix(low, jade, .15f + .83f * graze);
        hue = mix(hue, pearl, .39f * sm(.22f, .78f, U) + .25f * sm(.51f, .16f, v));
        if (index == 2)
            hue = mix(lime, amber, .21f + .71f * graze);
        float broad = (.079f + .76f * graze + .29f * gauss(q * 4) + .19f * sm(.74f, .02f, v));
        float edgeLight = .38f * gauss(edge * 11) + .31f * gauss((U - .98f) * 30);
        P c = hue * ((broad + edgeLight) * fibre * (1 - .24f * sq(seam)) * (.91f + .4f * sm(.55f, 0, v)));
        c += jade * (.11f * gauss((1 - v) * 4));
        c += pearl * ((.07f + .19f * graze) * gauss((seam - .89f) * 10));
        c *= 1 - .46f * fmaxf(sm(.941f, .977f, seam), sm(.976f, .998f, cord));
        c += ice * (.13f * sm(.961f, .987f, cord));
        c *= 1 - .42f * sm(.08f, .074f, edge);
        c += gilt * (.99f * (sm(.019f, .013f, edge) + sm(.005f, .001f, fabsf(edge - .049f))));
        c += pearl * (.82f * sm(.005f, .001f, fabsf(edge - .068f)));
        // Backlighting and refracted sky in the narrow gaps of the weave.
        float transmission = .074f + .057f * gauss(5 * (U - .23f)) + .048f * f;
        float kick = gauss((q - .91f - .03f * sinf(7 * v)) * 17);
        float luff = gauss((q - .41f + .04f * cosf(9 * v)) * 14);
        float pinch = sm(.81f, 1, v) + sm(.36f, .0f, v);
        float ridge = gauss((fr(5 * U + .33f * v + .15f * w + .039f * f) - .6f) * 6) * pinch;
        float shade = .41f + .51f * graze + .42f * sm(.47f, .96f, v);
        shade *= 1 - .47f * ridge - .38f * luff;
        shade *= .61f + .39f * sm(.01f, .08f, v);
        c *= shade;
        c += ice * (.18f * kick + .09f * ridge);
        c += amber * (.31f * gauss((1 - v) * 7) + .28f * gauss((1 - U) * 8));
        dst = dst * transmission + c * power;
    };
    cloth(crv, shader);
    for (int i = 0; i <= 11; i++) {
        float u = i / 11.f;
        line([&](float v) { return crv(u, v); }, i % 11 ? .144f : .47f,
             i % 11 ? pearl * 1.08f : amber * 3.75f);
        gem(crv(u, 1), .57f, gilt * 3.7f);
    }
    for (float v : {.0f, .009f, .96f, 1.f})
        line([&](float u) { return crv(u, v); }, .28f, amber * (v == 0 || v == 1 ? 4 : 1.3f));
    // Inside the cloth, curved filaments cross the seams. They all spring
    // from one corner before dissolving in the wake.
    for (int j = 0; j < 59; j++) {
        float d = dust(r), freq = 4 + 3 * r.f(), V = .45f + .51f * r.f();
        float w = .047f + .159f * sq(r.f()), intensity = .061f + 1.44f * sq(r.f());
        P hue = r.f() < .2f ? amber : ice;
        auto thread = [&](float t) {
            float u = index == 0 ? 1 - t : t;
            float v = .97f - t * (1 - V) - t * (1 - t) * (.48f + .24f * d + .11f * sinf(freq * t + d));
            return crv(u, sat(v));
        };
        line(thread, w, hue * intensity);
        for (int j = 0; j < 17; j++) {
            P p = thread(r.f()) + pt(dust(r), dust(r)) * 2.1f;
            dotlight(p, .08f + .46f * sq(r.f()), hue * sq(r.f()) * 4);
        }
    }
    for (P p : {crv.a, crv.e, crv.h, crv.d})
        flare(p, amber, .88f);
}

static P rail(float u) { return deck(211 + 378 * u, 312 - 34 * powf(fabsf(2 * u - 1), 3.65f) + 6 * u); }
static void hull() {
    Rng r{448};
    auto side = [](float u, float v) {
        P p = rail(u);
        float keel = 342.8f - 18 * sq(2 * u - 1);
        return mix(p, deck(255 + 267 * u, keel), v) + pt(11 * sq(2 * u - 1), 5) * (v * (1 - v) * 4);
    };
    auto panel = [&](float u, float v, P &c) {
        float s = 35 * u + .4f * v;
        float n = fminf(u, 1 - u);
        float a = fbm2(31 * u, 13 * v, 4);
        float glint = gauss((u - .22f) * 22) + gauss((u - .76f) * 17);
        c = ink * .75f + sea * ((.02f + .08f * glint + .145f * v * v) * (.37f + a));
        c += jade * (.049f * gauss((v - .33f) * 4) * a);
        if (fr(v * 8) < .08f || fr(s) < .04f)
            c *= .47f;
        c += gilt * ((.25f + a) * sm(.082f, .098f, v) * sm(.148f, .132f, v));
        c += poppy * (.1f * sm(.14f, .16f, v) * sm(.33f, .31f, v));
        c += jade * (.65f * a * sm(.47f, .49f, v) * sm(.56f, .54f, v));
        if (n < .056f)
            c += gilt * (.29f * sm(.056f, .0f, n) * a);
        c += sea * (.56f * gauss((v - .83f) * 7));
        c += gilt * (.068f * glint);
    };
    cloth(side, panel);
    auto strip = [&](float v, P col, float width) { line([&](float u) { return side(u, v); }, width, col); };
    strip(.0f, amber * 3, .62f);
    strip(.046f, amber * 1.6f, .21f);
    strip(.455f, ice * 1.48f, .31f);
    strip(.507f, jade * 1.1f, .28f);
    strip(.64f, ice * .6f, .14f);
    strip(.69f, ice * .5f, .14f);
    strip(.85f, pearl * 2, .83f);
    for (int i = 0; i < 36; i++) {
        float u = i / 35.f;
        line([&](float v) { return side(u, v); }, .26f, i % 5 ? sea * .69f : amber * 1.32f);
        for (float v : {.08f, .56f})
            gem(side(u, v), .36f, ice * (.81f + 2 * r.f()));
        if (i == 35)
            continue;
        P p = side((i + .5f) / 35, .293f);
        float R = (i % 5 == 1) ? 2.18f : 1.68f;
        line([&](float t) { return p + pt(cosf(2 * PI * t), sinf(2 * PI * t)) * R; }, .23f, amber * 1.5f);
        if (r.f() < .93f) {
            dab(p, R * .72f, R * .72f, gilt * (3 + 8 * sq(r.f())));
            dab(p, 3.4f * R, 2 * R, gilt * .094f);
        }
    }
    for (int i = 0; i <= 86; i++) {
        float u = i / 86.f, h = 5 + 2 * sq(2 * u - 1);
        P p = rail(u), q = p - pt(0, h);
        silk(p, q, .21f, amber * .98f);
        if (!(i % 4)) {
            gem(q, .64f, amber * 3.8f, 1);
            silk(q, q - pt(0, 1.6f), .52f, amber * 1.84f);
        }
    }
    for (float v : {.41f, 1.f})
        line([&](float u) { return rail(u) - pt(0, v * (5 + 2 * sq(2 * u - 1))); }, .21f, amber * 2);
    for (float u : {.0f, 1.f}) {
        line([&](float v) { return side(u, v); }, 1.2f, gilt * 3.6f);
        flare(rail(u), amber, 1.1f);
    }
    for (int i = 0; i < 34; i++) {
        float k = r.f();
        float amp = .13f + 1.34f * sq(r.f());
        line([&](float u) { return side(u, .77f + .18f * sinf(6 * u + 3 * k) + .05f * k); }, .12f,
             jade * amp);
    }
}
static void cutter() {
    Rng r{667};
    P mast = deck(393, 320), top = deck(364, 47), tip = deck(658, 259), stern = rail(0), chock = rail(1);
    P yard = deck(248, 27), gooseneck = deck(371, 113), boom = deck(198, 257), heel = deck(387, 295);
    for (float t : {.26f, .47f, .72f}) {
        P q = mix(top, mast, t);
        rope(q, rail(.045f), 5, .31f, pearl * .88f);
        rope(q, rail(.96f), 6, .26f, gilt * 1.07f);
    }
    rope(top, stern, 9, .47f, gilt * 1.9f, 17);
    rope(top, tip, 11, .41f, gilt * 1.64f, 18);
    rope(top, yard, 5, .18f, gilt * 1.31f);
    rope(top, chock, 11, .26f, ice * 1.24f);

    // A blade of sunset below the two large squares of glass.
    sail({deck(395, 160), deck(416, 215), deck(415, 258), deck(398, 293), deck(408, 174), deck(454, 204),
          deck(539, 256), deck(577, 274), -1, -3},
         2, .62f);
    spar(mast, top, 1.51f);
    spar(yard - pt(8, 5), gooseneck + pt(8, 4), 1.09f);
    spar(boom - pt(6, 0), heel, 1.23f);
    spar(deck(479, 320), tip, 1.22f);
    rope(tip, deck(537, 321), 6, .31f, gilt * 3, 6);

    // The outer filaments peel from the leech in the following wind.
    Rng fringe{775};
    for (int i = 0; i < 61; i++) {
        float v = fringe.f();
        P start = bez(yard, deck(303, 114), deck(285, 201), boom, v);
        float length = 52 + 118 * sq(fringe.f()), lift = 7 * dust(fringe);
        P last = start;
        float w = .049f + .13f * sq(fringe.f());
        P c = (fringe.f() < .28f ? amber : ice) * (.14f + .62f * sq(fringe.f()));
        for (int j = 1; j <= 117; j++) {
            float t = j / 117.f;
            P p = start + pt(-length * t, length * t * .23f + (9 + lift) * sinf(6 * t) * t);
            P color = c * sq(1 - t);
            if (i % 3 == 0)
                silk(last, p, w, color);
            if (fringe.f() < .21f)
                dotlight(p + pt(dust(fringe), dust(fringe)) * 3, .076f + .44f * sq(fringe.f()),
                         color * (1.1f + 4 * sq(fringe.f())));
            last = p;
        }
    }
    sail({yard, deck(303, 114), deck(285, 201), boom, gooseneck, deck(375, 173), deck(385, 248), heel, 18, 6},
         0, 1.41f);
    sail({deck(371, 61), deck(444, 145), deck(461, 205), deck(415, 271), deck(387, 72), deck(558, 124),
          deck(593, 181), deck(594, 244), 25, -12},
         1, 1.52f);
    rope(boom, rail(.13f), 2, .38f, ice * 1.18f);
    rope(deck(415, 271), rail(.44f), 1, .31f, amber);
    rope(deck(594, 244), tip, 3, .41f, gilt * 2.78f, 4);
    rope(deck(594, 244), rail(.82f), 11, .31f, amber * 2);
    rope(deck(594, 244), chock, 4, .32f, amber * 1.5f);
    for (int i = 0; i < 6; i++) {
        P a = mix(top, mast, .18f), b = rail(.34f + .026f * i);
        rope(a, b, 1.5f, .16f, amber * 1.63f);
        if (i == 5)
            for (int j = 2; j < 52; j++) {
                float t = .47f + j * .01f;
                silk(mix(a, rail(.34f), t), mix(a, b, t), .098f, gilt * 1.2f);
            }
    }
    // Bunting and the two tails of silk flicking above the peak.
    for (int j = 0; j < 2; j++) {
        auto streamer = [&](float u, float v) {
            float width = (1 - u) * (8 + 3 * sinf(6 * u));
            return top + pt(-u * (105 - 14 * j),
                            .27f * u * 81 + 7 * j + 9 * sinf(6 * u + j) * u + width * v + 2 * sinf(u * 15));
        };
        cloth(
            streamer,
            [&](float u, float v, P &c) {
                c = (j ? amber : poppy) * (.55f + .91f * sq(sinf(10 * u + 3 * v)));
            },
            96, 3);
        line([&](float u) { return streamer(u, 0); }, .27f, gilt * 2.51f);
    }
    // Wheelhouse glazing and low brass fittings along the windward rail.
    for (int j = 0; j < 2; j++) {
        float u = j ? .61f : .18f;
        auto cab = [&](float a, float b) {
            float height = j ? 9 + .72f * a : 13 + 1.5f * sinf(PI * a);
            return rail(u + (j ? .071f : .116f) * a) - pt(0, height * (1 - b));
        };
        cloth(
            cab,
            [&](float a, float b, P &c) {
                float pane = fr(a * 7);
                float mask =
                    sm(.222f, .258f, b) * sm(.728f, .692f, b) * sm(.15f, .23f, pane) * sm(.91f, .83f, pane);
                float sunbeam = gauss((pane + .34f * b - .54f) * 8);
                P paint = ink + sea * (.052f + .11f * sq(a));
                paint += gilt * ((.43f + 1.4f * sq(h1(int(a * 7) + 13 * j))) * mask *
                                 (.81f + .51f * b + .26f * sunbeam));
                paint += poppy * (.26f * sm(.13f, .09f, b));
                paint += amber * (.35f * gauss((b - .164f) * 81));
                c = mix(c, paint, sm(0, .008f, fminf(a, 1 - a)));
            },
            36, 18);
        line([&](float a) { return cab(a, 0); }, .38f, amber * 2.17f);
        line([&](float a) { return cab(a, .75f); }, .24f, sea * 1.74f);
        if (j)
            continue;
        P at = cab(.29f, 0);
        spar(at, at - pt(0, 5), .85f);
        gem(at - pt(0, 5), .87f, amber * 6, 2);
    }
    for (int i = 0; i < 52; i++) {
        float u = .08f + .79f * r.f();
        P p = rail(u);
        float h = 1.41f + 4.7f * sq(r.f());
        silk(p, p - pt(0, h), h * .33f, sea * .58f);
        gem(p - pt(0, h), .51f, gilt * (2 + 4 * sq(r.f())));
    }
    hull();
    flare(tip, amber, 1.4f);
    flare(top, ice, 1.33f);
    flare(yard - pt(8, 5), ice, 1.17f);
}
} // namespace crossing
