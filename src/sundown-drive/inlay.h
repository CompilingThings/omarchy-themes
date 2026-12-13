// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "range.h"

namespace valley {
// A depth discontinuity marks the lip of a ridge. Connect the exposed
// lips instead of tracing all the triangles in the underlying rock.
struct Crests {
    std::vector<float> ink;
    int nx, ny;
    float scale;
    static constexpr float left = -.93f, base = -.36f;
    void build(const ranges::Range &field, bool reflected) {
        scale = height * 1.83f;
        nx = int(scale * 1.86f);
        ny = int(scale * 1.19f);
        ink.resize(size_t(nx) * ny);
        const auto &profiles = reflected ? field.mirror : field.direct;
        const float camera = reflected ? -field.eye : field.eye;
        const float step = expf(field.dt);
        for (int i = 0; i < field.nx; i++) {
            auto &rows = profiles[i].rows;
            const float slope = .095f * fabsf(field.xAt(i) - field.xsun);
            for (size_t k = 0; k < rows.size(); k++) {
                auto &a = rows[k];
                float gap = k + 1 < rows.size() ? 1 - rows[k + 1].invDepth / a.invDepth : 1.f;
                // Follow the intersections of the exposed spurs with
                // a handful of gently dipping planes. Do not bridge
                // the hidden stretches between overlapping crags.
                float altitude = a.top + camera * a.invDepth;
                float weight =
                    sm(.048f, .28f, gap) * sm(.003f, .027f, a.invDepth) * sm(.003f, .111f, altitude);
                bool high = weight > .1f;
                float y = a.top;
                if (!high) {
                    // The lower endpoint of this facet is one depth step nearer.
                    // Intersect in perspective, then clip against nearer ridges.
                    float level = floorf(.44f + (altitude + slope) / (1.57f * a.invDepth));
                    float target = ((level - .44f) * 1.57f - camera) * a.invDepth;
                    float hi = a.top + slope - target;
                    float lo = a.bottom + slope - target * step;
                    if (lo < 0 && hi >= 0) {
                        float crossing = mix(a.bottom, a.top, -lo / (hi - lo));
                        if (!k || crossing >= rows[k - 1].top) {
                            y = crossing;
                            weight = .157f * sm(.002f, .047f, a.invDepth) * sm(.003f, .055f, altitude);
                        }
                    }
                }
                if (weight < .002f) continue;
                float cx = (field.xAt(i) - left) * scale, cy = (y - base) * scale;
                float width = (high ? .00053f : .00033f) * scale;
                float r2 = width * width + .19f;
                float grade = .43f + .61f * sm(.11f, .38f, a.top) + .34f * sm(.014f, .081f, a.invDepth);
                float energy = grade * weight * width / sqrtf(r2);
                int span = int(4.4f * sqrtf(r2) + 1);
                for (int b = std::max(0, int(cy) - span); b <= std::min(int(cy) + span, ny - 1); b++) {
                    for (int a = std::max(0, int(cx) - span); a <= std::min(int(cx) + span, nx - 1); a++) {
                        float q = (sq(a - cx) + sq(b - cy)) / r2;
                        float f = energy * (expf(-q) + .182f * expf(-.165f * q));
                        auto &value = ink[b * nx + a];
                        value = fmaxf(value, f);
                    }
                }
            }
        }
    }
    V glow(float x, float y) const {
        float u = (x - left) * scale, v = (y - base) * scale;
        int i = int(u), j = int(v);
        if (i < 0 || i >= nx - 1 || j < 0 || j >= ny - 1) return {};
        const float *a = &ink[j * nx + i];
        float value = mix(mix(a[0], a[1], u - i), mix(a[nx], a[nx + 1], u - i), v - j);
        return (GREEN * 1.25f + CYAN * .806f) * value;
    }
};

// A virtual view from below the glass. Integrate the anisotropic
// specular lobe by convolving on the plane of ray slopes. Three passes
// approximate a Gaussian; sliding windows keep the wide lobe affordable.
struct Reflection {
    int w, h;
    float scale;
    static constexpr float left = -.925f;
    std::vector<V> tight, broad;

    void soften(std::vector<V> &image, std::vector<V> &work, float x, float y) const {
        int rx = std::max(1, int(x * scale)), ry = std::max(1, int(y * scale));
        for (int pass = 0; pass < 3; pass++) {
#pragma omp parallel for
            for (int j = 0; j < h; j++) {
                V *row = &image[j * w], *out = &work[j * w];
                V s = row[0] * float(rx);
                for (int k = 0; k <= rx; k++)
                    s += row[k];
                for (int i = 0; i < w; i++) {
                    out[i] = s / float(2 * rx + 1);
                    s += row[std::min(i + rx + 1, w - 1)] - row[std::max(i - rx, 0)];
                }
            }
#pragma omp parallel for
            for (int block = 0; block < w; block += 64) {
                int n = std::min(64, w - block);
                V s[64];
                for (int j = -ry; j <= ry; j++) {
                    V *in = &work[std::max(0, j) * w + block];
                    for (int i = 0; i < n; i++)
                        s[i] += in[i];
                }
                for (int j = 0; j < h; j++) {
                    V *out = &image[j * w + block], *below = &work[std::min(h - 1, j + ry + 1) * w + block],
                      *above = &work[std::max(j - ry, 0) * w + block];
                    for (int i = 0; i < n; i++) {
                        out[i] = s[i] / float(2 * ry + 1);
                        s[i] += below[i] - above[i];
                    }
                }
            }
        }
    }
    template <class Eval> void build(Eval fn) {
        scale = height * 1.12f;
        w = int(1.85f * scale);
        h = int(.79f * scale);
        tight.resize(w * h);
#pragma omp parallel for schedule(dynamic, 4)
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++)
                tight[j * w + i] = fn(left + i / scale, j / scale);
        broad = tight;
        std::vector<V> work(w * h);
        soften(tight, work, .0015f, .0021f);
        soften(broad, work, .045f, .096f);
    }
    V fetch(float x, float a, float roughness) const {
        float u = (x - left) * scale, v = a * scale;
        int i = std::clamp(int(u), 0, w - 2), j = std::clamp(int(v), 0, h - 2);
        auto sample = [&](const V *row) {
            return mix(mix(row[0], row[1], u - i), mix(row[w], row[w + 1], u - i), v - j);
        };
        return mix(sample(&tight[j * w + i]), sample(&broad[j * w + i]), roughness);
    }
};

// Integrate a periodic pulse over a finite footprint. This works even
// where hundreds of lines fit into one pixel at the vanishing point.
inline float coverage(float t, float halfWidth, float footprint) {
    if (footprint > 8) return 2 * halfWidth;
    t = fract(t + .5f) - .5f;
    auto area = [&](float s) {
        float n = floorf(s + .5f);
        return 2 * halfWidth * n + std::clamp(s - n + halfWidth, 0.f, 2 * halfWidth);
    };
    float r = fmaxf(.0001f, footprint);
    return (area(t + r) - area(t - r)) / (2 * r);
}

// Scattered light in the glass. Widen the lobe by the pixel variance
// and approach its mean once the pitch falls below the sampling limit.
inline float spill(float t, float sigma, float footprint) {
    float mean = 1.772454f * sigma;
    if (footprint >= .46f) return mean;
    float d = fract(t + .5f) - .5f;
    float variance = sq(sigma) + .66667f * sq(footprint);
    float lobe = expf(-sq(d) / variance) * sigma / sqrtf(variance);
    return mix(lobe, mean, sm(.16f, .46f, footprint));
}
} // namespace valley
