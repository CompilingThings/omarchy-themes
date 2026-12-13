// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include <png.h>
#include "common.h"
#include SCENE_FILE

namespace film {
struct Frame {
    int w, h;
    std::vector<V> pixels;
    Frame(int w, int h) : w(w), h(h), pixels(w * h) {}
    V &at(int i, int j) { return pixels[j * w + i]; }
    V get(int i, int j) { return at(std::clamp(i, 0, w - 1), std::clamp(j, 0, h - 1)); }
    V sample(float x, float y) {
        int i = floorf(x), j = floorf(y);
        return mix(mix(get(i, j), get(i + 1, j), x - i), mix(get(i, j + 1), get(i + 1, j + 1), x - i),
                   y - j);
    }
};

// Diffraction around very bright structures. Downsample through a binomial
// filter pyramid and integrate a weighted set of lobes, in scene linear RGB.
void flare(Frame &base) {
    Frame a = base;
#pragma omp parallel for
    for (auto &c : a.pixels) {
        float peak = fmaxf(c.x, fmaxf(c.y, c.z));
        c *= sm(.035f, .8f, peak) * fminf(1, 5 / (peak + .001f));
    }
    for (int l = 1; l <= 7; l++) {
        int scale = 1 << l;
        if (scale > height * .068f) break;
        Frame b((a.w + 1) / 2, (a.h + 1) / 2);
#pragma omp parallel for
        for (int j = 0; j < b.h; j++)
            for (int i = 0; i < b.w; i++) {
                V s;
                for (int k = -1; k < 3; k++) {
                    int r = 2 * j + k;
                    s += (a.get(2 * i - 1, r) + 3 * (a.get(2 * i, r) + a.get(2 * i + 1, r)) +
                          a.get(2 * i + 2, r)) *
                         (k == 0 || k == 1 ? 3.f : 1.f);
                }
                b.at(i, j) = s / 64;
            }
        float weight = .019f + .007f * sm(.001f, .01f, scale * pixel);
#pragma omp parallel for
        for (int j = 0; j < height; j++)
            for (int i = 0; i < width; i++)
                base.at(i, j) += b.sample((i + .5f) / scale - .5f, (j + .5f) / scale - .5f) * weight;
        a = std::move(b);
    }
}

float display(float v) {
    v = fmaxf(0, v);
    if (v > .55f) v = 1 - .45f / (1 + (v - .55f) / .45f);
    float encoded = v <= .0031308f ? 12.92f * v : 1.055f * powf(v, 1 / 2.4f) - .055f;
    return encoded * 255;
}

bool save(Frame &f, const char *path) {
    FILE *out = fopen(path, "wb");
    if (!out) return false;
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png_create_info_struct(png);
    std::vector<unsigned char> row(width * 3);
    std::vector<V> carry(width + 2), next(width + 2);
    if (setjmp(png_jmpbuf(png))) return false;
    png_init_io(png, out);
    png_set_IHDR(png, info, width, height, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
    png_set_sRGB(png, info, PNG_sRGB_INTENT_PERCEPTUAL);
    png_set_compression_level(png, 7);
    png_write_info(png, info);
    for (int j = 0; j < height; j++) {
        // Diffuse only the remainder of 8-bit rounding. Alternating the
        // scan direction preserves faint sky gradients without adding grain.
        int step = (j & 1) ? -1 : 1;
        for (int i = step == 1 ? 0 : width - 1; i >= 0 && i < width; i += step) {
            float r2 = sq(2 * (i + .5f) / width - 1) + sq(2 * (j + .5f) / height - 1);
            V c = f.at(i, j) * (1 - .118f * r2);
            float peak = fmaxf(c.x, fmaxf(c.y, c.z));
            if (peak > .055f && j * pixel < .095f) {
                float roll = .055f + .11f * (1 - expf(-9.09f * (peak - .055f)));
                c *= mix(1, roll / peak, sm(.095f, .017f, j * pixel));
            }
            for (int k = 0; k < 3; k++) {
                float value = std::clamp(display(c[k]) + carry[i + 1][k], 0.f, 255.f);
                uint8_t code = uint8_t(value + .5f);
                row[i * 3 + k] = code;
                float e = (value - code) / 16;
                carry[i + 1 + step][k] += 7 * e;
                next[i + 1 - step][k] += 3 * e;
                next[i + 1][k] += 5 * e;
                next[i + 1 + step][k] += e;
            }
        }
        png_write_row(png, row.data());
        carry.swap(next);
        std::fill(next.begin(), next.end(), V());
    }
    png_write_end(png, info);
    png_destroy_write_struct(&png, &info);
    return fclose(out) == 0;
}

V expose(int i, int j) {
    V sum;
    for (int s = 0; s < samples; s++) {
        sampleIndex = s;
        constexpr int p4[] = {1, 3, 0, 2}, p8[] = {3, 6, 1, 4, 7, 2, 5, 0};
        int t = samples == 4 ? p4[s] : samples == 8 ? p8[s] : (13 * s + samples / 2) % samples;
        float x = (i - width / 2.f + (s + .5f) / samples) * pixel;
        float y = (height / 2.f - j - (t + .5f) / samples) * pixel;
        V c = scene(x, y);
        sum += V(fmaxf(0, c.x), fmaxf(0, c.y), fmaxf(0, c.z));
    }
    return sum / float(samples);
}
} // namespace film

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    width = atoi(argv[2]);
    height = width * 9 / 16;
    samples = atoi(argv[3]);
    if (width < 32 || width > 3840 || width % 16 || samples < 1 || samples > 256 ||
        (samples & (samples - 1)))
        return 2;
    pixel = 1.f / height;
    double start = omp_get_wtime();
    fprintf(stderr, "%s  %d x %d · %d spp\n", argv[1], width, height, samples);
    film::Frame f(width, height);
    setup();
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < height; j++)
        for (int i = 0; i < width; i++)
            f.at(i, j) = film::expose(i, j);
    film::flare(f);
    if (!film::save(f, argv[1])) {
        perror(argv[1]);
        return 1;
    }
    fprintf(stderr, "Rendered %s in %.2f seconds\n", argv[1], omp_get_wtime() - start);
}
