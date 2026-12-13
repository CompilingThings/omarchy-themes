// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "common.h"

namespace dusk {
// Sunset projected onto a thin aerosol layer. The ribbons are gaps in
// the emitter, so that they also appear in indirect light and reflections.
struct Evening {
    float sx, sy, r, base;
    bool coastal;

    V emission(float x, float y) const {
        float u = (x - sx) / r, v = (y - sy) / r;
        if (u * u + v * v > 1) return {};
        float h = .385f - v;
        if (h > 0) {
            float a = 7.8f * h - .96f * h * h;
            if (fract(a) < .055f + .48f * (h / 1.38f)) return {};
        }
        float limb = sqrtf(fmaxf(.0f, 1 - u * u - v * v));
        V c = mix(RED, YELLOW, sm(-.8f, .07f, v));
        c = mix(c, FOREGROUND, sm(.026f, 1.106f, v));
        return c * ((.86f + .14f * limb) * mix(.98f, 2.33f, sm(-1, .94f, v)));
    }

    V air(float x, float y) const {
        float a = fmaxf(0, y - base);
        float t = fmaxf(0, (y - base) / (sy + r - base)), u = fabsf(x - sx);
        float d = sqrtf(sq(u) + sq(y - sy)), b = fmaxf(0, d - r);
        float forward = expf(-sq(u * .92f));
        V zenith = DARK_BACKGROUND * .81f;
        V sky = mix(zenith, SELECTION * (coastal ? 1.66f : 1.31f), expf(-sq((a - .214f) * 4.7f)));
        V veil = mix(RED, YELLOW, forward) * (.22f + .43f * forward);
        sky = mix(sky, veil, expf(-sq(t * (coastal ? 1.66f : 1.98f))));
        // Separate the sunset aureole from the luminous disk.
        V halo = mix(RED, ORANGE, sm(.38f, 1.25f, t));
        if (!coastal) sky *= .65f;
        sky += halo * (coastal ? 1.f : .69f) *
               (.21f * expf(-b * 6) + .148f * expf(-b * 24) + .16f * expf(-b * 99));
        return sky;
    }
};

// Wind-sheared banks, built as individual cloud lenses with bright lower
// edges. Work in a curved sky so that the wind direction changes in perspective.
struct Cloud {
    float x, y, w, h, opacity;
};
inline V cloudBank(V c, float x, float y, const Evening &sky, const Cloud *bank, int count) {
    for (int i = 0; i < count; i++) {
        const Cloud &a = bank[i];
        float u = (x - a.x) / a.w;
        float v = (y - a.y - a.y * .047f * sq(x) + .002f * x) / a.h;
        if (fabsf(u) > 1.18f || fabsf(v) > 1.76f) continue;
        float px = x * 48 - 187 * i, py = y * 107 + i;
        float wind = n2(px * .19f, py * .26f);
        py += .52f * wind;
        float detail = .49f * n2(px * .54f, py) + .28f * n2(px * 1.21f, py * 2.3f) +
                       .15f * n2(px * 2.8f, py * 5.03f) + .08f * n2(px * 6.36f, py * 9.8f);
        float layer = v + .78f * (wind - .48f) + .8f * (detail - .5f);
        float mass = (1 - sq(u)) * (.08f + detail * .89f) + .36f * (detail - .55f);
        float density = mass - fabsf(layer) * (layer > 0 ? .94f : 1.84f);
        if (density < -.23f) continue;
        float rim = expf(-sq((density - .018f) * 5.88f));
        if (sky.coastal) rim = .57f * expf(-sq((density - .057f) * 4.3f));
        float back = expf(-1.6f * fabsf(x - sky.sx));
        V sc = ORANGE * ((.4f + .85f * back) * (.27f + .79f * rim) * sm(.29f, -.12f, layer));
        float inner = sm(-.15f, .35f, density);
        V shade = mix(c * .84f, BACKGROUND * .72f + RED * (.045f + .16f * back), inner);
        c = mix(c, sc + shade, sm(-.23f, .06f, density) * a.opacity);
    }
    return c;
}
} // namespace dusk
