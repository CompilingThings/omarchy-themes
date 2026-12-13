// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "common.h"

namespace grove {
// The grove is drawn twice from opposite sides of the water plane.
// Keep the nearest fibre at each subsample, including leaflet depth.
struct PalmView {
    struct Fibre {
        uint16_t depth, light;
    };
    std::vector<Fibre> cells;
    float scale, eye;
    int w, h;
    static constexpr float left = .041f, bottom = -.159f;
    void init(float elevation) {
        scale = 4.f * height;
        eye = elevation;
        w = int(.962f * scale);
        h = int(.799f * scale);
        cells.resize(w * h);
    }
    // Project a tapering stem. Widths are in world units. The sun
    // illuminates the left shoulder of each stem and the thin leaf tips.
    void stem(V from, V to, float r0, float r1, float key) {
        V a((from.x / from.z - left) * scale, ((from.y - eye) / from.z - bottom) * scale, 1 / from.z);
        V b((to.x / to.z - left) * scale, ((to.y - eye) / to.z - bottom) * scale, 1 / to.z);
        V ab = b - a;
        r0 *= scale * a.z;
        r1 *= scale * b.z;
        float r = fmaxf(r0, r1);
        float denom = 1 / (sq(ab.x) + sq(ab.y) + 1e-8f);
        int y0 = std::max(0, int(fminf(a.y, b.y) - r)), y1 = std::min(h - 1, int(fmaxf(a.y, b.y) + r));
        int x0 = std::max(0, int(fminf(a.x, b.x) - r)), x1 = std::min(w - 1, int(fmaxf(a.x, b.x) + r));
        for (int j = y0; j <= y1; j++)
            for (int i = x0; i <= x1; i++) {
                float x = i + .5f - a.x, y = j + .5f - a.y;
                float t = sat((x * ab.x + y * ab.y) * denom), width = mix(r0, r1, t);
                float dx = x - t * ab.x, dy = y - t * ab.y;
                if (dx * dx + dy * dy > width * width) continue;
                float z = 1 / (a.z + t * ab.z);
                Fibre &f = cells[j * w + i];
                if (f.depth == 0 || z * 512 < f.depth) {
                    float side = dx / (width + .001f);
                    float edge = sm(-.73f, -1, side);
                    f.depth = uint16_t(z * 512);
                    f.light = uint16_t(
                        sat(.00088f + key * (.0012f + .0084f * sq(.5f - side * .5f) + .122f * edge)) *
                        65535);
                }
            }
    }
    bool ray(float x, float y, V &result, float &iz) const {
        int i = (x - left) * scale, j = (y - bottom) * scale;
        if (i < 0 || i >= w || j < 0 || j >= h) return false;
        auto f = cells[j * w + i];
        if (!f.depth || f.depth * iz > 512) return false;
        float q = f.light / 65535.f;
        result = DARKER_BACKGROUND * .42f + ORANGE * q + RED * (.0018f * sq(f.depth / 13400.f));
        iz = 512.f / f.depth;
        return true;
    }
};

struct Grove {
    PalmView canopy, reflection;
    void init(float eye) {
        canopy.init(eye);
        reflection.init(-eye);
    }
    void stem(V a, V b, float r0, float r1, float light) {
        canopy.stem(a, b, r0, r1, light);
        reflection.stem(a, b, r0, r1, light);
    }
    void tree(int id, V root, float size, float lean, float curve) {
        auto trunk = [&](float t) {
            return root + size * V(t * lean + curve * t * (1 - t), t, .06f * t * t);
        };
        V crown = trunk(1);
        V prev = root;
        for (int k = 1; k <= 96; k++) {
            float u = k / 96.f;
            float w = size * (.009f + .0059f * sq(1 - u) + .0043f * sm(.93f, 1, u)) *
                      (.925f + .115f * hash(id, k));
            V b = trunk(u);
            stem(prev, b, w * 1.028f, w * .96f, .15f + .39f * hash(k, id));
            prev = b;
        }
        for (int k = 0; k < 9; k++) {
            float a = hash(k + 12, id) * TAU;
            V p = crown + V(.032f * cosf(a), -.039f * hash(k, id + 8), .025f * sinf(a)) * size;
            stem(crown, p, .013f * size, .018f * size, .34f);
        }
        // Changing the pitch with age gives a crown of erect spears,
        // mature arching fronds and spent fronds close to the trunk.
        for (int l = 0; l < 24; l++) {
            int seed = id * 719 + l;
            float age = l / 24.f;
            float a = l * 2.39996f + hash(id) * TAU + .45f * hash(seed, 12);
            float spread = (.17f + .29f * sinf(PI * age)) * (.74f + .28f * hash(seed, 53));
            float lift = .42f - .423f * age + .1f * (hash(seed, 9) - .5f);
            float sag = .197f + .074f * hash(seed, 11);
            V dir(cosf(a), 0, sinf(a)), side(-dir.z, 0, dir.x);
            auto rib = [&](float t) {
                return crown + size * (dir * (spread * t) + V(-.051f * t * t, lift * t - sag * t * t, 0) +
                                       side * (.022f * t * sinf(3 * t + a)));
            };
            V old = crown;
            int count = 38 + int(hash(seed, 15) * 18);
            for (int k = 1; k <= count; k++) {
                float t = k / float(count);
                V p = rib(t);
                stem(old, p, size * (.0049f - .0035f * t), size * (.00475f - .004f * t), .4f);
                old = p;
                if (k < 4) continue;
                for (int s : {1, -1}) {
                    float h = hash(seed + 284 * s, k);
                    if (h < .083f) continue;
                    float span = (.046f + .036f * hash(seed + 307 * s, k)) * sinf(PI * (.11f + .875f * t));
                    V out = side * float(s) * (.69f + .35f * h) + dir * (.43f + .51f * t);
                    float down = .41f + age * .52f + .33f * h;
                    float w = size * (.00164f + .0017f * hash(k + 12 * s, seed)) * (1 - .45f * t);
                    V start = rib(t - .017f * h);
                    V previous = start;
                    float previousWidth = w;
                    float bow = .46f + .44f * hash(k - 93, seed);
                    for (int j = 1; j <= 6; j++) {
                        float q = j / 6.f;
                        V droop(-.216f * q * q, -down * q * (1 - bow * (1 - q)), 0);
                        V point = start + size * span * (out * (q * (1.1f - .26f * q)) + droop);
                        float currentWidth = w * (1 - .98f * powf(q, 1.76f));
                        stem(previous, point, previousWidth, currentWidth, h * (.29f + .35f * q));
                        previous = point;
                        previousWidth = currentWidth;
                    }
                }
            }
        }
    }
};
} // namespace grove
