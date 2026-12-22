// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
static constexpr bool GROUND_PLANE = true;
static constexpr float LENS_SHIFT = (-15.f / 540);
#include "kit.h"
#include "walker.h"
#include "radiance.h"

namespace valley {
constexpr float F = 680, horizon = 255;
const V3 blue = MAGENTA * v3(.21, .66, 1.35), ice = GREEN * v3(.72, 1.95, 2.43),
         lilac = CYAN * v3(1.23, 1.13, 2.13), deep = YELLOW * v3(.43, .62, 1.15),
         pitch = CYAN * v3(.084, .105, .196), rose = RED * v3(1.65, .55, .82), honey = RED * v3(1.78, 1.32, .83);
float g(float x) { return expf(-x * x); }
V3 screen(float x, float y, float d) { return cam.pos + v3(x - 480, horizon - y, -F) * (d / F); }
float cloud(float x, float y) {
    float u = x * .006f, v = y * .009f;
    float a = fbm2(u, v, 6), b = fbm2(u * 1.8 + a * 2, v * 2.8 + 2.5 * a, 6);
    return fbm2(u * 2.6 + 1.6 * b, v * 3.3 + 1.7 * a, 7);
}
V3 heavens(float x, float y) {
    float a = cloud(x, y);
    float fog = sm(.24, .72, a);
    float sun = g((x - 515) / 214) * g((y - 213) / 147);
    float dusk = sm(-30, 307, y + 55 * (a - .45));
    V3 sky = mix(deep * .041f, lilac * .49f, dusk);
    sky += blue * (sq(fog) * (.041 + .14 * dusk));
    sky += mix(rose, honey, .43f) * (sun * (.21 + .45 * fog));
    sky += lilac * (.23f * g((y - 254) / 43));
    for (float l : {.12f, .24f}) {
        float u = x * l, v = y * l;
        int i = floorf(u), j = floorf(v);
        float k = h2(i, j);
        if (k < .88f)
            continue;
        float dx = fr(u) - .16 - .7 * h2(i + 300, j), dy = fr(v) - .17 - .69 * h2(i, j + 200);
        float r = h2(j, i), sz = .017 + .067 * sq(r);
        sky += mix(blue, FG, k) * ((.12 + 1.7 * r * r) * expf(-(dx * dx + dy * dy) / (sz * sz)) * sm(213, 26, y));
    }
    for (int i = 0; i < 4; i++) {
        float u = x * .008f + i * 43;
        float m = fbm2(u, 4.3, 8) + .14f * (fbm2(u * 9, 3.22, 6) - .52);
        float notch = 1 - g((x - 522) / 350);
        float base = 233 + i * 19 - notch * (108 + 29 * (i == 0));
        if (i < 2)
            base -= g((x - 170) / 82) * (18.f - 9 * i) * (.7 + 2.63 * fabsf(m - .51f));
        float r = base + (m - .51f) * (84 + 101 * notch) - 19 * fbm2(u * 4, 11.4, 5);
        // Wind-bent stands on the foothills, with valleys at their feet.
        float trees = sm(.31, .64, n2(x * .063f, i * 15));
        if (y < r - 10)
            continue;
        float tu = x * (.91 - .14 * i) + 1.16f * n2(x * .16f, 32 + i);
        float size = trees * (.72 + 1.21 * i) * (.48 + h2(floorf(tu), i));
        float needle = n2(tu * 6.1f, y * 2.14f);
        float width = .13 + .34 * h2(i, floorf(tu)) + needle * .29;
        float p = fr(tu) - .33f - .33f * h2(floorf(tu), i + 29);
        float tip = size * sat(1 - fabsf(p) / width) * (.69 + .38 * needle);
        if (y < r - tip)
            continue;
        float l = sm(0, 58, y - r);
        float ridge = fbm2(u * 2.1 + y * .004, y * .016f, 5);
        float haze = sm(-6, 21, y - r);
        float cut = fbm2((x - y * .52f) * .035f + ridge * 1.81f, .012 * y, 6);
        float face = sm(.34, .73, cut);
        V3 rock = mix(deep, lilac, .17f) * (.26 + .48 * ridge + .33 * l);
        float grove = fbm2(x * .28f + 1.5f * cut, y * .093f + i, 5);
        float scree = fbm2((x + y * .42f) * .24f + grove, y * .085f, 4);
        rock *= .5f + .53f * grove + .45f * scree;
        if (y < r)
            rock *= .74f + .24f * needle;
        rock += lilac * (sm(.59f, .79f, scree) * sm(56, 0, y - r) * .105f);
        rock += lilac * (.26 * face * ridge * sm(56, 0, y - r));
        rock += rose * (.19 * sq(face) * g((y - r) / 16) * (.31 + sun));
        V3 glow = rose * (sun * .17) + lilac * .19f;
        sky = mix(rock * (1 - .21 * i), glow, (.44f - .12f * i) + haze * .46f * ridge);
    }
    return sky;
}
float course(float z) { return 452 - 108 * sinf(5.f * logf(z / 96.f)) * sm(470, 304, z) + 15 * sinf(z * .058f); }
float terrain(float x, float z) {
    float u = x * F / z + 480, center = course(z);
    float d = fabsf(u - center);
    float k = sm(74, 264, d + 49 * (n2(.073 * x, z * .046) - .5));
    float hill = fbm2(x * .023, z * .016, 6) - .5f;
    float rock = fbm2(x * .17 + 11, z * .17, 5) - .5;
    float bank = -3.2 + sm(41, 105, d) * (6 + 4 * hill) + k * (5 + 18 * hill) + 2.3 * rock;
    bank += sm(220, 490, d) * sm(127, 470, z) * (22 + 73 * hill);
    return mixf(bank, 3.f + 8 * hill, sm(438, 635, z) * g((u - 537) / 270)) +
           4 * g((z - 606) / 77) * g((u - 598) / 188);
}
enum { MEADOW = M_USER, SCREEN, FRAME, VENT, SERVER, STONE, GRASS };
struct Normals {
    V3 a, b, c;
};
std::vector<Normals> slope;
void tri(V3 a, V3 b, V3 c) {
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = b - a;
    p.Vv = c - a;
    p.Wv = norm(cross(p.U, p.Vv));
    prims.push_back(p);
}
void floor() {
    pen(MEADOW, deep);
    const int N = 400;
    V3 old[N + 1]{};
    V3 normal[N + 1]{};
    for (float z = 39; z < 1100; z *= 1.0095f) {
        V3 prev = {}, last = {};
        V3 previousNormal = {}, lastNormal = {};
        for (int i = 0; i <= N; i++) {
            float x = (float(i) / N - .5f) * z * 1.65f;
            V3 p = {x, terrain(x, z), -z};
            float dx = terrain(x - .31f, z) - terrain(x + .31f, z);
            float dz = terrain(x, z + .31f) - terrain(x, z - .31f);
            V3 n = norm(v3(dx, .62f, dz));
            if (z > 39 && i) {
                tri(p, old[i], prev);
                prims.back().seed = slope.size();
                slope.push_back({n, normal[i], previousNormal});
                tri(last, prev, old[i]);
                prims.back().seed = slope.size();
                slope.push_back({lastNormal, previousNormal, normal[i]});
            }
            lastNormal = normal[i];
            normal[i] = previousNormal = n;
            last = old[i];
            old[i] = prev = p;
        }
    }
}
// One large hemispherical volume of lantern haze and low, ragged
// layers over the dips in the valley. Use distance to soften the cutoffs.
V3 air(V3 o, V3 d, float len, float &tr) {
    tr = 1;
    if (d.z > -.1f)
        return {};
    float z = -d.z * len, x = 480 - F * d.x / d.z, y = horizon + F * d.y / d.z;
    float dx = x - 442, dy = y - 206;
    float light = g(dx / 110) * g(dy / 102);
    float near = sm(335, 689, z);
    V3 c = rose * (near * (.29 * light + .59 * g(dx / 42) * g(dy / 47)));
    c += honey * (near * (.42 * g(dx / 26) * g(dy / 28) + .09 * g(dx / 117) * g(dy / 1.18)));
    if (x > 527 && y < 365)
        c += night::read(x, y) * sm(147, 409, z);
    if (dy > 14 && dy < 95) {
        float spot = g(dx / (dy * .45 + 3)) * sm(15, 37, dy) * sm(90, 63, dy);
        c += honey * (near * spot * (.16 + .42 * fbm2(dx / (dy * .135), y * .016, 5)));
    }
    if (o.y < 1)
        return c;
    float base = sm(220, 307, y);
    if (base <= 0)
        return c;
    float n = fbm2(x * .019, y * .092 + 1.82 * fbm2(.009 * x, .044 * y, 4), 5);
    float m = fbm2(x * .008 + 1.8 * n, .066 * y + .61 * n, 6);
    float k = sm(.22, .84, m);
    // Beyond the foothills, lose the water plane in low cloud. Preserve
    // the backdrop behind the cloud as the reflected ray becomes grazing.
    float horizonFog = sm(790, 1360, z) * sm(244, 261, y + 6 * (n - .5f));
    float river = g((x - course(std::max(60.f, std::min(600.f, z)))) / 110);
    float f = sm(32, 3, o.y + d.y * len + 8 * (n - .5f));
    float low = base * (.04 + .41 * k) * (.24 + .89 * river) * sm(46, 244, z);
    low += base * f * (.07 + .51 * k) * (.29 + .91 * river);
    tr = expf(-1.32 * low);
    V3 mist = mix(blue, lilac, sm(130, 531, z)) * (.138 + .29 * river + .1 * k);
    mist += rose * (near * light * 2.57f);
    c += mist * (1 - tr);
    if (horizonFog > 0 && len < T_FAR) {
        V3 ambient = FOG_AMB * (1 - expf(-fog_tau(o, d, len)));
        c += (heavens(x, y) * tr - ambient) * horizonFog;
        tr *= 1 - horizonFog;
    }
    // Wisps travel at different heights, lit from below by cold phosphor.
    // March across the shallow layers at fixed heights above the stream.
    if (y > 257) {
        for (int i = 0; i < 4; i++) {
            float height = 3 + 3.43f * i;
            float at = F * (32 - height) / (y - horizon);
            float fade = sm(.97, 1.12, z / at) * sm(858, 611, at) * sm(41, 84, at);
            if (fade < .001f)
                continue;
            float u = x * .013 + 12 * i, v = y * .056f - i * 5 + .9 * m;
            float curl = fbm2(u, v, 4) - .51;
            float d = fbm2(u * 1.3 + curl * 1.31, v * 1.6 + curl * 1.53, 5);
            float density = sm(.34, .69, d);
            float center = course(at) + curl * 61;
            float strength = g((x - center) / (96 + 32 * i));
            float alpha = fade * density * (.46f - .07f * i) * (.27 + 1.28 * strength);
            V3 fog = mix(blue * .56f, lilac * .36f, sm(120, 486, at));
            fog += rose * (1.53 * light * sm(256, 524, at));
            c = mix(c, fog, alpha);
            tr *= 1 - alpha;
        }
    }
    return c;
}
} // namespace valley
static V3 sky(V3 d) {
    if (d.z > -.08f)
        return valley::lilac * .06;
    return valley::heavens(480 - 680 * d.x / d.z, 255 + 680 * d.y / d.z);
}
namespace valley {
float segment(float x, float y, float a, float b, float c, float d) {
    float u = c - a, v = d - b;
    float t = sat(((x - a) * u + (y - b) * v) / (u * u + v * v));
    return sqrtf(sq(x - a - t * u) + sq(y - b - t * v));
}
void material(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat >= M_USER + 100) {
        walker::shade(pr, h, p, rd, s);
        return;
    }
    float u = h.lp.x / fmaxf(.0001, pr.h.x), v = h.lp.y / fmaxf(.0001, pr.h.y);
    if (pr.mat == MEADOW || pr.mat == STONE) {
        if (pr.mat == MEADOW) {
            const auto &slopeAt = slope[pr.seed];
            s.n = norm(slopeAt.a * (1 - h.lp.x - h.lp.y) + slopeAt.b * h.lp.x + slopeAt.c * h.lp.y);
        }
        float n = fbm3(p * 1.5, 4), l = fbm2(p.x * .19, p.z * .14, 3);
        s.alb = mix(deep, pitch, l) * (.34 + 1.15 * n);
        s.alb *= .74 + .43 * sm(.1, .5, p.y);
        s.emis += lilac * (.014f * n);
        return;
    }
    if (pr.mat == SCREEN && h.face == 2) {
        float a = fabsf(u), b = fabsf(v);
        float r = powf(sq(sq(a)) + sq(sq(b)), .25);
        float m = 1 - sm(.954f, 1, r);
        if (m <= 0)
            return;
        float scan = .94f + .06f * sinf(PI * 74 * v);
        float light = pr.par;
        u *= 1 + .12 * sq(v);
        v *= 1 + .097 * sq(u);
        float key = segment(u, v, -.46, .25, -.18, 0);
        key = fminf(key, segment(u, v, -.46, -.25, -.18, 0));
        key = fminf(key, segment(u, v, -.04, -.27, .32, -.27));
        if (pr.cut) {
            key = fminf(segment(u, v, -.30, .37, .26, .37), segment(u, v, .26, .37, -.3, -.37));
            key = fminf(key, segment(u, v, -.3, -.37, .26, -.37));
        }
        V3 c = mix(ice, blue, pr.cut ? .31f : h1(pr.seed));
        float glow = .079 + .37 * (1 - r * .86) + .057 * g((v - .53) / .08);
        if (h1(pr.seed + 10) < .37 && !pr.cut) {
            float line = fr(v * 7);
            if (line < .31 && fabsf(v) < .64 && u > -.53 && u < .6 * h2(int(v * 7 + 77), pr.seed))
                glow += .6;
        } else
            glow += .31 * g(key / .124f) + 2.8 * sm(.067, .045, key);
        s.emis += c * (m * light * glow * scan);
        s.emis += lilac * (m * .015f);
        if (pr.cut) {
            float arc = v - .77f + .23f * sq(u + .17f);
            float shine = g((u + .36f) / .47f) * (.061f * g(arc / .014f) + .046f * g(arc / .12f));
            s.emis += (FG * shine + rose * (.072f * g((r - .939f) / .028f) * sat(v - .41f * u))) * m;
        }
        return;
    }
    if (pr.mat == GRASS)
        return;
    if (pr.type == BOX) {
        float a, b, hu, hv;
        face_uv(pr, h, a, b, hu, hv);
        float e = fminf(hu - fabsf(a), hv - fabsf(b));
        float wear = fbm2(a * 2 + pr.seed, b * .49, 4);
        float salt = fbm3(p * 3.3, 3);
        float lip = sm(.088, .003, e);
        float scratch = sm(.69, .86, fbm2(a * 26 + salt, b * 4, 3));
        float flecks = sm(.69, .77, wear * .54 + salt * .46);
        s.alb *= .22 + .67 * wear + .49 * salt + 1.24 * lip;
        s.emis += blue * (lip * (.013 + .038 * salt) + .013 * scratch + .017 * flecks);
        if (pr.mat == FRAME) {
            if (h.face == 2)
                s.emis += blue * ((.017 + .028 * wear) * pr.par);
            if (h.face % 3 == 0) {
                float seam = fabsf(h.lp.z + .024f * pr.h.z);
                if (seam < .038f)
                    s.alb *= .13;
                if (fabsf(seam - .046f) < .014f)
                    s.emis += ice * .062;
            }
            if (h.face % 3 == 0 && fabsf(h.lp.z / pr.h.z) < .63 && v > .28 && v < .73 && fr(b * 4) > .38)
                s.alb *= .15;
        }
        if (pr.mat == VENT && h.face == 2 && fr(a * 6.5) > .32 && fabsf(v) < .85)
            s.alb *= .1;
        if (pr.mat == SERVER && h.face % 3 == 0) {
            float t = h.lp.z / pr.h.z;
            if (fabsf(t) < .81 && v > .47 && v < .88 && fr(b * 4.58) < .48)
                s.alb *= .12f;
            float seam = sm(.01, .02, fabsf(t - .84f));
            s.alb *= .26 + .74 * seam;
        }
        if (pr.mat == SERVER && h.face == 2) {
            float f = fr(b / .64), k = h2(floorf(b / .64), pr.seed);
            if (fabsf(u) < .81) {
                if (f > .85 || fr(a * 9) < .26f)
                    s.alb *= .17;
                if (f > .84 && f < .895)
                    s.emis += blue * .024f;
                if (f > .35 && f < .49 && u > .24 && u < .72)
                    s.alb *= .075;
                if (f > .23 && f < .64 && u > .13 && u < .155 && k > .65)
                    s.emis += rose * .35;
                if (f > .22 && f < .63 && u < -.29 && fr(u * 5) > .41 && k < .78) {
                    s.emis += (k < .12f ? rose : ice) * (pr.par * k * 2.41f);
                }
            }
        }
        if (pr.mat != SERVER && h.face == 2 && a * a + b * b > 0) {
            float du = hu - fabsf(a) - .19f, dv = hv - fabsf(b) - .19f;
            float bolt = sq(du) + sq(dv);
            if (bolt < .014f) {
                s.alb *= .13;
                s.emis += blue * (.09f * g((bolt - .008f) / .002f) * sat(.5f - dv * 6));
                if (bolt < .005f && fabsf(du + dv * .74f) > .023f)
                    s.emis += lilac * .042f;
            }
        }
    }
}
void relic(float x, float z, float w, float tall, float yaw, float tilt, float sunken, float power,
           bool lead = false) {
    V3 foot = screen(x, horizon, z);
    foot.y = terrain(foot.x, z) - sunken * w;
    V3 front = v3(-sinf(yaw), 0, cosf(yaw));
    V3 right = cross(UP, front), up = UP * cosf(tilt) + right * sinf(tilt);
    right = cross(up, front);
    auto p = [&](float a, float b, float c) { return foot + (right * a + up * b + front * c) * w; };
    auto part = [&](float a, float b, float c, float dx, float dy, float dz) {
        return boxF(p(a, b, c), v3(dx, dy, dz) * (w * .5f), right, up, front);
    };
    bool rack = tall > 1.41f;
    float h = rack ? tall - .47f : tall - .446f;
    V3 hue = mix(deep, BLUE * .44, h2(x * 29, z * 19) * .46f);
    pen(SERVER, hue);
    penPar = power;
    part(0, tall * .5 - .25, 0, .91, tall + .5, .76);
    if (rack && !lead) {
        pen(FRAME, pitch);
        part(0, tall, .01, .98, .14, .84);
        if (z > 240)
            return;
        for (int k : {-1, 1}) {
            pen(FRAME, hue);
            part(.447 * k, tall * .5, .39, .068, tall, .079);
        }
        return;
    }
    pen(FRAME, hue);
    penPar = power;
    part(0, h, .31, 1, .885, .46);
    pen(VENT, pitch * .39);
    part(0, h + .044, .548, .91, .667, .073);
    pen(SCREEN, pitch * .21);
    penPar = power;
    int id = part(0, h + .044, .589, .818, .59, .025);
    prims[id].cut = lead;
    if (z > 330)
        return;
    pen(VENT, hue);
    part(-.172, h - .348, .553, .54, .091, .025);
    pen(FRAME, deep);
    part(.246, h - .35, .556, .211, .088, .052);
    for (int k = 0; k < 3; k++) {
        if (lead) {
            int socketSeed = penSeed;
            pen(M_PLAIN, pitch * .16f);
            cyl(p(.186f + k * .062f, h - .346, .58), p(.186f + k * .062f, h - .346, .585), w * .019);
            pen(FRAME, deep);
            penEmis = lilac * .05f;
            cyl(p(.186f + k * .062f, h - .346, .584), p(.186f + k * .062f, h - .346, .587), w * .015);
            penSeed = socketSeed; // Keep the pattern on the other screens.
        }
        pen(M_GLOW, {});
        penEmis = (k == 0 ? rose : ice) * (.15 + power * 1.68);
        cyl(p(.186f + k * .062f, h - .346, .58), p(.186f + k * .062f, h - .346, .589), w * .012);
    }
    for (int k : {-1, 1}) {
        pen(FRAME, hue);
        part(.477 * k, .3f, .32, .045, .96, .37);
        if (z < 220) {
            V3 a = p(.46 * k, h - .23, -.25), b = p(.9 * k, -.34, .51);
            pen(M_PLAIN, pitch * .72);
            swag(a, b, .26 * w, .018 * w, 11);
        }
    }
    if (z < 153) {
        V3 spot = p(0, h - .19, .79);
        lamp(spot, ice * (power * w * w * 1.14), norm(front - UP * .98), .22, .76, .052 * w);
    }
}
void field() {
    Rng rng{747};
    auto r = [&]() { return rng.f(); };
    for (float z = 131; z < 922; z += 8.19f) {
        for (float x = -5; x < 976; x += F / z * 9.2f) {
            float u = x + (r() - .5) * F / z * 4.7, d = z + r() * 5;
            if (fabsf(u - course(d)) < 98 + 48 * r())
                continue;
            if (d < 204 && (u < 304 || u > 706))
                continue;
            if (d > 373 && u > 399 && u < 754)
                continue;
            if (r() < .21f)
                continue;
            float ht = r() > .71 ? 1.56 + 1.76 * r() : .91 + .44 * r();
            float w = 2.38f + 4.02f * r();
            float e = (r() < .19 ? .017f : (1.17 + 2.87 * sq(r()))) * (1 - .64f * sm(651, 845, u));
            relic(u, d, w, ht, (r() - .5) * 1.36f + (u - 480) * .0009f, (r() - .5) * .53, .51 * r(), e);
        }
    }
    relic(681, 108, 9.6, 1.22, .38, -.37, .5, .85);
    relic(61, 178, 7.9, 1.09, .05, .37, .31, 1.61);
    relic(164, 89, 13.5, 1.18, -.69, .171, .13, 1.50, true);
    relic(46, 129, 9.3, 2.54, -.32, -.129, .37, 1.21);
    relic(253, 134, 8.9, 1.23, .17, -.174, .38, 1.26);
    relic(284, 161, 7.1, 2.38, -.56, .163, .37, 1.22);
    relic(839, 117, 11, 1.26, .57, -.24, .21, 1.24);
    relic(755, 155, 9.6, 1.06, .07, .31, .28, .88);
    relic(929, 156, 9.1, 2.04, .62, -.02, .18, .61);
    relic(932, 79, 9.2, 2.29, .52, -.778, .94, .88);
}
void water(V3 p, float dist, Surf &s) {
    float a = fbm2(p.x * .28, p.z * 1.29, 5);
    s.n = norm(v3(.018 * (a - .47), 1, .08f * (a - .49f)));
    s.alb = pitch * .32;
    s.rough = .02;
    s.refl = .29;
    s.emis += blue * (.026f * sq(a));
}
} // namespace valley
#include "afterglow.h"
static V3 ink(V3 a, float x, float y) {
    float k = sm(.008, .244, lum(a));
    return a * mix(v3(.33, .47, .71), v3(1.38, 1.12, 1.09), k);
}
static void build_scene() {
    cam = {v3(0, 32, 0), -Z, X, UP, 680.f / 540};
    T_FAR = 2800;
    FOG_S = .00071;
    FOG_H = 74;
    AMB_SKY = {.22, .26, .43};
    AMB_GND = {.1, .05, .08};
    SUN_ON = true;
    SUN_DIR = norm(v3(-.8, .5, -.4));
    SUN_COL = {1.8, .6, .35};
    SUN_SOFT = .057;
    FOG_AMB = valley::lilac * .112f;
    GROUND_USER = valley::water;
    USER_SURF = valley::material;
    EMIT = valley::air;
    FIREFLY = 17;
    BLOOM = 1.82;
    EXPOSURE = 1;
    VOL_LAMP_MIN = 1e8;
    AO_DIST = 4;
    PXK = 960.f / image_width / 680 * .48;
    FILTER = ink;
    valley::floor();
    valley::scrub();
    valley::ascent();
    valley::field();
    walker::build();
}
