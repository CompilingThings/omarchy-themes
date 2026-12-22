// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
static constexpr float LENS_SHIFT = 0;
static constexpr bool GROUND_PLANE = false;
#include "walker.h"
#include "radiance.h"

namespace flight {
using namespace night;
const V3 blue = MAGENTA * v3(.21, .66, 1.35), ice = GREEN * v3(.72, 1.95, 2.43),
         lilac = CYAN * v3(1.23, 1.13, 2.13), deep = YELLOW * v3(.43, .62, 1.15),
         pitch = CYAN * v3(.084, .105, .196), rose = RED * v3(1.65, .55, .82),
         honey = RED * v3(1.78, 1.32, .83), dawn = RED * v3(1.96, 1.83, 1.3);
constexpr float sunrise = 616, altitude = 186, horizon = 208;
const V3 sun = norm(v3(sunrise - 480, horizon - altitude, 555));
float sqdist(float x, float y) { return sq(x - sunrise) + sq(y - altitude); }
V3 highAir(float x, float y) {
    float d = sqrtf(sqdist(x, y));
    // Long ice clouds fan out from a vanishing point just below the pass.
    float z = 1.f / (310 - fminf(y, 258.f));
    float u = 2.1f * (x - 400) * z, v = -1760 * z;
    float w = fbm2(u, v * .67, 6), w2 = fbm2(u + 53, v, 7);
    float a = fbm2(u * 2 + 1.8 * w2, v * 2.9 + w * 1.57, 8);
    float l = fbm2(u * 4 + a * 2.4, 9 * v + w2 * 1.85, 7);
    float p = sm(.41, .74, w * .44 + a * .36 + l * .20);
    float h = sm(4, 211, y + 25 * (a - .5f));
    float warm = gauss(d / 288);
    float flare = gauss(d / 75);
    V3 air = mix(pitch * .16, lilac * .25 + rose * (.36 * warm), sq(h));
    air += blue * (.038 * h);
    V3 cirrus = deep * .059 + lilac * (.22 * h) +
                rose * ((.09 + .54 * l) * h * (.37 + warm) * (.2 + .8 * h));
    air = mix(air, cirrus, p * .9);
    float wind = .9 * w2 + .65 * l;
    float seam = fbm2(x * .011 + wind, (y + .24 * (x - sunrise)) * .029 + 2.4 * w, 7);
    float peak = sm(.37, .77, seam * .64 + .19 * w2 + .17 * a);
    float u2 = gauss((x - 845) / 193) * gauss((y - 99) / 62);
    air += mix(lilac, rose, sm(.12, .91, h)) * (u2 * peak * (.03 + .24 * l));
    float lobe = gauss((x - 510) / 57) * gauss((y - 222) / 33);
    air *= 1 - .43 * lobe;
    float veil = 1 - .66 * sm(.17, .8, p);
    air += rose * (warm * h * .11 * veil) + honey * (flare * .56 * veil);
    air += dawn * (veil * (1.21 * gauss(d / 25) + 5.6f * sm(10.8, 10.1, d)));
    air += rose * (.25 * gauss((y - altitude) / .75) * gauss((x - sunrise) / 96));
    return air;
}

// Each range has its own skyline. A relief field running down the face
// puts snow on the shoulders and divides steep rock into branching gullies.
float skyline(float x, int i) {
    float u = x * .013 + 7.15 * i;
    float a = fbm2(u, 227.3 + i, 9) - .5;
    float b = fbm2(u * 4.1, 771.36 - i, 7) - .5;
    float crag = a + b * .3;
    if (i == 0)
        return 206 - 40 * sm(80, 410, fabsf(x - sunrise)) + 48 * crag;
    if (i == 1)
        return 224 - 58 * sm(125, 525, fabsf(x - 512)) + 80 * crag;
    float profile = 650;
    auto peak = [&](float x0, float height, float l, float r) {
        float dx = x - x0;
        profile = fminf(profile, height + fabsf(dx) * (dx < 0 ? l : r));
    };
    if (i == 2) {
        peak(28, 222, .66, .32);
        peak(143, 181, 1.04, .65);
        peak(187, 224, .92, .73);
        peak(854, 184, .68, 1.11);
        peak(883, 210, 1.13, .84);
        peak(778, 249, 2.15, 1.45);
        peak(940, 236, .58, .33);
    } else if (i == 3) {
        peak(-37, 264, 1.1, .72);
        peak(68, 266, 1.45, .75);
        peak(119, 301, 1.26, 1.22);
        peak(502, 282, .63, 2.18);
        peak(537, 262, 1.76, .95);
        peak(569, 293, 1.06, .91);
        peak(625, 316, .68, 1.62);
        peak(928, 284, .79, .86);
    } else {
        peak(-53, 319, .85, .9);
        peak(225, 357, .53, 2.36);
        peak(253, 329, 1.46, .94);
        peak(290, 378, .53, 1.14);
        peak(959, 356, 1, .86);
    }
    return profile + (86 + i * 5) * crag;
}
float facet(float x, float y) {
    float g = fbm2(x * .041, y * .025, 6);
    float b = fbm2(x * .055 + g * 1.1, y * .018, 6);
    float t = fabsf(fbm2(x * .024 + 1.2 * b, y * .009, 7) - .49f);
    return .65f * y + 45 * t + 22 * b + 6 * fbm2(x * .16, y * .058 + g * .72, 6);
}
V3 mountain(float x, float y, float edge, int i) {
    float d = y - edge, sign = 1.f - 2 * sm(655, 678, x);
    float a = x + 47 * i, b = y + 138 * i;
    float g = fbm2(a * .029, b * .017, 7);
    float rock = fbm2(.018 * a + .43 * g, .016 * b, 7);
    float u = a + (y - 285) * (.38 * sign) + 21 * rock + 4 * g;
    float dz = facet(u, b);
    float sx = (facet(u + .32, b) - dz) / .32;
    float sy = (facet(u + .134 * sign, b + .32) - dz) / .32;
    V3 n = norm(v3(-sx, sy, 1));
    float snow = sm(.47, .79, .81 * n.y + .79 * rock + .37 * fbm2(u * .411, y * .13, 4) - .187 - .0049 * d);
    float bars = fbm2(.23 * u + g, .075 * (y + .14 * x) + 13 * g, 5);
    snow *= .2 + .8 * sm(.23, .59, bars);
    float right = sign * (skyline(x + 8, i) - skyline(x - 8, i));
    float west = sm(-6, 14, right + 34 * (g - .57) + 24 * (rock - .59));
    float lit = sat(n.x * sign + .18f * n.y) * west * gauss(d / 52);
    float crack = fbm2(.36 * u + g, y * .29 + .53 * u, 4);
    V3 granite = deep * (.056 + .105 * g + .074 * crack);
    granite += lilac * (snow * (.061 + .182 * crack));
    granite += mix(rose, honey, snow * .64) * (lit * (.16 + .64 * snow));
    float haze = sat(.72f - .18f * i + (.17 + .32 * rock) * sm(14, 98, d));
    float warm = gauss((x - sunrise) / 235);
    V3 air = lilac * .176 + blue * .017 + rose * (.011 + .31 * warm);
    air += honey * (.28 * gauss((x - sunrise) / 82) * gauss((y - altitude) / 42));
    return mix(granite, air, haze) + (blue * .051 + rose * (.32 * warm)) * (sm(43, 100, d) * bars);
}

// The cloud deck is a volume, seen nearly edge on in the distance.
// A sharper density profile at the rim gives way to eroded billows.
float vapour(V3 p, int oct) {
    V3 q = p * v3(2.4, 2.96, 2.53) + v3(6.4, .15, 4.46);
    float top = .22 + .76 * (n3(q * .53) - .45);
    float y = top - p.y;
    if (y < -.45f)
        return 0;
    float billows = 0, weight = .53f;
    for (int i = 0; i < oct; ++i) {
        float n = n3(q);
        billows += weight * (n - .51);
        weight *= .58;
        q = v3(1.77 * q.x + .98 * q.z, 2.04 * q.y, 1.77 * q.z - .98 * q.x) +
            v3(2.78, 11.36, 9.87) + n * v3(.73, .56, -.58);
    }
    return sm(-.018, .063, y + .87 * billows);
}
float sunlit(V3 p) {
    V3 dir = norm(sun + v3(0, .16, 0));
    float a = 0, b = 0, s = .023;
    for (int i = 0; i < 7; i++) {
        a += s * vapour(p + dir * (b + s * .5), 6 - i / 2);
        b += s;
        s *= 1.82;
    }
    return .76 * expf(-16 * a) + .24 * expf(-3.5 * a);
}
V3 vista(float x, float y) {
    // March only to the first ridge hit by this ray.
    const float range[] = {26, 17, 9.15f, 5.55f, 3.42f};
    float far = 33;
    V3 bg;
    for (int i = 4; ; --i) {
        if (i < 0) {
            bg = highAir(x, y);
            break;
        }
        float m = skyline(x, i);
        if (y > m) {
            far = range[i];
            bg = mountain(x, y, m, i);
            break;
        }
    }
    if (y <= horizon)
        return bg;
    V3 ray = v3((x - 480) / 555.f, (horizon - y) / 555.f, 1);
    V3 origin = v3(0, 1.62, 0);
    float t0 = (.56f / -ray.y);
    if (t0 >= far)
        return bg;
    float warm = gauss((x - sunrise) / 212) * gauss((y - altitude) / 156);
    float light = gauss(sqrtf(sqdist(x, y)) / 135);
    V3 col{};
    float tr = 1;
    for (float t = t0; t < far && tr > .003f;) {
        float step = fminf(far - t, .004 + .0013 * t);
        V3 p = origin + ray * (t + step * .5);
        t += step;
        float rho = vapour(p, 8);
        if (rho < .001f)
            continue;
        float absorb = expf(-step * rho * 43);
        float a = sunlit(p);
        float h = sm(-.18, .73, p.y + .12 * (n3(p * 24) - .47));
        float depth = sm(2, 13, t);
        V3 shade = mix(deep * .089, lilac * .132, h);
        shade += blue * (.026 + .019 * depth) + rose * (.041 * warm * h + .013 * depth);
        V3 lit = mix(lilac, mix(rose, honey, sat(.3 + .43 * light + .22 * a)), .52 + .48 * sm(.08, .61, warm));
        shade += lit * (a * (.138 + .52 * warm + 1.48 * light) * (.32 + .68 * h));
        V3 haze = lilac * .163 + rose * (.029 + .23 * warm) + honey * (.34 * light);
        float silk = fbm3(p * 4.1, 5);
        shade += blue * (.082 * silk * gauss((x - 404) / 187) * gauss((y - 346) / 82));
        shade += rose * (.146 * silk * gauss((x - 741) / 61) * gauss((y - 381) / 57));
        col += mix(shade, haze, depth * .72) * ((1 - absorb) * tr);
        tr *= absorb;
    }
    return col + bg * tr;
}

// A wake common to all the lights. In the distance they still have the
// icy colour of their screens. After rounding the pass, they catch fire.
const Path passage{{722, 396, 0}, {583, 389, 0}, {421, 361, 0}, {329, 305, 0},
                   {389, 262, 0}, {477, 246, 0}, {482, 191, 0}, {401, 148, 0},
                   {258, 121, 0}, {119, 98, 0}, {-82, 42, 0}};
V3 hue(float t) { return mix(ice, mix(rose, honey, sm(.36, .85, t)), sm(.22, .5, t)); }

// Each ember grows two sickle-shaped wings with vanes that fold back
// differently on the upstroke and downstroke.
void wings(V3 p, V3 dir, float r, float bank, float phase, V3 light) {
    V3 up = pt(dir.y, -dir.x);
    auto rot = [&](float angle) { return up * cosf(angle) - dir * sinf(angle); };
    V3 core = mix(light, dawn * (lum(light) * 2), .47);
    gem(p, r * .087, core * 3.56, .67);
    silk(p + dir * (.129 * r), p - dir * (.29 * r), .046 * r, light * 1.5);
    for (int j : {-1, 1}) {
        float flap = .76 + .36 * sinf(phase + j * .85);
        V3 tip = rot(bank + .21 * j) * (j * flap * r);
        int count = r > 6 ? 7 : 4;
        for (int k = 0; k < count; ++k) {
            float q = k / float(count - 1);
            float len = 1 - .56 * q;
            V3 prev = p;
            for (int l = 1; l <= 13; ++l) {
                float t = l / 13.f, u = t * len;
                float sickle = -.042 + .111 * sinf(t * PI) - .54 * u * u - .29 * q * t;
                V3 end = p + tip * u + dir * (sickle * r);
                float width = r * (k == 0 ? .039 : .024) * (1.13 - t);
                V3 c = mix(light, core, 1 - t) * ((.28 + 1.41 * (k == 0)) * (1 - .82 * q) * (1 - .82 * t));
                silk(prev, end, width, c);
                prev = end;
            }
        }
        silk(p, p - (dir * .51 + rot(bank) * (.14 * j)) * r, .019 * r, light * .57);
    }
}
void flock() {
    Rng rng{173055};
    auto rf = [&]() { return rng.f(); };
    for (int i = 0; i < 62; ++i) {
        float side = dust(rng), drift = dust(rng), wave = rf() * 6.28;
        float start = .012 + .18 * sq(rf()), end = .48 + .74 * rf();
        float strength = .31 + 1.69 * sq(rf());
        auto route = [&](float t) {
            V3 p = passage(t);
            float q = sinf(15 * t + wave) + .4 * sinf(25 * t - wave);
            float width = 3 + 38 * t;
            return p + pt((side + q * .57) * width, (drift + q * .46) * width);
        };
        V3 last = route(start);
        for (int j = 1; j <= 246; j++) {
            float t = mixf(start, end, j / 246.f);
            V3 p = route(t);
            float k = sm(start, start + .1, t) * sm(end, end - .16, t) * sm(.94, .57, t);
            V3 c = hue(t) * (k * strength * sm(15, 53, p.y) * (.82 + .8 * sm(.22, .55, t)));
            silk(last, p, .135, c * .21);
            if (i % 4 == 0)
                silk(last, p, 1.8, c * .024);
            last = p;
        }
        for (int j = 0; j < 76; ++j) {
            float t = mixf(start, end, rf());
            float s = .095 + .31 * powf(rf(), 5);
            V3 p = route(t) + pt(dust(rng), dust(rng)) * (3 + t * 17);
            V3 c = hue(t) * (strength * (.21 + 2.21 * sq(rf())) * sm(1.06, .38, t));
            gem(p, s * (.7 + t), c * sm(17, 47, p.y));
        }
    }
    // Separate, loose wedges bank at different angles through the curve.
    for (int i = 0; i < 52; ++i) {
        float t = .11 + rf() * .89;
        V3 p = passage(t) + pt(dust(rng), dust(rng)) * (7 + t * 63);
        V3 dir = norm(passage(t + .006) - passage(t - .006));
        V3 across = pt(dir.y, -dir.x);
        float size = (1.72 + 4.89 * powf(t, 2.26)) * (.54 + rf() * .57);
        float lean = dust(rng) * .51;
        for (int j : {-1, 1}) {
            V3 q = p;
            int count = 2 + int(rf() * 7);
            for (int k = 0; k < count; ++k) {
                if (k || j == 1) {
                    float s = size * (.75 + .44 * rf());
                    float taper = sm(28, 57, q.y) * sm(-45, 205, q.x);
                    taper *= 1 - sm(93, 166, len(q - passage(t)));
                    V3 c = hue(t) * ((1.31 + rf() * 4.82) * taper);
                    if (s > 1.60)
                        wings(q, dir, s, lean + .39 * dust(rng), rf() * 6.28, c);
                    else
                        gem(q, s * .34, c * 1.57, .68);
                    if (rf() > .46)
                        for (int r = 0; r < 6; ++r)
                            silk(q - dir * (r * size), q - dir * ((r + 1) * size), .049 * size,
                                 c * (.18 * sq(1 - r / 6.f)));
                }
                q += (across * (j * (1.24 + rf() * 1.4)) - dir * (2.2 + 1.91 * rf())) * size;
            }
        }
    }
    // The leaders fly close enough to leave a ribbon of light in the lens.
    auto lead = [&](float x, float y, float dx, float dy, float r, float bank, float phase) {
        V3 p = pt(x, y), dir = norm(pt(dx, dy));
        wings(p, dir, r, bank, phase, mix(hue(y > 230 ? .43f : .87f), rose, rf() * .57) * (3.6 + rf() * 1.8));
        V3 a = pt(dir.y, -dir.x), last = p;
        for (int l = 1; l <= 83; ++l) {
            float t = l / 83.f;
            V3 q = p + (a * ((sinf(phase + t * 4) - sinf(phase)) * t) - dir * (7 * t)) * r;
            silk(last, q, .04 * r * (1.1 - t), rose * (.6 * sq(1 - t)));
            if (rf() < .27)
                gem(q + a * (dust(rng) * r * .46), .23 + .29 * rf(), honey * (3.57 * (1 - t)));
            last = q;
        }
    };
    lead(172, 83, -1, -.27, 23, -.23, .64);
    lead(259, 76, -1, -.33, 13.3, .25, 2.32);
    lead(228, 127, -1, -.21, 18.5, -.4, 1.5);
    lead(278, 147, -1, -.29, 11.2, -.38, .96);
    lead(355, 111, -1, -.29, 9, .49, 1.2);
    lead(410, 167, -1, -.59, 10.7, -.33, 2.9);
    lead(351, 256, .76, -1, 7.2, -.29, 1.1);
    lead(487, 195, -.75, -1, 8.3, -.29, 1.8);
    lead(448, 226, 1, -.49, 6.7, .23, 2.3);
    lead(313, 308, .13, -1, 6.5, .42, 1.4);
}

// The bluff and its watcher are solid geometry. Use the original camera
// coordinates to pose the collector, then put it on the lip of the bluff.
constexpr float watchX = 751, watchY = 394, size = .177f;
V3 lens(float u, float v) {
    return norm(v3(u * 540 + 480 - watchX, v * 540 + watchY - 270, -680));
}
V3 watcher(V3 p) { return v3(0, 32, -680) + (p - v3(131, 5, -680)) * size; }
float crest(float x, float z) {
    float a = fbm2(x * .019, z * .037, 7), b = fbm2(x * .087, z * .037, 6);
    float j = x + .49 * (z - 680) + 31 * (b - .42);
    float ledge = sm(-73, -45, j + 12 * b);
    float jagged = (1 - sm(0, 26, fabsf(x) - 13)) * gauss((z - 680) / 22);
    float lip = 680 - .3 * x - 36 - 28 * (a - .4);
    float h = .12 * x - 28 + 27 * a + 21 * b - (1 - ledge) * 57;
    h -= 79 * sm(0, 39, lip - z) + .53 * fabsf(z - 680);
    float gravel = fbm2(.32f*x, .56f*z, 5) - .5f;
    return mixf(h, -.31f + 4.63f * (b - .52f), jagged) - 66 * sm(-136, -221, x) + gravel*(3-1.8f*jagged);
}
// One normal per common mesh vertex, including the outer edges of the
// ledge. Store the three vertex indices with each terrain primitive.
std::vector<V3> slopes;
void bluff() {
    pen(M_USER, pitch * .3);
    auto tri = [&](V3 a, V3 b, V3 c, int ia, int ib, int ic) {
        Prim p = base();
        p.type = TRI;
        p.cutA = ia;
        p.cutB = ib;
        p.cutC = ic;
        p.c = a;
        p.U = b - a;
        p.Vv = c - a;
        p.Wv = norm(cross(p.U, p.Vv));
        prims.push_back(p);
    };
    constexpr int N = 555;
    V3 row[N + 1]{};
    for (int k = 0; k <= 366; ++k) {
        V3 prev{};
        float z = 491 + k;
        for (int i = 0; i <= N; ++i) {
            float x = i - 245;
            V3 p = v3(x, crest(x, z) + 32, -z);
            int v = slopes.size();
            float dx = crest(x + .53, z) - crest(x - .53, z);
            float dz = crest(x, z + .53) - crest(x, z - .53);
            slopes.push_back(norm(v3(-dx, 1.06, dz)));
            if (i && k) {
                tri(row[i - 1], p, prev, v - 1, v, v - N - 2);
                tri(prev, p, row[i], v - N - 2, v, v - N - 1);
            }
            prev = row[i];
            row[i] = p;
        }
    }
    Rng rng{54322};
    auto rf = [&]() { return rng.f(); };
    for (int i = 0; i < 8700; ++i) {
        float z = 620 + 92 * rf(), x = rf() * 360 - 107;
        V3 p = v3(x, crest(x, z) + 32, -z);
        if (fabsf(x) < 23 && fabsf(z - 680) < 11 && rf() < .71)
            continue;
        // Scales of dark, broken shale lean into the prevailing wind.
        V3 s = v3(.37 + 2.11 * rf(), .14 + 1.19 * rf(), .52 + 1.37 * rf());
        float tilt = rf();
        if (fbm2(.1f*x,.14f*z,3) > .46f || tilt < .28f) {
            int idx = ell(p, s, 0);
            auto &slab = prims[idx];
            slab.U = norm(v3(1, tilt*.82f-.29f, .56f*(h1(i)-.5f)));
            slab.Wv = norm(cross(slab.U,UP));
            slab.Vv = cross(slab.Wv,slab.U);
        }
        if (rf() < .77 || fbm2(.07 * x, .024 * z, 5) < .56)
            continue;
        for (int j = 0; j < 9; ++j) {
            V3 q = p + pt(1.95 * rf() - .6, -.67);
            V3 tip = q + pt(-.6 - 3.65 * rf(), 1.6 + 7 * sq(rf()));
            V3 mid = mix(q, tip, .57) + pt(.53, .45);
            rcone(q, mid, .13, .092);
            rcone(mid, tip, .092, .033);
            if (rf() < .12) {
                walker::lit((rf() < .51 ? ice : rose) * (.37 + 1.74 * sq(rf())));
                sph(tip, .176 + .246 * rf());
                pen(M_USER, pitch * .3);
            }
        }
    }
}
void texture(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat != M_USER) {
        walker::shade(pr, h, v3(131, 5, -680) + (p - v3(0, 32, -680)) / size, rd, s);
        return;
    }
    if (pr.type == TRI) {
        s.n = norm(slopes[int(pr.cutA)] * (1 - h.lp.x - h.lp.y) + slopes[int(pr.cutB)] * h.lp.x +
                   slopes[int(pr.cutC)] * h.lp.y);
    }
    float a = fbm3(p * v3(.16, .43, .28), 5);
    float b = fbm3(p * .063, 4);
    float flake = fbm3(p * v3(.84f,1.4f,.91f),4);
    float stratum = fbm2(p.x*.27f+3*a, (p.y-.31f*p.x)*.58f+1.64f*flake, 5);
    if (pr.type==TRI || pr.type==ELL) {
        s.n = norm(s.n + v3(flake-.5f, .65f*(stratum-.51f), a-.5f)*1.43f);
    }
    float t = sm(.32, .83, b + a * .29);
    s.alb = mix(pitch * .22, lilac * .25, .66 * sq(t) * sat(s.n.y));
    s.alb *= .45f+stratum;
    s.emis = deep * (.01 + .073 * a * b);
    s.emis += lilac * (.031f*sq(stratum)*sq(flake+.22f));
    s.emis += rose * (.17 * sq(t) * sm(0, .74, -s.n.x) * sm(-49, 46, p.y)*(.15f+stratum));
}
V3 develop(V3 c, float u, float v) {
    float k = sm(.012, .191, lum(c));
    return c * mix(v3(.42, .53, .84), v3(1.34, 1.09, 1.13), k);
}
void build() {
    scale = std::clamp((image_width + 959) / 960, 2, 5);
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < plate.h; ++j)
        for (int i = 0; i < plate.w; ++i)
            plate.p[j * plate.w + i] = vista((i + .5f) / scale, (j + .5f) / scale);
    flock();
    cam = {v3(0, 32, 0), -Z, X, UP, 680.f / 540};
    walker::build(1.37f);
    for (auto &p : prims) {
        p.c = watcher(p.c);
        p.h *= size;
        if (p.mat == M_GLOW)
            p.emis *= 1.43;
    }
    bluff();
}
} // namespace flight

static V3 sky(V3 d) {
    return night::read(flight::watchX - 680 * d.x / d.z, flight::watchY + 680 * d.y / d.z);
}
static void build_scene() {
    flight::build();
    LENS = flight::lens;
    FILTER = flight::develop;
    T_FAR = 1650;
    AMB_SKY = {.21, .22, .38};
    AMB_GND = {.11, .049, .062};
    SUN_ON = true;
    SUN_DIR = norm(v3(-.73, .33, -.71));
    SUN_COL = {1.54, .56, .29};
    SUN_SOFT = .067;
    FOG_S = .00014;
    FOG_H = 396;
    FOG_AMB = flight::lilac * .063;
    USER_SURF = flight::texture;
    FIREFLY = 21;
    BLOOM = 1.35;
    EXPOSURE = 1;
    AO_DIST = 5;
}
