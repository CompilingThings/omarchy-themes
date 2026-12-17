// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "nocturne.h"

namespace night {
// A membrane swept between two curves. Longitudinal fibres crowd together
// where the skin turns away from us. Individual nerves carry bright pulses
// along the slower flow of fine strands.
struct Veil {
    Path near, far;
    V3 light, dark;
    float bow = 0;
    P operator()(float u, float v) const {
        P a = near(u), b = far(u), n = b - a;
        return mix(a, b, v) + pt(n.y, -n.x) * (4 * v * (1 - v) * bow);
    }
};
static float fold(float a) { return .5f - .5f * cosf(a * PI); }
static void weave(const Veil &f, int count, int steps, float gain, int seed, float weight = 1) {
    Rng r{(unsigned)seed};
    for (int i = 0; i < count; i++) {
        float v = (i + r.f()) / count;
        float phase = r.f() * 6.28f, w = r.f(), amp = r.f(), shift = r.f() * 60;
        float depth = fold(v), edge = powf(fabsf(2 * depth - 1), 4);
        float line = sq(r.f());
        V3 col = mix(f.light, f.dark, sat(.12f + .85f * depth + .33f * dust(r)));
        float strength = (.04f + .61f * sq(line)) * (.48f + .6f * edge);
        float radius = (.05f + .09f * r.f()) * weight;
        float start = r.f() * .16f, end = 1 - r.f() * .08f;
        if (r.f() < .34f) {
            float u = r.f();
            start = std::max(0.f, u - .21f);
            end = std::min(1.f, u + .21f);
            strength *= 1.7f;
        }
        auto path = [&](float t) {
            float curl = .04f * sinf(t * 7 + v * 12) + .022f * sinf(t * 21 + v * 8);
            float jitter = .033f * w * sinf(t * 12 + phase) + .02f * (n2(t * 17, shift) - .5f);
            return f(t, fold(v + sin(v * PI) * (jitter + curl)));
        };
        P prev = path(start);
        for (int j = 1; j <= steps; j++) {
            float u = float(j) / steps, t = mixf(start, end, u);
            P q = path(t);
            float intensity = gain * (.2f + 1.4f * n2(t * 9, shift)) * sm(0, .18f, u) * sm(1, .88f, u);
            if (i % 9 == 0)
                intensity *= .14f + sm(.45f, .65f, n2(t * 45, shift)) * 1.9f;
            silk(prev, q, radius, col * (intensity * strength));
            if (r.f() < .066f * amp + .006f) {
                float z = r.f(), a = (.062f + .213f * sq(z)) * weight;
                P pos = q + pt(dust(r), dust(r)) * sq(r.f()) * 1.8f;
                V3 c = col * ((.7f + sq(z) * 4) * intensity);
                if (z > .97f && r.f() > .72f)
                    gem(pos, a * 1.6f, c, 1);
                else
                    dotlight(pos, a, c);
            }
            prev = q;
        }
    }
}
// Correlated bundles of luminous silk in the slipstream.
static void plume(const Veil &f, int count, float strength, int seed, float scatter = 1) {
    Rng r{(unsigned)seed};
    for (int i = 0; i < count; i++) {
        float b = r.f(), freq = 6 + 11 * r.f(), phase = r.f() * 6.28f, weight = r.f();
        V3 col = mix(f.light, f.dark, r.f()) * (strength * (.035f + .39f * sq(weight)));
        float r0 = r.f() * .1f + .05f;
        P prev = f(0, b);
        for (int j = 1; j <= 310; j++) {
            float t = j / 310.f;
            float a = b + .08f * sinf(phase + freq * t) + .055f * n2(i, t * 13);
            P p = f(t, a);
            float k = sm(0, .23f, t) * sm(1, .75f, t) * (.08f + 1.2f * n2(i + 5, t * 7));
            silk(prev, p, r0, col * k);
            if (r.f() < .072f) {
                float v = r.f();
                P q = p + pt(dust(r), dust(r)) * ((2 + sq(r.f()) * 22) * scatter);
                V3 c = col * (k * 27 * v);
                if (r.f() > .976f)
                    gem(q, .35f, c, 1.4f);
                else
                    dotlight(q, .063f + .22f * sq(v), c);
            }
            prev = p;
        }
    }
}
// Along the flanks the strands form sparkling lanes. Alternating lengths
// and small sidesteps reveal the signals travelling through the animal.
static void signals(const Veil &shell) {
    Rng r{3042};
    for (int lane = 0; lane < 10; lane++) {
        float v0 = .065f * lane + .046f;
        auto line = [&](float t) {
            float v = v0 + .081f * sinf(t * 17 + v0 * 5) + .076f * sinf(8 * t - 2 + v0 * 2);
            v += .032f * gauss((t - .24f) / .06f);
            return shell(t, fold(v));
        };
        V3 c = mix(BYEL, RED, lane / 12.f);
        int n = 53 + int(9 * r.f());
        float offset = .022f * r.f();
        for (int j = 0; j < n; j++) {
            float u = (j + r.f() * .43f) / n, t = .043f + u * .73f + offset;
            float k = sm(0, .26f, u) * sm(1, .78f, u) * (.26f + .95f * sq(r.f()));
            if (lane > 4)
                k *= sm(.62f, .505f, t);
            if (k < .03f)
                continue;
            float size = powf(r.f(), 3);
            float dist = (lane % 4 == 2 ? .0055f : .0021f) * r.f();
            float rad = .2f + .36f * size + .14f * k;
            silk(line(t), line(t + dist), rad, c * (5.1f * k));
            if (size > .58f) {
                gem(line(t), rad, c * (6.7f * k), 1.45f);
                for (int z = 0; z < 8; z++)
                    dotlight(line(t) + pt(dust(r), dust(r)) * 2, .1f + .12f * r.f(), c * (k * 4));
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        float l = .16f * i;
        auto line = [&](float u) {
            float t = .013f + .69f * u;
            float v = .32f + l + .079f * sinf(8 * t + .9f * i) + .062f * sinf(16 * t + i * .21f);
            return shell(t, fold(v));
        };
        V3 c = mix(BYEL, RED, float(i) / 3);
        stroke(line, c, .25f, 550, 1.93f);
        stroke(line, c, 1.84f, 285, .052f);
    }
}
static void streamers() {
    // A wake of discrete sparks trailing back from the dorsal.
    Veil g = {{{-41, 157}, {99, 208}, {218, 201}, {330, 114}, {455, 92}},
              {{-13, 247}, {133, 242}, {235, 181}, {301, 120}, {458, 94}},
              RED,
              ORANGE};
    plume(g, 80, 1.06f, 328, .74f);
    Veil h = {{{163, 64}, {245, 84}, {306, 64}, {373, 62}, {477, 98}, {558, 115}},
              {{148, 142}, {231, 94}, {291, 58}, {389, 104}, {478, 99}, {574, 154}},
              gold,
              RED};
    plume(h, 73, .74f, 528, 1.34f);
    const Path upper = {{298, 117}, {317, 111}, {322, 98}, {320, 79}, {352, 89}, {376, 95}, {399, 91}};
    stroke(upper, gold, .32f, 234, 2.17f);
    stroke(upper, ORANGE, 2.15f, 234, .109f);
}
} // namespace night
