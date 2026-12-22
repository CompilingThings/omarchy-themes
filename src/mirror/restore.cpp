// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#define MIRROR_SHIFT (53.f / 540)
#include "radiance.h"

namespace dawn {
using namespace night;
constexpr float F = 624, H = 21, horizon = 323;
const V3 jade = GREEN * v3(.12, 1.62, .87), teal = CYAN * v3(.16, 1.21, 1.42), ice = BCYA * v3(.73, 1.35, 1.31),
         rose = RED * v3(1.44, .36, .71), pink = BRIGHT_RED * v3(1.33, .86, .88),
         peach = ORANGE * v3(1.69, .93, .44), lilac = MAGENTA * v3(.67, .47, .94),
         dusk = BLUE * v3(.31, .33, .51), glass = LBG * v3(1.2, 1.62, 3.76), slate = BLUE * v3(.24, .32, .46);
V3 at(float x, float y, float z) { return v3((x - 480) * z / F, H + (horizon - y) * z / F, -z); }
V3 quay(float x, float z) { return v3((x - 480) * z / F, 0, -z); }
void glow(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
Img skyMap;
constexpr float sunX = 259, sunY = 304;
V3 skyLight(float x, float y) {
    float dx = x - sunX, dy = sunY - y;
    float h = horizon - y, sun = gauss(dx / 336);
    float u = x * .0044f, v = y * .0083f;
    float air = fbm2(u, v, 5), lo = fbm2(u * 2.25f - air, v * 3.25f + air * 1.5f, 7);
    float upper = sm(0, 316, h + 37 * (air - .5));
    V3 c = mix(dusk * .51f, BLUE * v3(.012, .031, .072), upper) * (.64f + .65f * air);
    c += lilac * (gauss((h - 82) / 103) * (.15f + .16f * sun));
    c += rose * (gauss((h - 30) / 73) * (.093f + .37f * sun));
    c += peach * (gauss(h / 57) * (.27f + .6f * sun));
    // Two cloud decks, each picking up a sliver of sun at its base.
    for (int i = 0; i < 2; ++i) {
        float z = i ? 1.f : .53f, rot = i ? .14f : -.075f;
        float b = (y + rot * x + lo * 33) * .079f;
        float q = fbm2(.018f * x * z + 7 * i + air * 1.3f, b * z, 6);
        float curl = fbm2(x * .039 * z + 1.5 * q, b * z * 1.56 + q * 1.7, 7);
        float cloud = q * .39f + lo * .26f + curl * .35f;
        float alpha = sm(.459f, .657f, cloud) * sm(-5, 44, h);
        float rim = gauss((cloud - .51) / .049);
        float warmth = (.29f + sun) * gauss((h - 66) / 112);
        V3 illum = mix(dusk * (.17f + curl * .12f), lilac * .31f, rim) * (1 - .82f * upper);
        illum += mix(rose, peach, .58f * rim) * ((.106f + .93f * rim * curl) * warmth);
        c = mix(c, illum, alpha * .89f);
    }
    float radius = sqrtf(dx * dx + dy * dy);
    c += peach * (1.69f * gauss(radius / 48) + .33f * gauss(radius / 122));
    float horizonMask = 1;
    // Several islands disappearing into the marine layer.
    for (int i = 0; i < 6; ++i) {
        float a = x * (.009f - i * .00091f) + i * 24.6f;
        float hill = .67 * fbm2(a, 7.1, 8) + .55 * fbm2(a * 2, 3.6, 7);
        float edge = sm(390, 0, x) + sm(248, 701, x);
        float top = (hill - .22f) * (148 - i * 16) * (.24f + edge * 1.47f) - 5 - i * 1.9f;
        top *= 1 - .63f * gauss(dx / 87);
        horizonMask = fminf(horizonMask, sm(top - .1f, top + .38f, h));
        float mist = sat(.83f - .15f * i + .16f * sun);
        V3 tint = mix(dusk, lilac, .52f * sun);
        V3 rock = tint * (.32f - .052f * i) + peach * (.28f * mist * sun);
        c = mix(c, rock, sm(top + .45f, top - .08f, h) * (1 - mist * .82f));
    }
    c += mix(peach, FG, .51) * (5.4f * horizonMask * sm(13.2f, 12.82f, radius));
    c += peach * (sun * (.12f * gauss(h / 16) + .46f * gauss(radius / 82)));
    c *= .48f + .73f * sun;
    return c;
}
// Match the last strip of open water to the sea mist under the islands.
// The horizon of the finite water plane falls just below the optical horizon.
V3 marine(V3 col, float sx, float sy) {
    float x = 480 + sx * 540;
    if (x > 422)
        return col;
    float y = 270 - sy * 540;
    float shore = horizon + (F * H / T_FAR) * sqrtf(1 + sq(sx * 540 / F));
    float dy = y - shore;
    float bank = sm(-3.8f, -.16f, dy) * sm(9.8f, .1f, dy) * sm(422, 356, x);
    if (bank <= 0)
        return col;
    float sun = gauss((x - sunX) / 201.f);
    float vapour = fbm2(.086f * x, .64f * y, 4);
    V3 mist = lilac * .084f + peach * ((.049f + .28f * sun) * (.88f + .26f * vapour));
    mist += pink * (.28f * gauss((x - sunX) / 31));
    return mix(col, mist, bank);
}
void morning() {
    scale = 4;
    skyMap = {scale * 960, scale * 332, {}};
    skyMap.p.resize(skyMap.w * skyMap.h);
#pragma omp parallel for schedule(dynamic)
    for (int j = 0; j < skyMap.h; ++j)
        for (int i = 0; i < skyMap.w; ++i)
            skyMap.p[j * skyMap.w + i] = skyLight((i + .5f) / scale, (j + .5f) / scale);
}
} // namespace dawn

namespace dawn {
enum { PANE = M_USER, TILE, STONE, ASSEMBLY, FRAME };
void skin(const Prim &pr, const Hit &hit, V3 p, V3 d, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, hit, u, v, hu, hv);
    int id = pr.seed * 7 + hit.face;
    float w = u + hu, y = v + hv, edge = fminf(hu - fabsf(u), hv - fabsf(v));
    float left = sat(-s.n.x + .093f);
    float caught = gauss((p.x - 65) / 49) * gauss((p.y - 105) / 58) * gauss((p.z + 399) / 98);
    float rain = fbm2(1.3f * u + id % 41, .072f * v, 4);
    s.alb *= .41f + rain;
    s.emis += rose * (caught * (.034f + .21f * left) * (.64f + .48f * rain));
    if (pr.type == BOX && hit.face % 3 == 1) {
        s.alb *= .34f + .27f * n2(u, v);
        if (pr.mat == ASSEMBLY)
            s.emis += rose * ((.29f + .87f * sm(.24f, .02f, edge)) * pr.par);
        return;
    }
    if (pr.mat == TILE || pr.mat == STONE || pr.mat == FRAME) {
        float a = fr(w / 2.31f), b = fr(y / 1.26f);
        float veil = (.56f + .74f * rain) * (.74f + .43f * h3(id, floorf(w / 2.31f), floorf(y / 1.26f)));
        if (a < .026f || b < .055f)
            veil *= .39f;
        s.alb *= veil * (.73f + .46f * n2(12 * w, 12 * y));
        if (pr.mat == STONE) {
            s.alb *= .43f + .36f * sm(0, 3, p.y);
            s.emis += jade * (pr.par * gauss((v - hv + .1f) / 1.2f) * .114f * veil);
        } else {
            s.emis += mix(peach, ice, pr.par) * ((.034f * left + .015f * pr.par) * veil);
            if (edge < .128f)
                s.emis += mix(pink, jade, pr.par) * (.045f + .24f * pr.par + .23f * left);
            if (pr.mat == FRAME && a > .28f && a < .76f && b > .26f && b < .43f)
                s.emis += teal * (pr.par * .55f);
        }
        return;
    }
    bool fresh = pr.mat == ASSEMBLY;
    float pitch = fresh ? 1.29f : 1.1f + .93f * h1(id);
    int n = std::max(1, int(2 * hu / pitch)), m = std::max(1, int(2 * hv / 2.11f));
    float a = w * n / (hu * 2), b = y * m / (hv * 2);
    int i = floorf(a), j = floorf(b);
    float f = h3(i, j, id), strip = h2(i, id), row = h2(j, id);
    float d1 = fabsf(fr(a) - .5f), d2 = fabsf(fr(b) - .5f);
    float group = h3(i / 3, j / 4, id);
    float k = .41f * f + .32f * group + .18f * row + .09f * strip;
    float live = fresh ? 0 : pr.par;
    V3 col = mix(teal, jade, strip);
    float glint = gauss((left - .35) / .18f);
    s.alb *= (.31f + .55f * strip + .34f * row) * (.34f + .47f * group);
    s.emis += mix(lilac, peach, left) *
              ((.008f + .054f * left + .12f * glint) * (.4f + strip) * (.31f + .53f * f + .37f * rain));
    if (d1 > .444f || d2 > .41f) {
        s.alb *= .49f;
        s.emis *= .31f;
    } else {
        float frame = fr(a * 3) < .079f ? .16f : 1.f;
        float blind = d2 < .21f + .17f * strip ? 1.f : .12f;
        V3 lit = group > .84f ? mix(peach, pink, row) : col;
        s.emis += lit * (live * frame * blind * (.087f + (k > .51f ? .35f + 1.68f * sq(f) : 0.f)));
        if (fresh)
            s.emis += mix(rose, peach, row * .56f) * (pr.par * (.16f + frame * blind * (k * k + .21f)));
    }
    if (fresh)
        s.emis += pink * (pr.par * (2.4f * sm(.19f, .041f, edge) + .094f));
    else if (edge < .115f)
        s.emis += mix(rose, ice, live) * (.038f + live * .33f);
}
void material(int kind, float t, float factor = 1) {
    pen(kind, glass * factor);
    penPar = t;
}
void skyline() {
    Rng rng{18627};
    auto r = [&]() { return rng.f(); };
    // The city curls away into haze around the bay.
    for (int band = 0; band < 6; ++band) {
        float z = 539.f + band * 186.f;
        float start = 506 - band * 27;
        material(STONE, 0);
        box(quay((start + 1066) * .5f, z), v3((1066 - start) * z / (2 * F), 5, 81));
        for (float x = start + 10; x < 1050;) {
            float d = z + r() * 104 - 33;
            float w = 8 + r() * 23;
            float q = r(), h = 17 + (32 + sq(q) * 131) * sm(333, 593, x);
            h *= 1 - .62f * gauss((x - 639) / 102);
            float active = sm(457, 554, x) * sm(801, 673, x) * (.23 + r() * .31);
            V3 p = quay(x, d);
            float rot = -.58f + r() * 1.03f;
            float a = 0, depth = w * (.59f + .62f * r());
            int levels = int(h / 61) + 1;
            for (int i = 0; i < levels; ++i) {
                float b = i + 1 == levels ? h : h * (.74 + i * .14f);
                material(PANE, active, .5f + r());
                boxY(p + UP * ((a + b) * .5f), v3(w, (b - a) * .5f, depth), rot);
                material(TILE, active);
                boxY(p + UP * b, v3(w + .45, .48, depth + .45), rot);
                if (active > .3 && r() > .45) {
                    glow(mix(teal, jade, r()) * active * 2.38);
                    boxY(p + UP * (b - .72), v3(w + .41, .16, depth + .41), rot);
                }
                w *= .69;
                depth *= .68;
                a = b;
            }
            material(TILE, active);
            boxY(p + UP * h, v3(w * .53, 1.84, depth * .68), rot);
            for (int k = 0; k < 3; ++k) {
                V3 b = p + v3((r() - .5) * w, h + .26, (r() - .5) * depth), t = b + UP * (1.4f + r() * 13);
                pen(M_PLAIN, slate);
                cyl(b, t, .18);
                if (active > .41 && r() > .68) {
                    glow(peach * 2.3);
                    sph(t, .47);
                }
            }
            if (d < 1100) {
                material(FRAME, active);
                V3 origin = p + UP * h;
                boxY(origin, v3(w * .28, 3.56, depth * .51), rot);
                for (int k = 0; k < 4; ++k) {
                    float u = w * (h2(band, k + int(x)) - .5f), v = depth * (h2(k + 33, int(x)) - .5f);
                    V3 q = origin + v3(u, 1.86f, v);
                    cyl(q, q + UP * (1 + 5.4 * sq(h2(int(x), k))), .72f);
                }
            }
            x += (18 + 26 * r()) * F / z;
        }
    }
}
constexpr float yaw = -.267f;
const V3 U = {cosf(yaw), 0, sinf(yaw)}, W = {-sinf(yaw), 0, cosf(yaw)}, base = quay(625, 428);
V3 place(float a, float b, float c) { return base + U * a + UP * b + W * c; }
void block(float a, float b, float c, float w, float h, float d) {
    boxF(place(a, b, c), v3(w, h, d) * .5f, U, UP, W);
}
void lantern() {
    // A stepped archive with a spine of lift shafts. The top is still
    // a steel skeleton. Each lower row has received a different number of bays.
    Rng rng{71551};
    auto r = [&]() { return rng.f(); };
    material(TILE, .42);
    block(0, 78, -4, 27.8, 152, 21);
    for (int k = -2; k <= 2; ++k) {
        float height = 166 - 9 * abs(k);
        material(FRAME, .19);
        block(k * 5.6f, height * .5f, -2, 4.87, height, 15);
        material(TILE, .5);
        block(k * 5.6f, height + 1.5f, -2, 3.69, 3.13, 12.61);
        V3 foot = place(k * 5.6, height + 2, -2), tip = foot + UP * (k ? 8 : 24);
        pen(M_PANEL, slate);
        cyl(foot, tip, k ? .24 : .49);
        cyl(foot, mix(foot, tip, .48), k ? .54 : 1.14);
        glow(rose * 3);
        sph(tip, .54);
    }
    for (int i = -6; i <= 6; ++i) {
        int n = 19 - std::max(0, abs(i) - 1) * 2;
        float t = i * 6.63f, h = 7.53f;
        float front = (n - 7) * .71f;
        float live = 13.7f + i * .83f + (r() - .5) * 2.7;
        float d = 12.37f + front;
        for (int j = 0; j < n; ++j) {
            float k = live - j, y = h * (j + .5f) + 6;
            float lit = sm(-.23, 1.3, k);
            bool arriving = k <= .85 && k > -2.1;
            float width = 6.57;
            if (k < -.58) {
                material(FRAME, 0);
                block(t, y - h * .5, 0, width, .36, 2 * d);
                for (int side : {-1, 1}) {
                    V3 a = place(t - 3.19, y - h * .5, side * (d - .25));
                    beam(a, a + U * 6.41f + UP * h, .13, .16);
                    block(t + 3.15, y, side * (d - .25), .39, h, .39);
                }
                if (!arriving || r() < .39f)
                    continue;
            }
            float delta = k < 0 ? sq(k) * (2.1f + 3.64f * r()) : 0;
            float x = t - delta, z = delta * .64f;
            y += delta * (.3f + .64f * r());
            if (arriving)
                material(ASSEMBLY, .79f + r() * 1.67f);
            else
                material(PANE, lit * (.83 + .67f * r()), .54f + .81f * r());
            block(x, y, z, width, h - .12f, 2 * d);
            material(FRAME, lit);
            block(x, y - h * .5f + .14f, z, width + .05f, .34f, 2 * d + .43f);
            material(TILE, lit);
            block(x + 3.01, y, z + d, .53, h, .87);
            if (arriving || j % 3 == 1) {
                glow(arriving ? pink * 3.1f : mix(teal, ice, r()) * (lit * 1.61f));
                block(x, y - h * .5f + .033f, z + d + .26f, width, .134, .132);
            }
            if (j % 3 == 0 || i % 2 == 0) {
                glow(arriving ? rose * 3.67f : jade * (2.66f * lit));
                block(x + 2.67, y, z + d + .12, .18, h - .07, .21);
            }
        }
        for (int s : {-1, 1}) {
            float hgt = n * h + 7;
            material(FRAME, .08);
            block(t + 3.18, hgt * .5, s * (d + .38), .44, hgt, .67);
            glow(jade * .93f);
            block(t + 3.18, h * .5 * std::min(live, float(n)), s * (d + .76), .2, h * std::min(live, float(n)),
                  .24);
        }
    }
}
} // namespace dawn

namespace dawn {
void seawall() {
    Rng rng{8492};
    auto r = [&]() { return rng.f(); };
    for (int i = 0; i < 6; ++i) {
        float x = 520 + i * 94, z = 448 - i * 41, w = 52 * z / F;
        float active = sm(866, 661, x);
        V3 p = quay(x, z);
        material(STONE, active);
        box(p, v3(w, 5.86, 61));
        material(FRAME, active);
        box(p + UP * 6, v3(w + .45, .53, 61.94));
        if (active > .05) {
            glow(jade * active * 2.6f);
            box(p + UP * 5.52, v3(w + .5, .085, 62));
        }
        for (float u = -w + 1; u < w; u += 6.2f) {
            V3 b = p + Z * 62 + X * u;
            material(STONE, active);
            cyl(b, b + UP * 6, .6);
            pen(M_PANEL, slate);
            cyl(b + UP * 6, b + UP * 8.63, .12);
            if (u + 6.2 < w) {
                for (float height : {6.99f, 7.5f})
                    beam(b + UP * height, b + UP * height + X * 6.2, .047, .056);
            }
            if (r() < active) {
                glow(peach * 4);
                cyl(b + UP * 8.44f, b + UP * 9.06f, .29);
            }
        }
        for (int j = 0; j < 6; ++j) {
            float width = w * (.11f + .053f * r());
            float height = 8 + sq(r()) * (i == 1 || i == 2 ? 11 : 47);
            V3 foot = p + X * (w * (j - 2.5) / 3) + Z * (32 + 14 * r());
            material(PANE, active * (.17f + .39f * r()));
            box(foot + UP * (5 + height * .5), v3(width, height * .5, 9));
            material(TILE, active);
            box(foot + UP * (5 + height), v3(width + .16f, .4, 9.5));
            pen(M_PANEL, slate);
            box(foot + UP * (5.7f + height), v3(width * .53f, .76f, 4.2f));
            if (r() < active) {
                glow(mix(jade, teal, r()) * (.51f + r()));
                box(foot + UP * (4.51f + height), v3(width + .12, .093, 9.18));
            }
        }
    }
    material(STONE, 1);
    box(quay(625, 425), v3(63, 6, 52));
}
void water(V3 p, float dist, Surf &s) {
    float x = p.x, z = p.z;
    float swell = fbm2(.11f * x, .19f * z, 4);
    float u = x - .35f * z + 1.7f * swell, v = z + .21f * x + 2.5f * swell;
    float ripple = fbm2(.39f * u, v * 1.53f, 4);
    float a = (.031f + .146f * swell) * (fbm2(.12f * u, v * .65f, 5) - .5f) + .048f * (ripple - .5f);
    float b = .062f * (fbm2(.26f * u, v * .34f, 4) - .48f);
    s.n = norm(v3(b + .18f * a, 1, a - .14f * b));
    s.alb = glass * .46f;
    s.refl = .16;
    s.rough = .028f;
}
void signal() {
    plate = {960 * scale, 380 * scale, {}};
    plate.p.resize(plate.w * plate.h);
    Rng rng{7883};
    auto r = [&]() { return rng.f(); };
    Path route{{-35, 305, 0}, {92, 279, 0},  {236, 239, 0}, {376, 247, 0},
               {484, 229, 0}, {554, 186, 0}, {619, 157, 0}};
    for (int j = 0; j < 93; j++) {
        float spread = j < 24 ? .14 : 1.f;
        float phase = r() * 6.28, w = r() * 8, y = spread * dust(rng) * 25;
        float sink = spread * dust(rng) * 52, drift = dust(rng) * 16;
        auto track = [&](float t) {
            return route(t) +
                   pt(drift * t, y * (1 - t) + sinf(phase + t * w) * (1.67 + 14.7 * spread) + sink * t * t * t);
        };
        float width = .085f + .23f * sq(r()) + (j < 7 ? .88f : .0f);
        V3 c = mix(rose, j % 3 ? pink : peach, r() * .84f) * (j < 24 ? 1.46f : .47f);
        V3 a = track(0);
        for (int i = 1; i <= 370; i++) {
            float t = i / 370.f;
            V3 p = track(t);
            float pulse = sq(sm(.41f, 1.f, sinf(t * 21.f + phase)));
            float power = (.42f + .47f * t + .94f * pulse) * sm(1, .92, t);
            silk(a, p, width, c * power);
            if (j < 6) {
                silk(a, p, 4, rose * (.127f * power));
                silk(a, p, 12, rose * (.023f * power));
            }
            a = p;
        }
        for (int i = 0; i < 9; ++i) {
            float t = r();
            V3 q = track(t);
            float rad = .18f + .78f * sq(r());
            gem(q, rad, mix(pink, peach, r()) * (3.4f * r()), .43f);
            silk(q, track(t - .012f * r()), rad * .55f, rose * 1.28f);
        }
    }
    gem(pt(585, 172), 3.1, peach * 5.76f, 1);
    dotlight(pt(589, 169), 28, rose * .86f);
    // At the receiving end the packets take on the shape and orientation
    // of the wall panels. Cast and reflect them like the completed building.
    for (int i = 0; i < 761; ++i) {
        float t = .46f + .54f * sqrtf(r());
        V3 q = route(t);
        float y = q.y + dust(rng) * (24 + 54 * powf(t, 5));
        float z = 291 + r() * 109, x = q.x + 61 * t * dust(rng);
        float side = (.26f + 6.91f * sq(sq(r()))) * (.09 + .91 * sm(.63, 1, t));
        if (side > 1.23f)
            material(ASSEMBLY, .58f + .94f * r());
        else
            glow(mix(pink, peach, r()) * (1.31f + 3 * r()));
        boxY(at(x, y, z), v3(side, side, side) * (z * .51f / F), yaw + .53f * dust(rng));
    }
}
V3 air(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.08f)
        return {};
    float t = (-344.f - o.z) / d.z;
    if (t < 0 || t > dist)
        return {};
    V3 p = o + d * t;
    float x = 480 + F * p.x / 344.f, y = horizon - F * (p.y - H) / 344.f;
    if (x < 0 || x > 960 || y < 0 || y > 378)
        return {};
    return read(x, y);
}
} // namespace dawn
#include "quay.h"
static V3 sky(V3 d) {
    using namespace dawn;
    if (d.z > -.12f)
        return dusk * .091f;
    return sample(skyMap, 480 - F * d.x / d.z, horizon + F * d.y / d.z);
}
static void build_scene() {
    using namespace dawn;
    cam = {v3(0, H, 0), -Z, X, UP, F / 540.f};
    FILTER = marine;
    GROUND_USER = water;
    USER_SURF = skin;
    EMIT = air;
    FOG_S = .00131;
    FOG_H = 107;
    FOG_AMB = mix(lilac, peach, .2) * .108;
    FOG_G = .34;
    SUN_ON = true;
    SUN_COL = peach * .79f;
    SUN_DIR = norm(v3(sunX - 480, horizon - sunY, -F));
    SUN_SOFT = .024f;
    AMB_SKY = dusk * 1.16;
    AMB_GND = lilac * .11;
    T_FAR = 5500;
    PXK = 960.f / image_width / F * .49f;
    FIREFLY = 16;
    TOP_CALM = .62;
    BLOOM = 1.77;
    EXPOSURE = .64;
    VIGN = .34;
    morning();
    skyline();
    seawall();
    lantern();
    signal();
    landing();
    gulls();
}
