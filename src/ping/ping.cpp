// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "ping_common.h"

static const float K = 1.f / 3960;
static inline float sea(float x, float z) { return -(x * x + z * z) * K; }
static inline V3 coast(float x, float z) { return v3(x, sea(x, z), z); }

// The wave height field is shared by the sea surface, the emissive foam
// and the launch points of the individual spray droplets.
struct Pulse {
    float x, z, r, scale, gain;
    V3 hue;
};
static const Pulse pulses[] = {
    {0, 0, 64, 1, 1, emerald},         {44, -27, 27, .63f, .73f, aqua},  {-45, 14, 23, .44f, .46f, aqua},
    {34, 37, 21, .39f, .64f, aqua},    {-25, -32, 15, .29f, .41f, aqua}, {88, 6, 32, .5f, .46f, aqua},
    {-88, 68, 39, .56f, .5f, aqua},    {-30, 107, 31, .44f, .54f, aqua}, {83, 114, 46, .53f, .62f, aqua},
    {-133, 154, 58, .58f, .42f, aqua}, {176, 175, 41, .56f, .5f, aqua},  {-96, 248, 67, .64f, .52f, aqua}};
static inline float profile(float q) {
    float v = q * (q < 0 ? .42f : .8f);
    return 2.55f * spike(v * v) + .43f * bell(q * .47f) - .38f * bell((q - 3) * .55f) +
           .36f * bell((q + 7) * .86f) + .18f * bell((q + 11) * 1.3f);
}
static inline float turbulence(float x, float z) { return fbm2(x * .52f + 11, z * .52f + 2, 5) - .49f; }
static float elevation(float x, float z) {
    float y = 0;
    for (auto &w : pulses) {
        float q = (sqrlen(x - w.x, z - w.z) - w.r) / w.scale;
        if (q > 8 || q < -16)
            continue;
        float n = turbulence(x, z);
        float e = profile(q + 1.1f * n);
        y += w.scale * (e * (1 + .87f * n + .21f * (n2(x * 4, z * 4) - .5f)));
    }
    return y;
}
static constexpr int dim = 4096;
static std::vector<float> field;
static void prepare() {
    field.resize(dim * dim);
#pragma omp parallel for schedule(dynamic, 8)
    for (int j = 0; j < dim; j++)
        for (int i = 0; i < dim; i++) {
            float x = i / 16.f - 128, z = j / 16.f - 100;
            field[j * dim + i] = elevation(x, z) * sm(127, 115, fabsf(x)) * sm(155, 139, z);
        }
}
static float wave(float x, float z) {
    float fx = (x + 128) * 16, fz = (z + 100) * 16;
    int i = int(fx), j = int(fz);
    if (unsigned(i) >= dim - 1 || unsigned(j) >= dim - 1)
        return 0;
    const float *r = field.data() + j * dim + i;
    return mixf(mixf(r[0], r[1], fx - i), mixf(r[dim], r[dim + 1], fx - i), fz - j);
}
// Find the planet's limb analytically, then search across the crest
// layer only where the camera ray enters the active patch of sea.
static float oceanHit(V3 d, float &limb) {
    V3 o = cam.pos;
    float a = (d.x * d.x + d.z * d.z) * K, b = d.y + 2 * K * (o.x * d.x + o.z * d.z), c = o.y - sea(o.x, o.z);
    limb = b + 2 * sqrtf(a * c);
    if (limb >= 0)
        return 1e5;
    float disc = b * b - 4 * a * c;
    float t = 2 * c / (-b + sqrtf(fmaxf(0, disc)));
    if (o.z + t * d.z > 172 || fabsf(o.x + t * d.x) > 146)
        return t;
    float u = 2 * (c - 6) / (-b + sqrtf(disc + 24 * a)), du = 0;
    for (int i = 0; i < 96; i++) {
        V3 p = o + d * u;
        float dy = p.y - sea(p.x, p.z) - wave(p.x, p.z);
        if (dy <= .00015f) {
            if (du > .001f) {
                float lo = u - du;
                for (int j = 0; j < 7; j++) {
                    float m = .5f * (u + lo);
                    V3 v = o + d * m;
                    if (v.y - sea(v.x, v.z) > wave(v.x, v.z))
                        lo = m;
                    else
                        u = m;
                }
            }
            return u;
        }
        du = fmaxf(.009f, dy * .282f);
        if (o.y + u * d.y - sea(p.x, p.z) < .02f && dy < .021f && dy > 0 && wave(p.x, p.z) == 0)
            return t;
        u += du;
    }
    return u;
}

#include "ping_light.h"
static void archipelago();
static int firstSpray;
static void build_scene() {
    V3 p = {10, 61, -145};
    set_camera(p, p + v3(0, -tanf(.406f), 1), 1.45f);
    float roll = -.096f;
    cam.right = cam.right * cosf(roll) + cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    prepare();
    archipelago();
    firstSpray = int(prims.size());
    spray();
    filaments();
}

static V3 solid(const Hit &h, V3 o, V3 d, bool mirror) {
    auto &b = prims[h.id];
    if (b.mat == LAMP) {
        if (b.type == CYL && b.h.x > 1.41f) {
            float u = h.lp.x * 4;
            float grid = fr(u) < .12f ? .31f : 1.f;
            return b.emis * (grid * (.4f + 1.4f * n2(u * .53f, b.seed)));
        }
        return b.emis;
    }
    V3 p = o + d * h.t, n = h.n;
    float y = p.y - sea(p.x, p.z);
    float r = sqrlen(p.x, p.z), a = atan2f(p.z, p.x);
    V3 key = norm(v3(.45f, .43f, 1));
    float dir = sat(dot(n, key));
    float rim = sq(1 - sat(-dot(n, d)));
    float facing = sat(-dot(n, spoke(a, 1)) + .18f);
    V3 light = BLUE * (.26f + .31f * n.y) + violet * (.24f * rim) + dusk * (1.75f * dir);
    if (!mirror && dir > 0 && trace_prims(p + n * .003f, key, .003f, 22, nullptr, true))
        light *= .38f;
    light += emerald * (facing * 6 * spike(.25f * r));
    light += emerald * (spike((r - 64) * .16f) * 2.1f * sat(.4f + n.y * .3f));
    for (auto &w : pulses) {
        V3 l = coast(w.x, w.z) + up(w.scale == 1 ? 15 : 4) - p;
        light += w.hue * (45 * (.27f + sat(dot(n, norm(l)))) / (6 + dot(l, l) * .58f));
    }
    float ao = sm(-.4f, 2.8f, y);
    float th = h1(b.seed);
    V3 c = b.col * light * (.42f + .58f * ao);
    if (b.type == CYL && b.h.x > 1) {
        float u = h.lp.x;
        float stripe = fr(u * 8);
        c += mint * (.066f * h2(floorf(u * 3), b.seed));
        c += mint * (sm(.052f, .005f, fabsf(stripe - .62f)) * .14f);
    }
    if (p.z < -65) {
        float a = 1.3f * sat(.3f + n.y * .75f + n.z * .6f);
        c += b.col * (dusk * .31f + emerald * .34f) * a;
    }
    V3 q = h.lp;
    if (b.mat == FACET) {
        float layer = (p.y + .18f * p.x - .12f * p.z) * 4 + fbm3(p * 2, 3) * .37f;
        float grain = fbm3(p * v3(2, 6, 2), 4);
        c *= .43f + .72f * grain + .23f * n2(layer, th * 52) + .34f * sm(.95f, 1, fr(layer));
        c += dusk * (.024f * sm(.42f, .74f, grain) * sm(-.1f, .45f, n.y));
        float wet = sm(-58, -74, p.z) * sm(.32f, .68f, grain) * (.24f + rim);
        c += (aqua * .022f + dusk * .039f) * (wet * (.44f + .56f * ao));
    }
    if (b.type == BOX && b.mat != FACET) {
        V3 g = b.h - v3(fabsf(q.x), fabsf(q.y), fabsf(q.z));
        float u = (h.face % 3 == 0 ? q.z : q.x), v = (h.face % 3 == 1 ? q.z : q.y);
        float edge = h.face % 3 == 0 ? fminf(g.y, g.z) : h.face % 3 == 1 ? fminf(g.z, g.x) : fminf(g.x, g.y);
        float seam = sm(.021f, .004f, edge);
        c += light * (.055f * seam);
        if (n.y > .9f)
            c += (violet + aqua) * (sm(-58, -74, p.z) * (.006f + .016f * th) * (.4f + seam));
        float a = u * 4 + th * 11, bay = v * 2 + th * 14;
        float m = h3(floorf(a), floorf(bay), b.seed);
        c *= .8f + .46f * m;
        c *= .45f + .55f * sm(0, .043f, fminf(fr(a), fr(bay)));
        if (b.mat == CITY) {
            float U = (u + 12) * 6, V = (v + 12) * 6;
            float f = h3(floorf(U), floorf(V), b.seed);
            if (fabsf(n.y) < .42f) {
                if (fr(U) < .68f && fr(V) < .34f && f > .6f && m > .26f)
                    c += b.emis * (.3f + 1.7f * sq((f - .6f) * 2.5f));
                if (g.y < .13f && g.y > .067f && fr(u * 2.8f) > .14f)
                    c += b.emis * 1.3f;
                if (m > .4f && edge < .047f && edge > .021f)
                    c += b.emis * .56f;
            } else if (n.y > .7f) {
                c += light * (.02f * sm(.019f, 0, fabsf(fr(U) - .5f)) + .02f * th);
                if (edge < .074f && edge > .045f && m > .45f)
                    c += b.emis * .6f;
            }
        }
    }
    return c;
}
static V3 heavens(V3 d, float l) {
    float x = d.x / d.z, y = d.y / d.z;
    float sun = bell((x - .23f) * 4.4f);
    float mist = fbm2(x * 5, 40 * y, 6);
    V3 c = BACKGROUND * 1.16f;
    c += violet * (.22f * bell(l * 26) * (.29f + sun) * (mist + .5f));
    float bands = fbm2(8 * x + 2 * mist, 100 * y, 6);
    c += violet * (.19f * bell(l * 23) * bands * bands);
    c += violet * (sun * expf(-l * 56) * (.75f + .25f * mist));
    c += dusk * ((.12f + .65f * sun) * expf(-l * 76)) + BRIGHT_BLUE * ((.16f + 1.35f * sun) * bell(l * 440));
    float u = x * 142, v = y * 142;
    float k = h2(floorf(u), floorf(v));
    if (k > .86f) {
        float r = sqrlen(fr(u) - .15f - .7f * h1(k * 7812), fr(v) - .15f - .7f * h1(k * 5181));
        c += BRIGHT_BLUE * (bell(r * 20) * (.15f + 4 * powf(k, 79)));
    }
    return c;
}

// Over the limb the scatter changes from blue-violet twilight to the
// pale rim of the sunlit atmosphere. A broad, broken bank of high mist
// sits between us and the last group of islands.
static V3 air(V3 c, V3 d, float t, float l) {
    float x = d.x / d.z;
    float sun = bell((x - .23f) * 4.4f);
    float rose = bell((x - .23f) * 9);
    V3 dawn = violet * v3(1.72f, .81f, .92f);
    float rise = sm(243, 404, t);
    c += dawn * (.56f * rose * bell(l * 44) * rise);
    c += BRIGHT_MAGENTA * (rose * bell(l * 152) * 1.15f * rise);
    c += BRIGHT_BLUE * (5.5f * spike((x - .23f) * 95) * spike(l * 139) * rise);
    c += dawn * (.34f * spike((x - .23f) * 24) * bell(l * 15) * rise);
    if (l > .047f || t < 180)
        return c;
    float s = sm(180, 269, t) * sm(.047f, .019f, l);
    float y = l + sin(x * 3) * .011f;
    float n = fbm2(x * 7, y * 46, 5);
    float m = fbm2(x * 14 + n * 1.1f, 83 * y + n * .65f, 7);
    float f = fbm2(46 * x + m * 3.5f, 198 * y + 4.5f * m, 6);
    float cover = .37f * n + .41f * m + .22f * f;
    float cap = sm(.04f, -.017f, y) * sm(-.185f, -.11f, y);
    float density = sm(.39f, .7f, cover) * s * cap;
    V3 haze = mix(dusk * .12f, dawn * .81f, sq(sun));
    V3 veils = haze * (.28f + .72f * m) + dusk * (f * f * .39f);
    veils += BRIGHT_MAGENTA * ((.061f + .58f * rose) * sm(.38f, .71f, f) * bell((l + .03f) * 26));
    return mix(c, veils, density * .8f);
}

// The smaller pulses add linearly. Where wakes cross, concentrate
// their energy into irregular bright caustics.
static V3 signals(V3 p, float chop, float crest, float noise) {
    V3 c{};
    float prev = 0;
    for (auto &w : pulses) {
        float x = p.x - w.x, z = p.z - w.z;
        float r = sqrlen(x, z);
        float q = (r - w.r) / w.scale;
        if (q > 20 || q < -34)
            continue;
        float b = turbulence(p.x, p.z);
        float h = q + 1.1f * b;
        float f = fbm2(p.x * 2 + noise * 4, p.z * 2 + 5 * chop, 4);
        float u = h + 1.7f * (f - .51f);
        float line = spike((u - .68f) * 4.f);
        float body = spike(h * .63f);
        float foam = (.14f + f * f * 2.7f) * (.48f + crest * 1.36f);
        float strips = spike((u + 7) * 7) + spike((u + 11) * 8) * .54f + spike((u + 14) * 10) * .34f;
        float tail = sm(0, -4, h) * sm(-27, -9, h);
        float side = sm(1, 4, h) * sm(14, 3, h);
        float wake = .5f + .5f * cosf((h + f * 2.7f) * 2.4f);
        float lanes = (tail + .26f * side) * (.009f + .097f * sq(sq(wake)) * foam);
        float rim = spike((h - .1f) * 8);
        float hot = (2.6f * line + .2f * body + 1.1f * strips) * foam + .55f * rim + body * .095f;
        if (w.scale == 1) {
            hot += .95f * spike((q + 4.8f) * 13) + .47f * spike((q - 3.55f) * 12);
            float seq = fr(atan2f(z, x) * 19 / tau + .84f);
            if (h > 4 && h < 7 && seq < .73f) {
                hot += 1.3f * spike((q - 5.65f) * 17) * sm(.73f, .62f, seq) * sm(0, .02f, seq);
                if (seq < .54f)
                    hot += .92f * spike((q - 6.14f) * 24) * sm(.54f, .38f, seq) * sm(0, .035f, seq);
            }
        }
        float focus = .53f + .64f * sm(.22f, .75f, fbm2(.08f * p.x, .07f * p.z, 4));
        float comb = 0;
        if (w.scale == 1) {
            float a = atan2f(z, x) * 1152 / tau;
            float ticks = sm(.072f, .021f, fabsf(fr(a) - .5f));
            float gate = sm(.49f, .57f, fr(a / 64)) * sm(1, .92f, fr(a / 64));
            comb = ticks * sm(6, 5, h) * sm(3, 4, h) * gate;
        }
        float power = w.gain * (hot + lanes + .032f * spike(h / 7) + .48f * comb) * focus;
        float scatter = sm(.28f, .76f, noise);
        power *= sm(20, 9, q) * sm(-34, -24, q);
        c += w.hue * (power * (.58f + 1.65f * scatter)) + ice * (prev * power * 3.3f);
        prev += power;
    }
    return c;
}
static V3 water(V3 p, V3 d, float dist) {
    float x = p.x, z = p.z, r = sqrlen(x, z);
    float n = fbm2(.15f * x, .28f * z, 5);
    float w = fbm2(.83f * x + n * 3, 3 * z + x * .25f + n * 7, 5) - .49f;
    float chop = fbm2(1.8f * x + 3 * w, 7 * z + 6 * n, 4) - .46f;
    float eps = .073f;
    float wx = (wave(x - eps, z) - wave(x + eps, z)) / (2 * eps);
    float wz = (wave(x, z - eps) - wave(x, z + eps)) / (2 * eps);
    float b = sm(396, 123, dist);
    V3 N = norm(v3(2 * x * K + wx + w * .22f * b, 1, 2 * z * K + wz + (.48f * chop + .29f * w) * b));
    V3 ref = d - N * (2 * dot(N, d));
    float fres = .065f + .84f * powf(1 - sat(-dot(N, d)), 4);
    float sky = bell((ref.x - .22f) * 6.7f);
    float cloud = fbm2(.025f * x + n * .46f, .055f * z + n * .7f, 5);
    V3 c = ink * (2 + n) + dusk * ((.004f + .045f * sq(cloud)) * (1 + w * 1.79f));
    c += fres * (violet * (.68f * sky + .085f) * bell((ref.y - .15f) * 5.f) +
                 BRIGHT_MAGENTA * (.032f + 2.92f * sky * bell((ref.y - .145f) * 24)));
    Hit h;
    if (ref.y > -.04f && dist < 290 && trace_prims(p + N * .015f, ref, .03f, 68, &h, false)) {
        float fx = expf(-h.t * .037f) * sm(68, 40, h.t) * sm(290, 235, dist) * sm(-.04f, .06f, ref.y);
        // A rough water surface spreads the reflections of the very
        // small droplets. Integrate the broad lobe below, retaining the glints.
        if (h.id >= firstSpray)
            c += prims[h.id].emis * (.065f * fx);
        else
            c = mix(c, solid(h, p + N * .015f, ref, true) * (.34f + fres), fx * .87f);
    }
    float u = ref.x + d.x * .05f;
    float lit = spike((u - .239f) * 52) * spike((ref.y - .121f) * 21);
    c += BRIGHT_BLUE * (fres * 7.7f * lit);
    // Broken reflections of the shallow luminous wall, including the
    // green scatter just ahead of it and the blue echoes behind it.
    float ripple = sq(sat(.48f + 1.55f * w + 1.3f * chop));
    c += mint * (.32f * spike((r - 66) / 5) * ripple);
    c += mint * (.057f * bell((r - 68 + w * 4) / 3) * sm(.14f, .48f, n));
    c += emerald * (.083f * spike((r - 63) / 12) * cloud);
    c += signals(p, chop, sat(wz * -.65f + 2 * chop + .23f), n);
    c += emerald * (spike(r * .145f) * (.14f + .12f * w) + 1.02f * spike((r - 13 + w) * 4) +
                    .45f * spike((r - 13.94f + w) * 6) + .27f * spike((r - 18 + chop) * 7) +
                    .066f * spike((r - 21 + 2 * w) * 2));
    return c;
}
static V3 radiance(V3 d) {
    float l;
    float t = oceanHit(d, l);
    Hit h;
    bool geo = trace_prims(cam.pos, d, 0.01f, fminf(615, t), &h, false);
    if (!geo && l >= 0)
        return air(heavens(d, l), d, t, l) + scatter(d, t);
    // Glowing streaks are suspended light. Keep the surf visible through them.
    V3 plume{};
    if (geo && h.id >= firstSpray) {
        plume = prims[h.id].emis;
        geo = false;
    }
    if (geo)
        t = h.t;
    V3 p = cam.pos + d * t;
    V3 c = geo ? solid(h, cam.pos, d, false) : water(p, d, t);
    c += plume;
    float mist = fbm2(.032f * p.x, .068f * p.z, 4);
    float sun = bell((d.x / d.z - .23f) * 4.4f);
    float tauD = sq(fmaxf(0, t - 90) * .0051f) * (.34f + mist);
    V3 hazy = dusk * (.083f + .18f * sun) + violet * (.15f + .26f * sun) * mist;
    c = mix(c, hazy, 1 - expf(-tauD));
    c += BLUE * (bell(l * 440) * (.16f + 1.35f * sun) * sm(300, 450, t));
    if (t < 300) {
        float r = sqrlen(p.x, p.z);
        float h = p.y - sea(p.x, p.z);
        c += emerald * (.059f * spike((r - 64) * .15f) * sm(8, 1, h));
        c += mint * (.135f * bell((r - 7) * .18f) * sm(9, 1, h));
        c += aqua * (.072f * spike((sqrlen(p.x - 44, p.z + 27) - 6) * .34f) * sm(6, 1, h));
        float fog = sm(.5f, .73f, mist) * sm(9, 1, h) * sm(300, 260, t);
        c += dusk * (.052f * fog);
        c += mint * (fog * .081f * bell((r - 14) * .065f));
    }
    return air(c, d, t, l) + scatter(d, t);
}
#include "ping_islands.h"
