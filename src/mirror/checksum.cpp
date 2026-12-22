// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#define MIRROR_SHIFT (-38.f / 540)
#include "kit.h"

namespace bench {
const float tau = 2 * PI, gap = 8.58f, focus = 670;
const V3 jade = GREEN * v3(.12, 1.65, .97), ice = CYAN * v3(.21, 1.12, 1.71), rose = RED * v3(1.68, .29, .62),
         gilt = ORANGE * v3(1.58, 1.04, .46), skyblue = BLUE * v3(.31, .49, .85),
         bronze = ORANGE * v3(.52, .41, .27), tin = BLUE * v3(.36, .41, .49),
         blueblack = LIGHTER_BACKGROUND * v3(1.32, 1.22, 3.12), lilac = MAGENTA * v3(.68, .48, 1.12);
enum { GEM = M_USER, PLATE, BAYS, BRUSH, COLUMN, SKY };
float G(float x) { return expf(-x * x); }
V3 polar(float a) { return v3(cosf(a), 0, sinf(a)); }
void glow(V3 c) {
    pen(M_GLOW, {});
    penEmis = c;
}
void tube(V3 a, V3 b, float r) { rcone(a, b, r, r); }
void facet(V3 a, V3 b, V3 c) {
    V3 u = b - a, v = c - a, n = cross(u, v);
    float area = len(n);
    if (area < .000001f)
        return;
    Prim p = base();
    p.type = TRI;
    p.c = a;
    p.U = u;
    p.Vv = v;
    p.Wv = n / area;
    // Three altitudes convert barycentric coordinates into distances to the facet edges.
    p.h = {area / len(v), area / len(u), area / len(u - v)};
    prims.push_back(p);
}

void brilliant(int side, float angle) {
    pen(GEM, {}, 0);
    penPar = side;
    // Pavilion, girdle and crown. Alternate courses are rotated half a facet.
    constexpr int count = 8;
    struct Course {
        float h, r, k;
    };
    const Course cut[] = {{.53, 0, .5},     {3.72, 2.78, .5}, {4.77, 3.24, 0}, {5.12, 3.24, 0},
                          {6.14, 2.64, .5}, {6.77, 1.52, 0},  {6.81, 0, 0}};
    auto vertex = [&](Course c, int i) {
        return UP * (gap + side * c.h) + polar(angle + (i + c.k) * tau / count) * c.r;
    };
    for (int j = 0; j < 6; j++)
        for (int i = 0; i < count; i++) {
            Course lo = cut[j], hi = cut[j + 1];
            V3 a = vertex(lo, i), b = vertex(lo, i + 1), c = vertex(hi, i), d = vertex(hi, i + 1);
            if (lo.k > hi.k) {
                facet(a, b, d);
                facet(a, d, c);
            } else {
                facet(a, b, c);
                facet(b, d, c);
            }
        }
}

float edge(const Prim &p, const Hit &h) {
    return fminf(fminf(h.lp.x * p.h.x, h.lp.y * p.h.y), (1 - h.lp.x - h.lp.y) * p.h.z);
}
V3 lensLight(V3 p, V3 d, V3 col) {
    // A strip of clerestory windows broken up by the ribs overhead.
    float a = atan2f(d.x, d.z);
    float lat = d.y + .016f * p.y;
    float ribs = fr(14 * a / PI);
    float high = G((lat - .49f) / .16f) * (.45f + .55f * sm(.03, .18, ribs) * sm(.98, .92, ribs));
    float stripe = G((lat - .52f - .19f * sinf(3 * a)) / .033f);
    float glint = G((lat + .57f - .33f * cosf(2 * a)) / .086f) * (.08f + 1.95f * sq(sinf(3 * a + .35f)));
    return col * (.01f + .07f * sq(sinf(2 * a)) + .81f * high + 3.47f * stripe + 1.94f * glint) +
           gilt * (.19f * G((lat + .08f) / .026f)) + FG * (.42f * sq(high) + .24f * sq(glint));
}
V3 prism(V3 p, V3 rd, V3 n, int side, float bevel) {
    V3 tint = side > 0 ? rose : jade, fire = side > 0 ? gilt : ice;
    float ci = -dot(n, rd);
    V3 reflected = rd + n * (2 * ci);
    float fresnel = .074f + .89f * sq(sq(sat(1 - ci)));
    float mist = fbm3(p * 1.92, 5);
    V3 gloss = lensLight(p, reflected, tint);
    V3 emit = gloss * fresnel;
    float scratch = fbm3(p * v3(8, 15, 8), 4);
    float streak = G((mist - .59f + .046f * scratch) / .018f);
    V3 silver = mix(tint, FG, .48f);
    float flare = sm(.46f, .82f, mist + .12f * scratch);
    emit += silver * (G(bevel / .019f) * (.13f + .84f * mist) + G(bevel / .0055f) * (.9f + 5 * flare));
    emit += tint * ((.13f * streak + .29f * sq(scratch)) * (.12f + .92f * flare));
    // Bend the ray at the first facet and follow internal reflections until it escapes.
    float eta = 1.635f;
    V3 d = rd / eta + n * (ci / eta - sqrtf(1 - (1 - ci * ci) / (eta * eta)));
    float weight = 1 - fresnel;
    for (int i = 0; i < 7; ++i) {
        Hit h;
        if (!trace_prims(p, d, .0001f, 10, &h, false))
            break;
        const Prim &pr = prims[h.id];
        if (pr.mat != GEM)
            break;
        V3 q = p + d * h.t;
        float path = h.t;
        float t = std::clamp(-(p.x * d.x + p.z * d.z) / (d.x * d.x + d.z * d.z + .00001f), 0.f, path);
        V3 foot = p + d * t;
        float rho = sqrtf(sq(foot.x) + sq(foot.z));
        float scatter = G(rho / 1.06f);
        float inclusion = fbm3((p + q) * v3(1.3, 1.7, 1.3), 4);
        float dust = sm(.55, .85, inclusion);
        float core = G(rho / .035f) * 1.85f + G(rho / .17f) * .27f;
        float tip = G((foot.y - gap) / 1.55f);
        V3 inside = mix(tint, fire, sm(.31, .76, inclusion) * .81f) *
                    (.016f + .22f * dust + .098f * scatter + 1.18f * tip);
        // Slender secondary caustics at a grazing angle to the central beam.
        V3 centroid = (p + q) * .5f;
        float phase = centroid.y * .61f + 1.8f * centroid.x + .05f * centroid.z;
        float angle = rho - .75f * fabsf(sinf(phase)) - .14f * inclusion;
        inside += mix(fire, FG, .12f) * (G(angle / .014f) * .39f + G(angle / .071f) * .091f);
        V3 r = d + h.n * (-2 * dot(h.n, d));
        inside += lensLight(q, r, tint) * (.038f + .34f * sm(.43, .69, inclusion));
        inside += mix(tint, FG, .45f) * core;
        inside += tint * (G(edge(pr, h) / .017f) * .69f);
        float veins = fbm3(centroid * v3(4.5, 21, 4.5), 4);
        inside *= .54f + .56f * veins;
        inside += mix(fire, FG, .43f) * (G((inclusion + .081f * veins - .65f) / .0061f) * sm(.42, .86, veins));
        emit += inside * (weight * sm(0, .62, path));
        weight *= expf(-.243f * path);
        if (weight < .015f)
            break;
        float c = -dot(h.n, d), k = 1 - eta * eta * (1 - c * c);
        if (k > 0) {
            V3 out = d * eta + h.n * (eta * c - sqrtf(k));
            float through = 1 - .14f - .84f * sq(sq(sat(1 - sqrtf(k))));
            emit += lensLight(q, out, tint) * (weight * through);
            weight *= 1 - through;
            if (weight < .015f)
                break;
        }
        d = d + h.n * (2 * c);
        p = q;
    }
    return emit;
}

// Circle of light projected on the polished slate. The repeated marks are all
// measured by angle so that they register on the same radial lines.
void floor(V3 p, float dist, Surf &s) {
    float r = sqrtf(sq(p.x) + sq(p.z)), a = atan2f(p.z, p.x) / tau + .5f;
    float grain = fbm2(p.x * 8, p.z * 8, 4), cloud = fbm2(p.x * .6, p.z * .6, 4);
    float lane = r / 1.4f;
    int row = floorf(lane), k = 12 + row * 4;
    float alpha = a * k + h1(row);
    float seam = fminf(fabsf(fr(lane + .5f) - .5f) * 1.4f, fabsf(fr(alpha + .5f) - .5f) * r * tau / k);
    float panel = h2(row, floorf(alpha));
    s.alb = blueblack * ((.28f + .39f * panel + .52f * grain + .68f * cloud) * sm(0, .024, seam));
    s.refl = .073f + .039f * panel;
    s.rough = .049f;
    float h = .00058f;
    s.n = norm(UP + v3(n2(p.x * 22, p.z * 22) - .5f, 0, n2(p.x * 22 + 37, p.z * 22) - .5f) * h * 5);
    auto band = [&](float d, float w) { return G((r - d) / w); };
    auto scale = [&](float d, int count, float depth) {
        float tick = fabsf(fr(a * count + .5f) - .5f) * tau * r / count;
        return G(tick / .018f) * sm(depth, depth - .03f, fabsf(r - d));
    };
    float inlay = band(11.5, .038) + band(11.8, .045) + band(12, .015) + scale(11.65, 216, .084) +
                  scale(11.65, 24, .165) + scale(9.73, 48, .57);
    s.alb = mix(s.alb, bronze, sat(inlay));
    s.emis = gilt * (inlay * .073f);
    if (r > 11.6)
        return;
    float ripple = .52f + .45f * grain + .28f * cloud;
    float rays = .41f + .59f * sq(cosf(24 * PI * a)), fine = .61f + .39f * sq(cosf(120 * PI * a));
    auto caustic = [&](float radius, float power) {
        return (band(radius, .032f) * 3.1f + band(radius, .133f) * .41f + band(radius, .45f) * .097f) * power;
    };
    float rad = caustic(1.27, .91) + caustic(1.57, .47) + caustic(4.01, .46) + caustic(4.22, .19) +
                caustic(7.56, 1.43) + caustic(7.69, .42) + caustic(8.75, .67) + caustic(10.46, .18);
    float ticks = scale(8.23, 216, .117) + scale(8.23, 72, .29) + scale(8.23, 12, .456);
    float knots = scale(2.81, 36, .88) + scale(5.86, 36, 1.11);
    float x = cosf(a * tau) * r, z = sinf(a * tau) * r;
    float lobe = 0;
    for (int i = 0; i < 6; i++) {
        float b = i * tau / 6;
        float u = x - 2.105f * cosf(b), v = z - 2.105f * sinf(b);
        float delta = sqrtf(u * u + v * v) - 3.97f;
        lobe += .34f * G(delta / .023f) + .093f * G(delta / .057f);
    }
    V3 pearl = mix(jade, ice, .37);
    s.emis += (mix(pearl, FG, .12f) * (rad * fine + .39f * band(1.1, 1.25) + .089f * band(6, 2.8)) +
               gilt * (.86f * ticks + .093f * knots) + mix(rose, gilt, .36) * (lobe + .12f * band(4.31, .47)) +
               FG * (G(r / .33) * 4 + G(r / .98) * .72)) *
              (1.21f * ripple * rays);
}
V3 dusk(V3 d);
void material(const Prim &pr, const Hit &h, V3 p, V3 rd, float dist, Surf &s) {
    if (pr.mat == SKY) {
        s.emis = dusk(rd) * 1.24f;
    } else if (pr.mat == GEM) {
        s.emis = prism(p, rd, h.n, pr.par, edge(pr, h));

    } else if (pr.mat == BAYS) {
        float u, v, w, t;
        face_uv(pr, h, u, v, w, t);
        float a = (u + w) * 2.13f, b = (v + t) * 3.5f;
        float shade = h3(floorf(a), floorf(b), pr.seed);
        float g = h3(floorf(a / 5), floorf(b / 3), pr.seed + 475);
        float xx = fabsf(fr(a) - .5f), yy = fabsf(fr(b) - .5f);
        s.alb *= xx > .43 || yy > .36 ? .54f : 1;
        if (xx < .31 && yy < .21 && shade * .41 + g * .59 > .58)
            s.emis = mix(gilt, rose, h1(pr.seed)) * (.064f + .36f * shade * shade);
    } else if (pr.mat == PLATE || pr.mat == BRUSH || pr.mat == COLUMN) {
        bool enamel = pr.mat != PLATE;
        V3 l = norm(UP * std::clamp(p.y, .5f, 16.f) - p), facing = norm(l - rd);
        V3 light = mix(jade, rose, sm(3.4f, 11.7f, p.y));
        float nl = sat(dot(l, s.n)), spec = powf(sat(dot(facing, s.n)), 85.f);
        float secondary = powf(sat(dot(norm(l + v3(-.47, .13, .21) - rd), s.n)), 127.f);
        float lacquer = fbm2(h.lp.x * 5.f, h.lp.y * .51f, 4);
        float rim = 1 + sq(sat(1 + dot(rd, s.n))) * 4;
        s.emis = (light * (nl * (.021f + .24f * spec)) + .14f * secondary * gilt) *
                 ((.42f + lacquer) * rim * sm(0, 3, p.y));
        // Burnished collars on the telescope. Use the distance to the
        // rolled edge for its highlight on both the cap and the cylinder.
        if (pr.type == CYL && p.z > 14 && p.x < -5 && pr.h.x < .64f) {
            float r = hypotf(h.lp.x, h.lp.z);
            float margin = h.face ? pr.h.x - r : fminf(h.lp.y, pr.h.y - h.lp.y);
            float cut = G((margin - .008f) / .005f);
            float turned = n2((h.face ? r : h.lp.y) * 173, h.lp.x * .34f);
            float brush = fbm3(p * 35.f, 3);
            float glint = sq(sat(dot(s.n, norm(v3(.28f, .87f, .52f)))));
            float shine = powf(sat(dot(s.n, norm(v3(.68f, .64f, .59f)))), 169);
            s.emis += mix(gilt, ice, enamel ? .67f : .18f) *
                      ((.49f + .46f * turned + .44f * brush) *
                       (cut * (.087f + .24f * glint) + .19f * shine + glint * (.02f + .052f * brush)));
            if (!enamel && h.face && pr.h.x < .13f) {
                float groove = G((r - pr.h.x * .78f) / .003f);
                float a = h1(pr.seed) * tau;
                float slit = G((h.lp.z * cosf(a) + h.lp.x * sinf(a)) / .0038f) * sm(.7f, .54f, r / pr.h.x);
                s.emis *= 1 - .74f * slit;
                s.alb *= 1 - .81f * slit;
                s.emis += gilt * (.18f * groove);
            }
        }
        if (!enamel) {
            // The edge of each brass bezel catches a sliver of window light.
            float key = sat(dot(s.n, norm(v3(-.3, 1, .4))));
            float edge = 1 - sat(-dot(s.n, rd));
            s.emis += gilt * ((.035f + .13f * sq(edge)) * sq(key) * (.27f + lacquer));
        }
        if (enamel) {
            float u, v, w, b;
            face_uv(pr, h, u, v, w, b);
            float grain = fbm2(u * 18, v * .78f, 4), dust = fbm3(p * 1.1f, 4);
            float seam = pr.mat == COLUMN ? line_mask(h.lp.y, 1.3, .034, .003) : 0;
            s.emis *= .72f * (.56f + grain);
            s.alb = pr.col * (.48f + .51f * dust + .48f * grain) * (1 - .74f * seam);
            return;
        }

        float grain = fbm3(p * .58f, 5), pits = fbm3(p * 12, 3);
        float patina = sm(.42, .75, grain + .16f * (pits - .5f));
        s.alb = pr.col * (.58f + .77f * pits) * (.43f + grain) * (1 - .53f * patina);
        s.emis += pr.col * (.017f + .032f * grain);
    }
}

void brass(float gain = 1) { pen(PLATE, bronze * gain, .1, .18); }
void metal(float gain = 1) { pen(PLATE, tin * gain, .075, .26); }
void ink(float gain = 1) { pen(BRUSH, blueblack * gain, .045, .27); }
void lensFrame(V3 c, V3 ax, float radius, float thick) {
    V3 vertical = norm(UP - ax * ax.y), side = norm(cross(vertical, ax));
    auto radial = [=](float a) { return vertical * cosf(a) + side * sinf(a); };
    brass(.76);
    ring(c, ax, radius, thick, 432);
    brass();
    ring(c, ax, radius + thick * 1.52, thick * .33, 432);
    glow(gilt * .61);
    ring(c + ax * (thick * .96), ax, radius, thick * .087, 432);
    for (int i = 0; i < 360; i++) {
        V3 u = radial(i * tau / 360);
        bool major = i % 30 == 0;
        float r = major ? .76f : i % 5 == 0 ? .45f : .23f;
        V3 origin = c + u * (radius - thick * .91);
        brass(1.1);
        beam(origin, origin - u * r, major ? .076 : .033, major ? .089 : .017);
        if (major) {
            V3 base = c + u * radius;
            brass(.55);
            cyl(base - ax * .29, base + ax * .29, .31);
            metal(.33);
            cyl(base + ax * .27, base + ax * .32, .25);
            glow(gilt * 2);
            ring(base + ax * .34, ax, .18, .015, 32);
            sph(base + ax * .36, .066);
        }
    }
}

void hall() {
    // Match the depth of the haze at the edge of the stage to the open sky.
    pen(SKY, {}, 0);
    box(v3(0, 0, -44), v3(96, 96, .1));
    // The dome is open towards the meridian.
    Rng rng{1743};
    for (int i = -15; i <= 15; i++) {
        float a = i * tau / 42;
        V3 u = v3(sinf(a), 0, -cosf(a)), v = cross(u, UP);
        V3 b = u * 27;
        auto block = [&](float x, float y, float z, float w, float h, float d) {
            boxF(b + v * x + UP * y + u * z, v3(w, h, d), v, UP, u);
        };
        ink(.82);
        int bay = abs(i);
        if (bay < 4)
            continue;
        block(0, 1, 0, 2.1, 1, .7);
        pen(BAYS, blueblack * .28);
        block(0, 14, 1.4, 2.13, 13, 1);
        for (float s : {2.6f, 7.5f, 14.f, 22.f}) {
            ink(.64);
            block(0, s, .29, 2.22, .28, .71);
            brass();
            block(0, s + .23, -.47, 2.14, .039, .065);
            glow(gilt * .37);
            block(0, s - .24, -.43, 2.03, .046, .049);
        }
        for (int k = -1; k <= 1; k += 2) {
            ink(1.1);
            block(k * 1.83, 14, -.5, .23, 14, .6);
            brass();
            block(k * 1.83, 14, -1.13, .063, 14, .073);
        }
    }
    for (int i = -7; i <= 7; i++) {
        if (abs(i) < 3)
            continue;
        V3 b = polar(i * .309f - PI / 2) * 19;
        pen(COLUMN, blueblack * 1.45f, .05, .31);
        cyl(b, b + UP * 26, 1.04);
        for (int j = 0; j < 16; j++) {
            V3 q = b + polar(j * tau / 16) * 1.01;
            metal(.25);
            cyl(q, q + UP * 26, .083);
        }
        for (float h : {1.2f, 3.f, 12.f, 19.f}) {
            V3 q = b + UP * h;
            ink();
            cyl(q - UP * .34, q + UP * .34, 1.28);
            brass();
            for (int k : {-1, 1})
                cyl(q + UP * (k * .28), q + UP * (k * .36), 1.33);
            glow(gilt * .55);
            ring(q, UP, 1.276, .025, 84);
        }
        for (int j = 0; j < 3; j++) {
            V3 q = b + norm(-b) * 1.62f + cross(norm(-b), UP) * (j - 1) * .41f;
            float start = 4.8f + 2.1f * rng.f(), end = start + 1.34f + 1.14f * rng.f();
            brass();
            tube(q + UP * end, q + UP * 22, .018);
            for (float y : {start, end})
                cyl(q + UP * (y - .076), q + UP * (y + .076), .159);
            V3 flame = mix(gilt, rose, .49f);
            glow(flame * (.82f + 1.44f * rng.f()));
            cyl(q + UP * start, q + UP * end, .057);
            for (int k = 0; k < 6; k++) {
                V3 e = q + polar(k * tau / 6) * .096f;
                brass(.72);
                tube(e + UP * start, e + UP * end, .009f);
            }
            for (float t : {.12f, .16f, .87f, .91f}) {
                V3 e = q + UP * mixf(start, end, t);
                brass();
                ring(e, UP, .099f, .011f, 22);
            }
            for (int side : {-1, 1}) {
                V3 tip = q + UP * (side < 0 ? start : end);
                brass();
                cyl(tip, tip + UP * (.25 * side), .117);
                glow(gilt * 1.73);
                cyl(tip + UP * (side * .148), tip + UP * (side * .194), .129);
                brass();
                tube(tip + UP * (side * .25), tip + UP * (side * .55), .025);
                sph(tip + UP * (side * .52), .056);
            }
            if (j == 1) {
                lamp(q + UP * ((start + end) * .5f) - norm(b) * .29f, flame * 6.3);
                lamp(q + UP * (end + .31f) - norm(b) * .35f, flame * 3.1);
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        float r = 13.7 + i * .74f, y = .29f * (i + 1);
        ink();
        ring(UP * y, UP, r, .39, 384);
        brass();
        ring(UP * (y + .36), UP, r - .14, .036, 384);
        glow((i == 0 ? ice : gilt) * .31f);
        ring(UP * (y + .142), UP, r - .36, .022, 384);
    }
    // Rim of the observation deck with stair markers and an outer balustrade.
    for (int j = 0; j < 144; j++) {
        V3 b = polar(j * tau / 144) * 15.48f;
        metal(.41f);
        cyl(b, b + UP * 1.82f, .057f);
        if (j % 3 == 0) {
            brass(.81f);
            cyl(b + UP * 1.61f, b + UP * 2.1f, .109f);
            glow(gilt * .86f);
            cyl(b + UP * 1.84f, b + UP * 2.02f, .119f);
        }
    }
    for (float h : {1.25f, 1.49f, 1.81f}) {
        brass(.78f);
        ring(UP * h, UP, 15.48f, h == 1.81f ? .041f : .019f, 420);
    }
    V3 c = v3(.61, 9, -14.7);
    lensFrame(c, norm(v3(-.05, .06, 1)), 12.47, .235);
    lensFrame(c + Z * .32, norm(v3(.49, .14, 1)), 11.51, .13);
    for (int i = 0; i < 2; i++) {
        V3 ax = norm(v3(i ? -.72 : .59, 1, i ? .37 : -.31));
        brass();
        ring(c, ax, 10.86f + i * .76f, .078f, 384);
        glow(gilt * .62);
        ring(c, ax, 10.98f + i * .76f, .016f, 384);
    }
}

void telescope(V3 pivot, V3 d) {
    V3 v = norm(cross(UP, d)), w = cross(d, v);
    auto barrel = [&](float a, float b, float r) { cyl(pivot + d * a, pivot + d * b, r); };
    auto plate = [&](float t, float r) {
        brass(.88);
        barrel(t - .064, t + .064, r);
        metal(.52);
        ring(pivot + d * t, d, r, .022, 96);
        brass(1.32);
        for (int i = 0; i < 16; i++) {
            V3 u = w * cosf(i * tau / 16) + v * sinf(i * tau / 16);
            cyl(pivot + d * t + u * (r - .01), pivot + d * t + u * (r + .045), .036);
        }
    };
    ink(.73);
    barrel(-2.35, 2.21, .44);
    barrel(2.1, 3.13, .55);
    for (float t : {-2.35f, -1.93f, -1.32f, -.24f, .24f, .96f, 2.06f})
        plate(t, .48);
    plate(2.25, .59);
    plate(3.13, .59);
    for (int i = 0; i < 8; i++) {
        V3 u = w * cosf(i * tau / 8) + v * sinf(i * tau / 8);
        brass(.65);
        tube(pivot + u * .448f - d * 2.3, pivot + u * .448f + d * 2.2, .019);
    }
    // Finder scope on the sight line and shadowed adjustment wheels.
    V3 ret = pivot + w * .67f;
    for (float x : {-.68f, .41f}) {
        brass(.91);
        tube(pivot + d * x + w * .45f, ret + d * x, .036);
        ring(ret + d * x, d, .114f, .016, 48);
    }
    ink();
    cyl(ret - d * 1.01f, ret + d * .86f, .097);
    for (float x : {-1.02f, -.83f, .83f}) {
        brass(1.45);
        cyl(ret + d * (x - .033), ret + d * (x + .033), .12);
    }
    for (float x : {-.76f, 1.68f}) {
        for (int i = 0; i < 32; i++) {
            V3 e = w * cosf(i * tau / 32) + v * sinf(i * tau / 32);
            V3 p = pivot + d * x + e * .443f;
            brass();
            tube(p, p + d * .12f, .012f);
        }
    }
    brass();
    barrel(-2.69, -2.31, .31);
    ink();
    barrel(-3.21, -2.52, .18);
    brass();
    barrel(-3.23, -3.12, .22);
    metal(.35);
    cyl(pivot - v * .81, pivot + v * .81, .37);
    V3 base = pivot - UP * 1.09;
    for (int k : {-1, 1}) {
        V3 mount = pivot + v * k * .69;
        brass(.78);
        ring(mount, v, .38, .058, 80);
        ink();
        beam(mount, base + v * k * .69, .115, .11);
        glow(ice * .8f);
        ring(mount + v * k * .14, v, .29, .012, 56);
        V3 ringCenter = mount + v * k * .145f;
        brass();
        cyl(ringCenter - v * k * .024f, ringCenter + v * k * .119f, .106f);
        for (int j = 0; j < 64; j++) {
            V3 axis = w * cosf(j * tau / 64) + d * sinf(j * tau / 64);
            glow(gilt * (j % 4 == 0 ? .8 : .19));
            tube(ringCenter + axis * (j % 4 == 0 ? .17f : .204f), ringCenter + axis * .235f, .0045f);
        }
    }
    ink();
    beam(base - v * .82, base + v * .82, .18, .18);
    cyl(base - UP * 5, base, .41);
    for (int i = 0; i < 4; i++) {
        brass();
        ring(base - UP * (.33 + .14 * i), UP, .418, .034, 96);
    }
}

V3 air(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.13)
        return {};
    float t = std::clamp(-(o.x * d.x + o.z * d.z) / (d.x * d.x + d.z * d.z), 0.f, dist);
    V3 q = o + d * t;
    float r = sqrtf(sq(q.x) + sq(q.z)), h = q.y - gap;
    V3 color = mix(jade, rose, sm(-.42, .42, h));
    V3 c = color * (.021f * G(r / 6) * G(h / 8) + .12f * G(r / 1.54f) * G(h / 2));
    float intensity = (6 * G(r / .049f) + .48f * G(r / .135f) + .17f * G(r / .45f)) * sm(10.1f, 5, h);
    c += mix(color, FG, .41) * intensity;
    c += mix(gilt, FG, .65) *
         (8 * G(r / .19) * G(h / .19) + .76f * G(r / 2.6) * G(h / .021) + .13f * G(r / 7) * G(h / .052));
    float side = (q.x * d.z - q.z * d.x);
    float spikes = G((h - .79f * side) / .024f) + G((h + .79f * side) / .024f);
    c += FG * (.72f * spikes * G(r / .64f) + .24f * G(h / .094f) * G(r / 1.41f));
    // Light collecting in the haze behind the floor and around the glass.
    float depth = sm(42, 65, dist);
    if (depth > 0) {
        float turbulence = fbm2(d.x * 13, d.y * 28, 5);
        float fog = fbm2(d.x * 16 + 3 * turbulence, d.y * 45 + 2 * turbulence, 6);
        float floorLight = G((d.y + .128f + .062f * (turbulence - .5f)) / .114f);
        tr = 1 - depth * fmaxf(sm(-.013f, -.10f, d.y), .72f * floorLight);
        V3 vapor = mix(lilac, ice, .35f + (.37f * fog));
        c += vapor * (.113f * floorLight * depth * (.13f + .75f * fog + 1.03f * sq(turbulence)));
    }
    return c;
}

V3 dusk(V3 d) {
    float x = 5 * d.x, y = 6 * d.y;
    float mist = fbm2(x, y, 5), fog = fbm2(x * 3 + 2 * mist, y * 3, 6);
    float gal = G((y - .51f * x - .36f - .81f * (mist - .5f)) / .74f);
    V3 c = skyblue * (.047f + .15f * mist * fog) + lilac * (.012f + .53f * gal * fog * fog);
    float u = x * 61, v = y * 51;
    int a = floorf(u), b = floorf(v);
    float h = h2(a, b);
    if (h > .88) {
        float r = .033f + .072f * sq(h3(a, b, 77));
        float dx = fr(u) - .5f, dy = fr(v) - .5f;
        c += mix(ice, gilt, h3(a, b, 55)) * ((.12f + 1.81f * sq(h3(a, b, 8))) * G(dx / r) * G(dy / r));
    }
    return c;
}
} // namespace bench

static V3 sky(V3 d) { return bench::dusk(d); }
static void build_scene() {
    using namespace bench;
    cam = {v3(-3.3, 7.8, 30), -Z, X, UP, focus / 540.f};
    GROUND_USER = bench::floor;
    USER_SURF = material;
    EMIT = air;
    PXK = 960.f / image_width / focus * .48f;
    FOG_S = .0044f;
    FOG_H = 18;
    FOG_AMB = skyblue * .16;
    AMB_SKY = skyblue * .47 + rose * .035;
    AMB_GND = jade * .064;
    VOL_LAMP_MIN = 1.3f;
    LIGHT_CUT = .015f;
    BLOOM = 2.0;
    FIREFLY = 18;
    EXPOSURE = 1.26f;
    VIGN = .42f;
    T_FAR = 120;
    AO_DIST = 2.2;
    brilliant(1, .07f);
    brilliant(-1, -.14f);
    hall();
    telescope(v3(-9.41, 5.95, 19), norm(v3(.59, .33, -1)));
    Rng dust{9536};
    for (int i = 0; i < 740; i++) {
        float h = dust.f() * 16.2f - 8.1f;
        float radius = (.41f + fminf(.79f * fabsf(h), 3.1f)) + (4.4f + .9f * h1(i)) * sq(dust.f());
        V3 p = UP * (gap + h) + polar(tau * dust.f()) * radius;
        float sz = .0035f + .015f * sq(dust.f());
        V3 hue = mix(h > 0 ? rose : jade, gilt, dust.f());
        // Leave the sight line through both tips completely clear.
        if (fabsf(p.x - cam.pos.x * p.z / cam.pos.z) < .36f)
            continue;
        glow(mix(hue, FG, .21f) * (.88f + 3.82f * sq(dust.f())));
        sph(p, sz);
    }
    lamp(UP * 8.5, gilt * 19);
    lamp(UP * 1.1, jade * 36);
    lamp(v3(0, 17, 0), rose * 52);
    lamp(v3(-8, 8, 17), ice * 8);
    lamp(v3(-9, 5.5, 21), gilt * 4.5);
    lamp(v3(-12, 6.4, 17), gilt * 17);
    lamp(v3(8, 8, 13), rose * 29);
    lamp(v3(-8, 9, -4), gilt * 46);
    lamp(v3(7, 7, -4), ice * 54);
}
