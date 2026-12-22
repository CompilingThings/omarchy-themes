// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Distant alpine relief and the two cloud banks. All coordinates in the
// atmospheric pass refer to a 960 by 540 film, y measured down from the top.
namespace express {

static float gauss(float a) { return expf(-a * a); }
static const float moonX = 337, moonY = 135, moonR = 39;
static V3 high(float x, float y) {
    float rx = (x - moonX) / moonR, ry = (y - moonY) / moonR, rr = sqrtf(rx * rx + ry * ry);
    V3 moon = mix(BBLU, BCYA, .43f);
    float k = sm(0, 363, y);
    V3 c = mix(BLUE * v3(.004, .01, .05), mix(ice * .18, rose * .28, sm(50, 830, x)), k * k);
    float q = fbm2(x * .004f, y * .007f, 6);
    float rip = fbm2(x * .013f + q * 1.8f, y * .023f - q * 2, 7);
    float f = fbm2(x * .034f + rip * .8f, y * .071f + rip * 1.8f, 5);
    float arm = gauss((y - 65 + .43f * (x - 500) + (q - .5) * 93) / 50);
    float stars = sm(280, 70, y) * sm(0, 50, y);
    c += mix(ice * .16, MAGENTA * .27, sm(430, 780, x)) * (arm * sq(sq((f + rip + .5) * .69f)) * stars);
    c += moon * (.089f * gauss(rr * .31f) + .041f * gauss((rr - 1) * 4));
    if (rr < 1) {
        V3 p = {rx, ry, sqrtf(1 - rr * rr)};
        float maria = fbm3(p * 2.7f, 7) + .38f * (f - .5f) + .05f * (fbm3(p * 47, 4) - .5f);
        float d = dot(p, norm(v3(-.68, .43, -.61)));
        float grain = .91 - .36f * sm(.36f, .58f, maria) + .26f * (f - .5f);
        for (int j = 0; j < 114; j++) {
            V3 u = norm(v3(h2(j, 36) - .5f, h2(j, 52) - .5f, h2(j, 46) * .76f));
            float b = len(p - u) / (.017f + .115f * sq(sq(h2(j, 41))));
            grain += .15f * gauss((b - 1) * 7) - .18f * sm(1, .66, b);
        }
        c = moon * ((.045f + .084f * grain) + grain * (sm(-.03, .16, d) * (.63f + 1.54f * d)));
        c += moon * (.083f * gauss((rr - 1) * 32));
    } else if (stars > 0) {
        for (int l = 0; l < 3; l++) {
            float size = l == 0 ? 28 : l == 1 ? 9 : 2.75;
            float xx = x / size, yy = y / size;
            int i = floorf(xx), j = floorf(yy);
            float seed = h3(i, j, l * 13);
            if (seed < .64f + .115f * l - .13f * arm)
                continue;
            float u = (fr(xx) - .17 - .66 * h3(i, j, l + 51)) * size;
            float v = (fr(yy) - .17 - .66 * h3(i, j, l + 61)) * size;
            float r = (l == 0 ? .33f : l == 1 ? .26f : .12f) * (.54f + .92f * h3(i, j, 16));
            float s = (sq(u) + sq(v)) / sq(r);
            float flux = (l == 0 ? 5 : l == 1 ? 2 : .92) * sq(h3(i, j, 7)) * (1 + .6 * arm);
            float star = expf(-s) + .065f * expf(-.085f * s);
            if (l == 0 && flux > 2.7f)
                star += .37f * (gauss(v / .13f) * gauss(u / 2.72f) + gauss(u / .13f) * gauss(v / 1.62f));
            c += mix(BBLU, ORANGE, h3(i, j, 113) * .7) * (stars * star * flux);
        }
    }
    // Long filaments of high ice catch the moonlight.
    float u = x * .005f, v = (y + x * .10) * .045f;
    float torn = fbm2(u * 1.9f + rip * .66f, v * 1.68f - q * 1.6f, 6);
    float haze = sm(.40, .78, torn) * sm(.3, .73, q + .08f) * sm(40, 156, y);
    return mix(c, moon * (.06f + .26f * gauss(rr * .65f) + .14f * k), haze);
}

// Build a ridge in profile, scan towards the eye, then leave the closest
// visible slope in each pixel. The snow line follows the slope and exposure.
static void alps(Img &plate, float scale, int layer) {
    int w = plate.w;
    float res = std::min(4.f, scale * 1.42f);
    int rows = int(263 * res);
    std::vector<float> altitude(w * rows);
#pragma omp parallel for
    for (int j = 0; j < rows; j++) {
        for (int i = 0; i < w; i++) {
            float x = i / scale;
            float z = j / res - 91;
            float f1 = fbm2(x * .0067f + layer * 2.3f, z * .0083f, 5);
            float f2 = fbm2(x * .0071f, z * .0053f + layer * 14.73f, 5);
            float a = (x + f1 * 19) * .012f + layer * 16.31f;
            float b = (z + f2 * 21) * .008f + layer * 11.02f;
            float height = 0, gain = 1;
            for (int k = 0; k < 9; k++) {
                float ridge = 1 - fabsf(n2(a, b) * 2 - 1);
                float t = gain * ridge * ridge;
                height += t * powf(.51f, float(k));
                float c = a;
                a = 1.74f * c + b + 5.71f;
                b = -c + 1.74f * b - 13.31f;
                gain = .25f + .75f * sat(t * 2.8f);
            }
            float summit = layer == 0 ? 73 * gauss((x - 636) / 67) + 40 * gauss((x - 206) / 47)
                                      : 42 * gauss((x - 406) / 47) + 31 * gauss((x - 725) / 70);
            float ridge = 16 * (f1 - .5f) + 16 * (f2 - .5f);
            float relief = .77f * fabsf(z - 57 * (f2 - .5f) - 11 * height) + 490 * sq(sm(133, 171, z)) +
                           460 * sq(sm(-58, -87, z));
            float base = (layer == 0 ? 238 : 299) - .00031f * sq(x - 435);
            altitude[j * w + i] = base + relief - 19 * height + 7 + ridge - summit - 115 * (f1 - .52f);
        }
    }
#pragma omp parallel for
    for (int i = 0; i < w; i++) {
        float x = i / scale;
        V3 atmosphere = mix(BLUE * v3(.063, .112, .25), rose * .17, sm(280, 911, x));
        V3 light = mix(BCYA, BRIGHT_MAGENTA, sm(270, 793, x));
        V3 previous{};
        int lower = plate.h;
        for (int j = rows - 2; j > 0; j--) {
            int k = j * w + i;
            float y = altitude[k];
            int high = std::max(0, int(y * scale + .5f));
            int gap = std::min(2, std::min(i, w - 1 - i));
            float dx = (altitude[k + gap] - altitude[k - gap]) * .25f * scale;
            float dz = (altitude[k + w] - altitude[k - w]) * .5f * res;
            V3 n = norm(v3(dx, 1, dz));
            float s = sm(324, 350, x);
            V3 sun = norm(v3(.86f - 1.72f * s, .59f, -.35f));
            float lith = sat(dot(n, sun));
            float snow = sm(288, 163, y - (n.y - .5f) * 101 + (layer ? 18 : 0));
            float crystals = sm(.19, .71, n.y + .22f * dz + .17f * dx) * snow;
            V3 tone = mix(BLUE * v3(.012, .022, .063), atmosphere, .46f * lith);
            tone += light * ((.022f + .29f * sq(lith)) * crystals);
            tone = mix(tone, atmosphere, (layer ? .063f : .27f) + .31f * sm(237, 355, y));
            float next = altitude[k + w];
            for (int l = high; l < lower; l++) {
                float u = sat((l / scale - y) / std::max(.001f, next - y));
                plate.p[l * w + i] = mix(tone, previous, u);
            }
            lower = std::min(lower, high);
            previous = tone;
        }
    }
}

// Light is transported through a thin volume in film coordinates. Each z
// slice attenuates the angled moonbeam incident on the next layer. This
// integrates extinction, forward scattering and the final radiance in one pass.
struct Clouds {
    Img light;
    std::vector<float> opacity;
    int start;
    float scale;
    void make(int w, int top, bool near) {
        scale = w / 960.f;
        start = top;
        int h = (540 - top) * scale;
        light.w = w;
        light.h = h;
        light.p.resize(w * h);
        opacity.resize(w * h);
        std::vector<float> prev(w * h), cur(w * h), erosion(w * h), height(w * h);
        std::vector<V3> ambient(w), direct(w);
        for (int i = 0; i < w; i++) {
            float x = i / scale;
            float k = sm(325, 786, x);
            ambient[i] = mix(BLUE * v3(.035f, .057f, .12f), RED * v3(.057, .044, .161), k) * (near ? .43 : 1);
            direct[i] =
                mix(BCYA, BRIGHT_MAGENTA, k) * (.21f + .34f * gauss((x - 342) / 270)) * (near ? .74 : 1);
        }
#pragma omp parallel for
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                int ix = j * w + i;
                float x = i / scale, y = top + j / scale;
                float a = fbm2(x * .008f + float(near) * 4, y * .013f, 6);
                float b = fbm2(x * .036f + a * 1.51f, y * .055f + a * 1.7f, 6);
                float c = fbm2(x * .131f + b * 1.1f, y * .15f + b * .78f, 4);
                erosion[ix] = 19 * (a - .5f) + 24 * (b - .5f) + 14 * (c - .5f);
                float h0 = near ? 474 - 53 * gauss((x - 205) / 91) - 63 * gauss((x - 717) / 137)
                                : 365 - 52 * gauss((x - 413) / 83) - 99 * gauss((x - 729) / 76) -
                                      97 * gauss((x - 187) / 67);
                height[ix] = y - h0;
            }
        int slices = 76;
        float step = 2.61f;
#pragma omp parallel
        for (int layer = 0; layer < slices; layer++) {
            float z = step * (layer - (slices - 1) * .5f);
#pragma omp for schedule(static)
            for (int j = 0; j < h; j++) {
                float y = top + j / scale;
                for (int i = 0; i < w; i++) {
                    int ix = j * w + i;
                    float x = i / scale;
                    float edge = height[ix] - .012f * z * z;
                    if (edge < -92) {
                        cur[ix] = 0;
                        continue;
                    }
                    V3 p = v3(x + near * 325, y * 1.21f, z);
                    float d = edge + erosion[ix];
                    if (d < 125) {
                        float a = n3(p * .024f);
                        d += 108 * (a - .50f);
                        if (d > -45 && d < 65) {
                            V3 q = p * .064f + v3(5, 2, a * 2);
                            d += 74 * (fbm3(q, 4) - .47f);
                        }
                    }
                    // Read upstream extinction at a fractional footprint.
                    float u = std::clamp(i + (moonX - x) * .0016f * step * scale, 0.f, float(w - 2));
                    float v = std::max(0.f, j - .87f * step * scale);
                    int a = int(u), b = int(v), idx = b * w + a;
                    float shadow = mixf(mixf(prev[idx], prev[idx + 1], u - a),
                                        mixf(prev[idx + w], prev[idx + w + 1], u - a), v - b);
                    float tau = sm(-9, 18, d) * (.081f * step);
                    cur[ix] = shadow + tau;
                    if (tau > 0) {
                        float alpha = 1 - expf(-tau);
                        float lit = expf(-shadow * .84f) + .38f * expf(-shadow * .18f);
                        float flow = erosion[ix];
                        float shadowing = sm(92, 12, height[ix] - flow);
                        V3 f = ambient[i] * (.56f + .49f * shadowing + .015f * flow) + direct[i] * lit;
                        f *= .93f + .012f * flow;
                        light.p[ix] = mix(light.p[ix], f, alpha);
                        opacity[ix] = mixf(opacity[ix], 1, alpha);
                    }
                }
            }
#pragma omp single
            prev.swap(cur);
        }
    }
    V3 read(float x, float y, float &tr) const {
        tr = 1;
        if (y <= start || x < 0 || x >= 960 || y >= 540)
            return {};
        float a = std::min(x * scale, float(light.w - 1)),
              b = std::min((y - start) * scale, float(light.h - 1));
        int i = std::min(int(a), light.w - 2), j = std::min(int(b), light.h - 2), l = j * light.w + i;
        a -= i;
        b -= j;
        tr = 1 - mixf(mixf(opacity[l], opacity[l + 1], a),
                      mixf(opacity[l + light.w], opacity[l + light.w + 1], a), b);
        return mix(mix(light.p[l], light.p[l + 1], a), mix(light.p[l + light.w], light.p[l + light.w + 1], a),
                   b);
    }
} cloud;
static Img backdrop;
static float backScale;
static void weather() {
    int width = std::clamp(image_width, 960, 3840);
    backScale = width / 960.f;
    backdrop.w = width;
    backdrop.h = width * 9 / 16;
    backdrop.p.resize(width * backdrop.h);
#pragma omp parallel for schedule(dynamic)
    for (int j = 0; j < backdrop.h; j++)
        for (int i = 0; i < width; i++) {
            float x = (i + .5f) / backScale, y = (j + .5f) / backScale;
            V3 c = high(x, y);
            if (fabsf(sqrtf(sq(x - moonX) + sq(y - moonY)) - moonR) < 1.5f) {
                c = {};
                for (int a = -1; a <= 1; a++)
                    for (int b = -1; b <= 1; b++)
                        c += high(x + a / (3 * backScale), y + b / (3 * backScale)) / 9;
            }
            backdrop.p[j * width + i] = c;
        }
    alps(backdrop, backScale, 0);
    alps(backdrop, backScale, 1);
    Clouds far;
    int w = std::min(2400, width);
    far.make(w, 121, false);
#pragma omp parallel for
    for (int j = 0; j < backdrop.h; j++)
        for (int i = 0; i < width; i++) {
            float x = (i + .5f) / backScale, y = (j + .5f) / backScale, tr;
            V3 c = far.read(x, y, tr);
            V3 &s = backdrop.p[j * width + i];
            s = s * tr + c;
        }
    cloud.make(w, 288, true);
}
static V3 mountains(float x, float y) {
    float u = x * backScale - .5f, v = y * backScale - .5f;
    int i = floorf(u), j = floorf(v);
    return mix(mix(backdrop.get(i, j), backdrop.get(i + 1, j), u - i),
               mix(backdrop.get(i, j + 1), backdrop.get(i + 1, j + 1), u - i), v - j);
}
} // namespace express
