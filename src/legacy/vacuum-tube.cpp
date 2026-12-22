// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// The conservatory.
#define SCENE_SKY "glass_sky.h"
#define THIN_GLASS
#include "forest.h"

enum { GLAZING = 20, BRONZE, SCALES, BLADE };
static const V3 COPPER = MAGENTA * v3(.94f, .85f, .62f);
static const V3 AQUA = GREEN * v3(.66f, 3.85f, 6.42f);

static V3 sky(V3 d) {
    return NIGHT * (.6f + 1.6f * sat(d.y));
}

// Two scales of beads and long narrow channels where droplets have merged.
static V3 rainlight(V3 p, V3 d, V3 n) {
    float x = p.x, y = p.y;
    float u = x - y * .035f + .016f * n2(x * 14, y * 2.3f);
    float v = y + .14f * n2(x * 2, y);
    float bead = 0, twinkle = 0, track = 0;
    for (int k = 0; k < 2; k++) {
        float a = u * (k ? 9.4f : 4.2f), b = v * (k ? 6.4f : 2.33f);
        int ix = floorf(a), iy = floorf(b);
        float radius = .039f + sq(h2(ix, iy)) * .192f;
        float dx = (fr(a) - .26f - .48f * h2(ix + 12, iy)) / radius;
        float dy = (fr(b) - .21f - .38f * h2(ix, iy + 16)) / radius;
        float r = sq(dx) + sq(dy);
        bead += sm(1, .66f, r);
        twinkle += sm(.27f, .02f, sq(dx + .23f) + sq(dy - .5f)) +
                   .33f * sm(.39f, 0, fabsf(r - .83f)) * sm(-.33f, -.95f, dy);
        float f = a * .65f + .035f * n2(14 * u, y * 5);
        float w = h2(floorf(f), k + 16);
        float edge = (fr(f) - .19f - .62f * w) * 32;
        track += sm(1.6f, .1f, fabsf(edge)) * sm(.41f, .85f, n2(floorf(f), y * .77f + w * 95));
    }
    float streak = sq(n2(x * 172 - y * 19, y * 2.14f));
    float misting = fbm2(x * 3.1f, y * .81f, 4);
    float grove = sm(.32, .64, fbm2(u * .62f, v * .34f, 4) + .21f * sm(9, 3, y));
    float moon = expf(-sq((x + 3.8f) / 4.5f) - sq((y - 10) / 3));
    float sky = .22f + 2.37f * moon + 5.35f * expf(-sq((x + 3.8f) / 1.5f) - sq((y - 10) / 1.18f));
    float l = .28f + .94f * misting + .39f * streak + 2.27f * track - .44f * sat(bead) + 2.85f * twinkle;
    V3 c = NIGHT * (sky * l * (1.17f - .81f * grove));
    c += AQUA * (twinkle * (.02f + .12f * moon));
    return c * (.56f + .56f * fabsf(dot(n, d)));
}

static void surface(const Prim &pr, const Hit &h, V3 p, V3 d, float dist, Surf &s) {
    if (pr.mat == GLAZING) {
        s.emis = rainlight(p, d, h.n);
        return;
    }
    if (pr.mat == BRONZE) {
        float age = fbm3(p * v3(3.5f, 2.6f, 3.5f), 4);
        float grain = n3(p * v3(21, 137, 21));
        float patina = sm(.48f, .7f, .78f * age + .24f * grain);
        s.alb = mix(s.alb, GREEN * .68f, patina) * (.47f + .61f * age + .44f * grain);
        // The central stack is heated from all sides. Resolve the soft
        // light on its closely spaced fins as a continuous radial field.
        if (pr.type == CYL) {
            for (const auto &valve : valves) {
                V3 q = (p - valve.socket) / valve.r;
                float radius2 = sq(q.x) + sq(q.z);
                float heat = sm(.104f, .063f, radius2) * expf(-sq((q.y - 1.43f) / .63f));
                if (heat > .001f) {
                    float rim = .54f + .46f * sq(dot(h.n, d));
                    s.emis += s.alb * EMBER * (heat * rim * valve.power * 4.3f);
                    s.alb *= 1 - .93f * heat;
                    s.refl *= 1 - heat;
                }
            }
        }
        // Let the broad reflections carry the colour of the nearby lamps.
        s.rough = .52f + .24f * s.rough + .24f * patina;
        V3 rr = d - s.n * (2 * dot(d, s.n));
        float shine = .26f * sm(.28f, .03f, fabsf(rr.x - .57f)) + .69f * sm(.065f, .011f, fabsf(rr.z - .17f));
        float fire = .18f * sm(.24f, .03f, fabsf(rr.z + .64f)) + .39f * sm(.053f, .012f, fabsf(rr.x + .46f));
        s.emis += (AQUA * shine + EMBER * fire) * ((.53f + .38f * grain) * (1 - .69f * patina));
        s.n = norm(s.n + v3(n3(p * 65), grain, n3(p * 114)) * .021f - v3(.0105f, .0105f, .0105f));
        return;
    }
    if (pr.mat == SCALES) {
        if (pr.type != PATCH) return;
        float u = h.lp.x, v = h.lp.y;
        bool hind = h.lp.z > .5f;
        float dust = n3(p * 176);
        float plume = .41f + .59f * sq(cosf(73 * v + 6 * u));
        float rib = sm(.65f, .96f, cosf(35 * v + 7 * sq(u) + 1.2f * sinf(8 * v)));
        float border = sm(.86f, .947f, u + .035f * sinf(v * 34) + .018f * dust);
        float a = (u - (hind ? .57f : .64f)) / (hind ? .18f : .13f);
        float b = (v - (hind ? .46f : .6f)) / .163f;
        float eye = sqrtf(sq(a) + sq(b));
        float pupil = sm(1.03f, .94f, eye) * sm(.28f, .51f, eye);
        float gold = sm(.14f, .022f, fabsf(eye - 1.07f)) + .81f * sm(.046f, .013f, fabsf(u - .81f));
        float fold = .76f + .16f * dust + .13f * plume - .19f * rib;
        s.emis = s.emis * ((.42f + .67f * u) * fold);
        s.emis = mix(s.emis, EMBER * .36f, border * .85f);
        s.emis += SUN * (gold * 1.08f + .86f * sm(.061f, .005f, 1 - v));
        s.emis = mix(s.emis, JADE * .09f, pupil);
        s.alb *= fold * (1 - border * .62f) * (1 - pupil * .94f);
        return;
    }
    if (pr.mat == BLADE) {
        float u = h.lp.x, v = h.lp.y;
        float vein = sm(.056f, .002f, fabsf(u));
        float lines = cosf(59 * v - 7 * fabsf(u) - 3 * u * u);
        float bands = sq(lines) * (.47f + .24f * lines);
        float age = fbm3(p * 8, 4);
        s.alb *= .48f + .64f * age + .84f * vein + .35f * bands;
        s.n = norm(h.n + pr.U * (.17f * lines + .15f * (age - .5f)));
        float light = expf(-sq((p.x - .2f) / 3.17f) - sq((p.z - 8.1f) / 4.1f));
        float toward = fabsf(dot(s.n, toSun));
        s.emis = s.alb * (.054f + .08f * vein + .83f * light * toward);
        float thread = sm(.91f, .99f, fabsf(u));
        float ribs = sq(sat(.5f + .5f * sinf(65 * v - 8 * fabsf(u) - 4.1f * u * u)));
        s.alb *= .37f + .23f * ribs + .83f * age;
        s.n = norm(s.n + pr.U * (ribs * .18f));
        s.emis += s.alb * (.24f + light * .85f) * thread;
        return;
    }
    common_surface(pr, h, p, d, dist, s);
    if (pr.mat == ENAMEL && s.rough > .15f) {
        s.refl = .002f;
        s.rough = .69f;
    }
    if (pr.mat == LEAF) {
        s.emis += s.alb * (.037f + .23f * sq(1 - fabsf(dot(h.n, d))));
        s.refl = .028f;
        s.rough = .67f;
    }
}
static void ground_surf(V3 p, float, Surf &s) {
    s.alb = DARK * (.14f + fbm2(p.x * 5, p.z * 5, 3));
    s.refl = .14f;
    s.rough = .32f;
}

// Intersect a thin blown envelope independently of the opaque electrodes.
// Front and rear wall reflections and rim absorption each share the same
// underlying direct ray through the tube.
static void thin_glass(V3 o, V3 d, float dist, V3 &col, Aux &ax, Rng &rng) {
    float flat = 1 - sq(d.y);
    for (const Valve &v : valves) {
        V3 q = (o - v.socket) / v.r;
        float b = q.x * d.x + q.z * d.z, c = sq(q.x) + sq(q.z) - 1;
        float disc = b * b - flat * c;
        if (disc <= 0) continue;
        float a = sqrtf(disc);
        for (float side : {1.f, -1.f}) {
            float t = (-b + side * a) / flat;
            if (t < .001f) continue;
            V3 z = q + d * t, n = {z.x, 0, z.z};
            constexpr float shoulder = 2.61f, dome = .743f;
            if (z.y < 0) continue;
            if (z.y >= shoulder) {
                V3 m = q;
                m.y = (m.y - shoulder) / dome;
                V3 ray = d;
                ray.y /= dome;
                float k = dot(m, ray), l = dot(ray, ray);
                float delta = sq(k) - l * (dot(m, m) - 1);
                if (delta <= 0) continue;
                t = (-k + side * sqrtf(delta)) / l;
                z = q + d * t;
                if (z.y < shoulder) continue;
                n = norm(v3(z.x, (z.y - shoulder) / sq(dome), z.z));
            }
            if (t * v.r >= dist) continue;
            V3 p = v.socket + z * v.r;
            float waviness = fbm3(p * v3(6.3, 1.1, 6.3), 3) - .435f;
            n = norm(n + v3(waviness, n3(p * 3) - .5f, n3(p * 1.8f) - .5f) * .016f);
            float cs = fabsf(dot(n, d));
            V3 rd = d - n * (2 * dot(n, d));
            float fres = .084f + .82f * sq(sq(1 - cs)) * (1 - cs);
            float haze = sm(2.76f, 3.3f, z.y + waviness * .11f) * .44f;
            float rim = sm(.26f, .07f, cs);
            float alpha = (fres + haze * (1 - fres)) * (side > 0 ? .67f : 1.f);
            float reflectedDistance;
            g_d0 = t * v.r;
            V3 rc = shade(p, rd, rng, 1, reflectedDistance);
            rc = simple_fog(rc, p, rd, reflectedDistance);
            // Soft reflections of tall overhead lights. The glass has
            // dark silvering on its crown, and a double wall at the rim.
            float strips = sm(.21f, .17f, fabsf(rd.z + .51f)) * sm(-.27f, .05f, rd.y) * sm(.9f, .7f, rd.y);
            strips *= .3f + .7f * sm(.005f, .03f, fabsf(fr(rd.y * 4) - .56f));
            float line = sm(.066f, .016f, fabsf(rd.z - .37f)) * sm(-.31f, .13f, rd.y);
            float glint = sm(.038f, .012f, fabsf(rd.z + .691f)) * sm(-.41f, .28f, rd.y);
            rc += AQUA * (strips * 1.31f + 7.16f * line) + SUN * (glint * .86f);
            rc += EMBER * (.036f + .56f * rim + 3.04f * sm(.052f, .016f, fabsf(rd.x + .89f)));
            float gloss = .41f + .59f * v.power;
            rc *= gloss;
            float inner = sm(.075f, .014f, fabsf(cs - .394f));
            float occlusion = sm(.42f, .06f, z.y) * .26f + sm(2.35f, 2.78f, z.y) * .27f;
            rc += EMBER * (inner * .79f + sm(.36f, .04f, cs) * 1.62f) * (.24f + 1.54f * occlusion);
            V3 trans = v3(.984f, .996f, .986f) * ((1 - alpha) * (1 - .6f * rim) * (1 - occlusion));
            float lip = sm(.024f, .003f, fabsf(cs - .215f));
            col = col * trans + rc * alpha + NIGHT * (.028f + gloss * (2.35f * lip + 3.12f * rim));
            ax.alb = ax.alb * trans;
        }
    }
}
#include "thermionic.h"
#include "conservatory.h"

static void build_scene() {
    set_camera({0, 3.47, 2.41}, {0, 6.13, 20}, 59);
    cam.right = -cam.right;
    AMB_SKY = GREEN * v3(.42f, .81f, 1.97f);
    AMB_GND = GREEN * v3(.16f, .3f, .65f);
    FOG_AMB = NIGHT * .41f;
    FOG_S = .027f;
    FOG_H = 42;
    T_FAR = 75;
    AO_DIST = 1.72f;
    LIGHT_CUT = .076f;
    DENOISE = 1.38f;
    EXPOSURE = .99f;
    BLOOM = 1.13f;
    VIGN = .64f;
    SHIN_MAX = 147;

    valve({-3.48f, 1.24f, 20.61f}, 1.24f, .37f, 5);
    valve({-13.62f, 1.87f, 16.09f}, 2.36f, .157f, 6);
    valve({-6.97f, 1.19f, 17.82f}, 1.68f, .48f, 4);
    valve({12.81f, 1.86f, 16.83f}, 2.31f, .103f, 4);
    valve({3.13f, 1.79f, 12.1f}, 2.19f, 1, 5);
    greenhouse();
    gardens();
    migration();
}
