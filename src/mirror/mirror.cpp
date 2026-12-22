// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define MIRROR_SHIFT (154.f / 540)
#include "kit.h"
#include "ferry.h"

namespace m {
constexpr float F = 620, H = 34, split = 154;
const V3 jade = GREEN * v3(.12, 1.55, .84), ice = CYAN * v3(.24, 1.17, 1.64), gilt = ORANGE * v3(1.58, 1.04, .46),
         poppy = RED * v3(1.38, .52, .68), ink = LIGHTER_BACKGROUND * v3(1.3, 1.64, 3.45),
         steel = BLUE * v3(.42, .60, .68);
float bell(float v) { return expf(-v * v); }
V3 at(float x, float y, float depth) { return v3((x - 480) * depth / F, y, -depth); }
void neon(V3 e) {
    pen(M_GLOW, {});
    penEmis = e;
}

// Fold the lens at the line where packets change hands. A small camera
// roll keeps the line of symmetry distinct from the edges of the desktop.
constexpr float cs = .9954f, sn = .09585f;
thread_local float signedHeight;
V3 fold(float x, float y) {
    signedHeight = (y * cs - x * sn) * 540;
    return norm(v3(540 * (x * cs + y * sn), split - fabsf(signedHeight), -F));
}
V3 print(V3 c, float x, float y) {
    float f = sm(-17, 17, 540 * (y * cs - x * sn));
    // Transfer green to amber, and blue to rose. Copper lights
    // supply the matching flecks of cool white in the upper district.
    V3 warm =
        ORANGE * v3(1.66, 1.13, .094) * c.y + RED * v3(.85, .014, 1.57) * c.z + BCYA * v3(.63, .75, .89) * c.x;
    V3 inked = mix(c, warm, f);
    float m = lum(inked);
    inked = inked * mix(v3(1, 1, 1), mix(v3(.96, .49, 1.32), v3(1.21, 1.024, .53), sm(.019, .27, m)), f);
    return inked * mixf(.41f, 1.16f, sm(.006, .116, m));
}
enum { FACADE = M_USER, SLATS, WALL, PIN, LINE };
void surface(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    float u, v, hu, hv;
    face_uv(pr, h, u, v, hu, hv);
    bool round = pr.type == CYL;
    if ((round && h.face == 1) || (!round && h.face % 3 == 1)) {
        s.alb *= .62f + .5f * fbm2(p.x * .7, p.z * .7, 3);
        return;
    }
    float t = u + hu, y = v + hv;
    int id = pr.seed * 5 + h.face;
    float w = round ? 2 * PI * pr.h.x : 2 * hu;
    float ht = 2 * hv;
    float side = sat(.36f + .38f * dot(s.n, norm(v3(-.9, .15, .6))));
    float edge = fminf(hu - fabsf(u), hv - fabsf(v));
    V3 light = mix(jade, ice, h1(id)), tint = light;
    if (pr.mat == FACADE || pr.mat == SLATS) {
        // Glazed bays divided by brass mullions. Each tenant switches
        // groups of lights independently, down to the individual pane.
        float story = pr.par;
        int rows = std::max(1, int(ht / story + .5f));
        int bays = std::max(1, int(w / (story * (.87f + .65f * h1(id + 3)))));
        float a = t * bays / w, b = y * rows / ht;
        int i = floorf(a), j = floorf(b);
        float r = h3(i, j, id), office = h3(i / 4, j / 2, id + 30), bl = h3(i / 5, j / 9, id + 59);
        float ribbon = h2(id, j), strip = h2(i, id);
        float dx = fabsf(fr(a) - .5f), dy = fabsf(fr(b) - .5f);
        s.alb *= (.3 + side) * (.54f + .41f * bl + .33f * strip);
        s.emis += ice * (side * .012f * sq(strip) * (.3f + .7f * office));
        if (dx > .455 || dy > .44)
            s.alb *= .22f;
        if (pr.mat == SLATS) {
            if (dy > .34 || dx > .48)
                s.alb *= .36f;
            if (dy < .205 && dx < .4) {
                float k = .06f + .2f * bl;
                if (.58f * r + .42f * office > .55f)
                    k += .52f * r;
                if (dx > .31f && r > .65f)
                    k += 1.6;
                s.emis += mix(light, gilt, office > .885f ? .86f : 0) * k;
            }
        } else if (dx < .354f && dy < (.12f + .22f * h1(id + 5))) {
            float k = (office * .32f + r * .36f + bl * .17f + ribbon * .15f);
            if (office > .82f || r > .965f)
                tint = mix(gilt, poppy, h2(j, id) * .4f);
            if (k > .585f) {
                float lit = (.38f + 1.75f * sq(fr(r * 31.1f))) * (pr.par > 2 ? .72f : 1);
                if (fr(a * 3) < .078f)
                    lit *= .28f;
                s.emis += tint * (lit * (.5f + .5f * fr(b)));
            } else
                s.emis += tint * (.035f * k * k);
        }
        if (!round && edge < .095f)
            s.emis += light * (.12f + .27f * h1(id));
        if (pr.mat == FACADE && strip > .947f && dx < .056 && pr.par > 2)
            s.emis += tint * .48f;
    } else if (pr.mat == WALL) {
        float a = fr(t / 1.7), b = fr(y / 2.7);
        s.alb *= .4f + .62f * side + .27f * n2(t * 3, y * .2);
        if (a < .02 || b < .022)
            s.alb *= .33f;
        if (edge < .12)
            s.emis += ice * .055;
        if (hu > 48 && hv == 4) {
            float u = (fr((t + 2.5) / 7) - .5) * 7;
            float pool = bell(u / (.76 + .22 * (hv - v))) * bell((hv - v) / 2.4);
            s.emis += gilt * (.156 * pool);
            if (fabsf(u) < .55f && v > 2.6f && v < 2.92f)
                s.emis += gilt * 1.5;
        }
        if (a > .2 && a < .84 && b < .35f && h3(floorf(t / 1.7), floorf(y / 2.7), id) > .93)
            s.emis += gilt * .6;
    } else if (pr.mat == PIN) {
        float a = t * roundf(w * .8f) / w;
        float b = y / 1.35f;
        float g = h3(floorf(a), floorf(b), id);
        float k = h3(floorf(a / 5), floorf(b / 4), id);
        if (fr(a) < .78f && fr(b) < .86 && g > .31f)
            s.emis += mix(light, gilt, k > .82f ? .85f : 0.f) * ((.43 + 2.11f * g * g) * pr.par);
        s.alb *= .43;
    } else if (pr.mat == LINE) {
        float a = t / .92f;
        if (fr(a) < .85f && fabsf(v / hv) < .72f)
            s.emis += light * (.55f + .94f * h2(id, floorf(a)));
    }
}
void highrise(float x, float z, float w, float h, float yaw, int seed) {
    Rng rng{hsh(seed + 331)};
    auto r = [&]() { return rng.f(); };
    V3 p = at(x, 0, z), e = mix(ice, jade, r());
    bool tube = r() > .82;
    float a = 0, radius = w * .5f, depth = radius * (.6f + .53f * r());
    int count = 1 + (h > 55) + (h > 100 && r() > .3);
    auto storey = [&](float lo, float hi, float b) {
        if (tube)
            cyl(p + UP * lo, p + UP * hi, radius * b);
        else
            boxY(p + UP * ((lo + hi) * .5), v3(radius * b, (hi - lo) * .5, depth * b), yaw);
    };
    float st = 1.85f + 1.66f * r();
    for (int i = 0; i < count; i++) {
        float t = i + 1 == count ? h : h * (i == 0 ? .57 + .2 * r() : .82 + .08 * r());
        pen(FACADE, ink * (.25f + 1.04f * r()));
        penPar = st;
        storey(a, t, 1);
        pen(WALL, ink * .8);
        storey(t - .35f, t + .36f, 1.025);
        if (r() > .41f) {
            neon((r() > .18f ? e : gilt) * (.47 + 1.61f * r()));
            storey(t - .76f, t - .41f, 1.012f);
        }
        if (z < 1400 && r() > .29 && i == 0) {
            int m = 1 + int(r() * 3);
            for (int j = 0; j < m; j++) {
                float g = yaw + PI * (.3f + .71f * r());
                V3 local = tube ? v3(cosf(g), 0, sinf(g)) * radius
                                : v3(cosf(yaw), 0, sinf(yaw)) * ((r() > .5 ? 1 : -1) * radius) +
                                      v3(-sinf(yaw), 0, cosf(yaw)) * depth;
                pen(WALL, steel * .29f);
                boxY(p + local + UP * (t * .47f), v3(.53, t * .47, .56), yaw);
                neon(e * (.12 + .83 * r()));
                boxY(p + local + UP * (t * .48f) + Z * .43f, v3(.24, t * .43, .21), yaw);
            }
        }
        a = t;
        radius *= .74f;
        depth *= .73f;
    }
    pen(WALL, ink);
    storey(h, h + 1.7, .76f);
    for (int k = 0; k < (z < 1700 ? 4 : 1); k++) {
        float d = radius * .5f * r();
        V3 b = p + v3(d * sinf(k * 4), h + 1.5, d * cosf(k * 4)), t = b + UP * (1 + r() * r() * 13);
        pen(M_PLAIN, steel * .54f);
        cyl(b, t, .17f);
        if (k == 0 || r() > .7) {
            neon((r() > .6 ? e : poppy) * 3);
            sph(t, .42f);
        }
    }
}
struct Link {
    float x, depth, gap, power;
};
std::vector<Link> links;
void spindle(float x, float depth, float gap, float w, float power) {
    V3 p = at(x, 0, depth);
    float height = H + (split - gap) * depth / F;
    V3 mint = mix(jade, ice, .18), lilac = mix(ice, BBLU, .26);
    auto drum = [&](float a, float b, float r) { cyl(p + UP * (height * a), p + UP * (height * b), r * w); };
    pen(SLATS, steel * .11);
    penPar = 2.3;
    drum(0, .672, .81);
    pen(WALL, ink * .7);
    drum(0, .94, .48);
    for (int i = 0; i < 8; i++) {
        float a = i * 2 * PI / 8 + .15;
        V3 u = v3(cosf(a), 0, sinf(a)), v = cross(UP, u);
        V3 base = p + u * (w * .735);
        float h = height * (i % 2 ? .55 : .68);
        pen(WALL, ink);
        boxF(base + UP * (h * .5), v3(.13 * w, .5 * h, w * .21), u, UP, v);
        neon((i % 2 ? lilac : mint) * 1.35f);
        for (int j : {-1, 1})
            boxF(base + u * (.13 * w) + UP * (h * .54) + v * (j * .144 * w), v3(.11, .43 * h, .27), u, UP, v);
        pen(PIN, ink);
        penPar = .66f;
        boxF(base + u * (.13 * w) + UP * (h * .48), v3(.16, .41 * h, w * .08), u, UP, v);
    }
    // Each storage platter is cantilevered out over a band of activity lights.
    for (int i = 0; i < 9; i++) {
        float top = .15f + i * .074f;
        float radius = i == 0 ? 1.19f : i < 5 ? 1.02 - i * .03f : i == 7 ? 1.036f : i == 8 ? .86 : .97;
        float thick = i == 0 ? .104 : i < 7 ? .023 : .065;
        pen(WALL, steel * .5);
        drum(top - thick, top, radius);
        pen(PIN, ink * .68);
        penPar = i == 0 ? .43 : 1.0;
        drum(top - .77 * thick, top - .22 * thick, radius * 1.006);
        neon(i % 3 == 1 ? gilt * 1.1 : mint * 4.8);
        drum(top - .004, top, radius * 1.012);
    }
    pen(SLATS, steel * .3);
    penPar = 1.68f;
    drum(.738, .86, .61);
    for (int i = 0; i < 4; i++) {
        float y = .84f + i * .036f;
        pen(WALL, ink);
        drum(y, y + .021f, .73 - i * .133);
        neon((i == 2 ? gilt : mint) * 2.1);
        drum(y + .006, y + .014, .735 - i * .133);
    }
    neon(mint * 3);
    drum(.959, 1, .15);
    for (int k = 0; k < 12; k++) {
        float a = 2 * PI * k / 12;
        V3 u = v3(cosf(a), 0, sinf(a)), base = p + u * (w * .55);
        float y = (k % 3 == 0 ? 1.025 : .92f);
        pen(M_PANEL, steel * .64);
        cyl(base + UP * (height * .744f), base + UP * (height * y), .033 * w);
        neon(k % 3 == 0 ? mint * 3 : gilt * 1.6f);
        cyl(base + u * (.031 * w) + UP * (height * .773), base + u * (.031 * w) + UP * (height * y), .012 * w);
        sph(base + UP * (height * y), .041 * w);
    }
    links.push_back({x, depth, gap, power});
}
void quay(float x, float d, float width, float reach) {
    V3 p = at(x, 0, d);
    pen(WALL, ink * .54);
    box(p, v3(width, 4, reach));
    pen(M_PANEL, steel * .32);
    box(p + UP * 4, v3(width + .45, .3, reach + .4));
    neon(jade * .46);
    box(p + UP * 3.6, v3(width + .23, .13, reach + .23));
    for (float i = -width + 1; i < width; i += 7) {
        V3 b = p + v3(i, 0, reach + .42);
        pen(M_PLAIN, ink);
        cyl(b, b + UP * 4.56, .55);
        pen(M_PANEL, steel);
        cyl(b + UP * 4.39, b + UP * 6, .13);
        neon(gilt * 2.3);
        cyl(b + UP * 5.92, b + UP * 6.46, .29);
        if (i + 7 < width) {
            pen(M_PLAIN, ink);
            beam(b + UP * 5.52, b + UP * 5.52 + X * 7, .07, .07);
        }
    }
}
void metropolis() {
    Rng rand{287};
    for (int j = 0; j < 8; j++) {
        float z = 1020 + j * 292;
        for (float x = -80; x < 1040;) {
            float w = 14 + 43 * rand.f();
            float h = 10 + (38 + 145 * sq(rand.f())) * (.68f + sq(sinf(x * .016f)));
            if (fabsf(x - 640) < 72)
                h *= .48f;
            highrise(x, z + rand.f() * 100, w, h, rand.f() - .5f, j * 510 + int(x + 100));
            x += w * F / z * (1.04f + .48f * rand.f());
        }
    }
    for (int i = 0; i < 7; i++) {
        float d = 810 + 51 * rand.f();
        quay(i * 162, d, 133, 60);
        for (int j = -3; j <= 3; j++) {
            float x = i * 162 + j * 23, h = 13 + 62 * sq(rand.f());
            highrise(x, d, 15 + 14 * rand.f(), h, rand.f() - .5, i * 12 + j + 913);
        }
    }
    quay(623, 555, 97, 72);
    quay(206, 658, 97, 51);
    quay(868, 492, 86, 51);
    for (int i = 0; i < 23; i++) {
        float x = i < 8 ? 546 + 21 * i : i < 15 ? 136 + 21 * (i - 8) : 778 + 25 * (i - 15);
        float z = i < 8 ? 570 : i < 15 ? 650 : 485;
        if (fabsf(x - 640) < 54 || fabsf(x - 222) < 28 || fabsf(x - 799) < 18)
            continue;
        highrise(x, z, 12 + rand.f() * 10, 22 + rand.f() * 68, rand.f() - .5, i + 86);
    }
    spindle(640, 526, 30, 40, 1.43);
    spindle(223, 642, 64, 24, .67);
    spindle(799, 475, 88, 14, .32);
    highrise(340, 1180, 26, 201, .41, 2020);
    spindle(460, 1370, 86, 17, .21);
    highrise(757, 1360, 27, 218, .18, 2073);
    spindle(78, 945, 74, 13, .245);
    for (int i : {-1, 1}) {
        float x = 480 + i * 484;
        quay(x, 343, 55, 93);
        for (int j = -2; j <= 2; j++)
            highrise(x + j * 38, 329 + 6 * j, 19, 42 + rand.f() * 59, -.27 * i, 629 + i * 12 + j);
    }
}

struct Ferry {
    V3 p;
    float yaw, scale;
};
const Ferry fleet[] = {
    {at(401, 0, 251), -.57, 1.72f}, {at(734, 0, 353), .37, .74f}, {at(245, 0, 449), 2.83, .81f}};
void tide(V3 p, float dist, Surf &s) {
    float x = p.x, z = p.z;
    float swell = fbm2(x * .075, z * .169, 4);
    float u = 1.5 * swell + x - .36 * z, v = z + .2 * x + 2 * swell;
    float chop = fbm2(.22 * u, .86 * v, 5) - .51;
    float a = .155 * chop, b = .064 * (fbm2(v * .7, -u * .38, 4) - .5);
    for (auto &f : fleet) {
        V3 delta = (p - f.p) / f.scale, axis = v3(cosf(f.yaw), 0, sinf(f.yaw));
        float t = dot(delta, axis), r = dot(delta, cross(UP, axis));
        if (t > 14 || t < -112 || fabsf(r) > 49)
            continue;
        float k = fabsf(r) + .78 * chop, ridge = k - (13 - t) * .33;
        float foam = sm(-104, -4, t) * sm(13, 5, t) * bell(ridge / (.8 - .018 * t));
        float trail = sm(-109, -18, t) * sm(-9, -12, t) * bell(k / (1.4 - .055 * t));
        a += .09f * foam * cosf(4 * ridge) + .11f * chop * trail;
        s.emis += mix(ice, FG, .34) * ((.6 + chop) * (trail * .6 + foam));
    }
    s.n = norm(v3(b + .2 * a, 1, a - .21 * b));
    s.alb = ink * .2;
    s.refl = .31;
    s.rough = .014;
}
V3 vault(float x, float y) {
    float u = x * .006f, v = y * .012f;
    float w = fbm2(u, v, 5);
    float wisps = fbm2(u * 1.7 + 1.2 * w, v * 2.7 + 2.8 * w, 7);
    float clouds = fbm2(u * 2.3 + wisps * 1.7, v * 3.4 + .29f * wisps, 6);
    float field = .2f + .53f * wisps + .73f * clouds;
    field *= field * (.8 + .41 * clouds);
    V3 base = BLUE * v3(.027, .031, .064);
    float sky = sm(2, 171, fabsf(y) + 19 * (w - .45));
    V3 c = base * (.25f + field * .55f) + ice * (.38f * sky * field * field);
    float twilight = bell((x - 335) / 174) * bell((y + 10) / 92);
    c += CYAN * v3(.4, .16, .38) * (twilight * field * field);
    c += MAGENTA * v3(.064, .009, .17) * sq(wisps);
    float xx = x * .27f, yy = y * .27f;
    int i = floorf(xx), j = floorf(yy);
    float r = h2(i, j);
    if (r > .938f) {
        float radius = .033f + .107f * sq(h2(j, i));
        float a = fr(xx) - .5, b = fr(yy) - .5;
        c += BCYA * (expf(-(a * a + b * b) / (radius * radius)) * (.18 + sq(h3(j, i, 431)) * 1.76));
    }
    return c;
}
V3 light(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z >= -.1)
        return {};
    float x = 480 - F * d.x / d.z, y = split + F * d.y / d.z;
    if (o.y > H * .99f)
        y = signedHeight; // keep one continuous sky at the fold
    V3 c = {};
    float depth = -dist * d.z;
    for (auto &l : links) {
        float w = l.power, dx = (x - l.x) / w;
        if (fabsf(dx) > 128 || depth < l.depth - 32)
            continue;
        float t = sm(l.depth - 32, l.depth + 1, depth);
        float f = sat(fabsf(y) / l.gap);
        float cut = sm(l.gap + 5 * w, l.gap - 1 * w, fabsf(y));
        V3 col = mix(ice, jade, .17 + .68 * f);
        c += col * (t * .026f * bell(dx / 51) * bell((fabsf(y) - l.gap - 61) / 72));
        float k = (1.84f * bell(dx / 2.3f) + .34f * bell(dx / 7.9f) + .13f * bell(dx / 18.f));
        c += col * (t * cut * k * .78);
        c += col * (t * .62f * bell(dx / 33) * bell((fabsf(y) - l.gap) / 32));
        if (fabsf(dx) < 37 && cut > 0) {
            float v = dx / (1 + .74f * sq(sq(f)));
            for (int i = -6; i <= 6; i++) {
                float pos = i * (1 + .197f * abs(i)) + .63f * sinf(y * .083f + i * 68.1);
                float dd = v - pos;
                float sz = (i == 0 ? .64f : .13f + .18f * h1(i + 40));
                float glow = bell(dd / sz);
                float alive = h2(i + 80, int(l.x));
                float packet = fr(y * .028f + alive * 8) - .5f;
                float s = bell(packet / .09f);
                V3 pulse = mix(col, gilt, i % 4 == 1 ? .76 : 0);
                c += pulse * (t * cut * (glow * (1.04f + 3.6f * s) + bell(dd / 1.1) * s * 1.2f) * (.25f + alive));
            }
        }
        // Key each packet by its centre so the edge of the stream never
        // cuts through a square. Taper the scattered light before the next cell.
        if (fabsf(dx) < 62 && cut > 0) {
            float xg = dx / 4.51f + .54f * sinf(y * .04f), yg = y / (3.97f * w) + .16f * floorf(xg);
            int a = floorf(xg), b = floorf(yg);
            float q = h3(a, b, int(l.x)), rr = h2(a, b);
            float u = fr(xg) - .192f - .616f * rr, v = fr(yg) - .224f - .552f * fr(rr * 13);
            float size = .038 + .09 * sq(q) * rr;
            if (q > .64f && q > fabsf(a + .5f) * 4.51f / 51.f) {
                float s = sm(size + .024f, size, fmaxf(fabsf(u), fabsf(v) * .71f));
                float edge = sm(.5f, .37f, fmaxf(fabsf(fr(xg) - .5f), fabsf(fr(yg) - .5f)));
                c += mix(FG, gilt, rr) * (t * cut * (s * 5.8f + .24f * edge * bell(u / .24f) * bell(v / .35f)));
            }
        }
        float dy = (fabsf(y) - l.gap) / w;
        c += mix(gilt, FG, .4) * (t * (5 * bell(dx / 4.5) * bell(dy / 1.8) + bell(dx / 44) * bell(dy / .48)));
    }
    return c;
}
} // namespace m
#include "viaduct.h"
static V3 sky(V3 d) {
    if (d.z > -.1)
        return m::ice * .054f;
    float x = 480 - m::F * d.x / d.z, y = m::split + m::F * d.y / d.z;
    return m::vault(x, fabsf(y) * (m::signedHeight < 0 ? -1 : 1));
}
static void build_scene() {
    using namespace m;
    cam = {v3(0, H, 0), -Z, X, UP, F / 540.f};
    T_FAR = 4800;
    FOG_S = .00104;
    FOG_H = 190;
    FOG_AMB = ice * v3(.25, .078, .112);
    AMB_SKY = BLUE * v3(.55, .57, .65);
    AMB_GND = RED * v3(.07, .12, .19);
    SUN_ON = true;
    SUN_DIR = norm(v3(-.8, .55, -.42));
    SUN_COL = mix(gilt, FG, .35) * 1.14f;
    SUN_SOFT = .04;
    FIREFLY = 18;
    BLOOM = 1.98;
    EXPOSURE = 1;
    AO_DIST = 5;
    VIGN = .32f;
    TOP_CALM = .70f;
    LENS = fold;
    FILTER = m::print;
    GROUND_USER = tide;
    USER_SURF = m::surface;
    EMIT = m::light;
    PXK = 960.f / image_width / F * .48f;
    metropolis();
    crossing(-41, 324, 99, 584, 24, -1);
    crossing(1043, 683, 125, 519, 21, 1);
    for (auto &f : fleet)
        ferry::boat(f.p, f.yaw, f.scale);
}
