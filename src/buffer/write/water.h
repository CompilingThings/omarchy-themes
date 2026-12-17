// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// The upper surface leaves the bore nearly level. The far contour is
// the envelope of trajectories from the lower circular segment of the bore.
namespace water {
constexpr float launch = -14, reach = 159, gravity = 239;
static float far[5001];
static float flight(float length) { return sqrtf((length - launch) / gravity); }
static float impact(float length) { return reach * flight(length) - 13; }
static void init() {
    for (int j = 0; j <= 5000; j++) {
        float v = launch + j * .1f;
        float bound = v <= 79 ? .73f * sqrtf(sq(79) - sq(v)) : -1000;
        for (int i = -140; i <= 790 && i < j - 140; i++) {
            float h = .1f * i;
            float offset = .73f * sqrtf(fmaxf(0, sq(79) - sq(h)));
            bound = fmaxf(bound, offset - reach * sqrtf(fmaxf(0, v - h) / gravity));
        }
        far[j] = bound;
    }
}
static float strand(float u) {
    float d = center(u);
    return .61f * gauss(d * 12) + .92f * gauss(d * 58) + .24f * gauss(d * 5);
}
static float pulse(float u, float v, int id) {
    int i = floorf(u);
    float z = v + 13 * h2(id, i);
    float f = h3(id, i, floorf(z));
    if (f < .51f) return 0;
    float p = fr(z) - .84f;
    float d = fr(u) - .5f;
    return sq(f) * (4 * sm(.14f, .077f, fabsf(d)) * sm(.051f, .032f, fabsf(p)) +
                    1.7f * gauss(d * 13) * sm(-.59f, 0, p) * sm(0, -.06f, p));
}
static V3 pour(V3 c, float x, float y, int id, float length) {
    if (y < -56 || y > length + 48 || x > 105 || x < -350) return c;
    float n = fbm2(.068f * x + 47 * id, .057f * y, 5) - .48f;
    float f = fbm2(.33f * x, .27f * y, 4) - .47f;
    float head = sm(.12f, .82f, h1(id + 43)) * 27 * (id != 0);
    float v = y - launch - head + (.5f + 7 * sm(31, -9, y)) * (n + .42f * f);
    if (v < 0) return c + ice * (.44f * gauss((x + 6) / 42) * gauss(v / 9) * sm(103, 70, x));
    float t = sqrtf(v / gravity);
    float left = -56.76f - reach * t;
    float q = fminf((v + head) * 10, 4999.999f);
    int k = q;
    float right = mixf(far[k], far[k + 1], q - k);
    if (x < left - 44 || x > right + 44) return c;
    float near = sm(-5, 74, -x) + .51f * sm(74, 216, y);
    float w = 112 + 42 * gauss((t - .44f) / .32f);
    float z = (x - left) / w;
    float rise = sm(.44f, 1.17f, t);
    float p = z + (.46f + 2 * t * t) * (n + .32f * f) * .013f;
    float lane = fbm2(6 * p + 113 * id, t * 1.7f, 5);
    float vorticity = fbm2(11 * p + lane * 1.1f, t * 3.31f, 5);
    float curl = fbm2(21 * p + vorticity * 1.4f, 6 * t + 113 * id, 5);
    float a = 132 * p + (vorticity - .5f) * 6 + (curl - .5f) * 1.7f;
    float r = fbm2(a * .82f, t * 11, 5);
    float caustic = fbm2(a * 1.72f, 27 * t + curl, 4);
    float wire = strand(a * .085f + lane * .48f) + .51f * strand(a * .38f + r * .51f);
    float shine = pulse(a * .17f, 8 * t, id + 33) + .46f * pulse(a * .38f, 14 * t, id + 12);
    float edge = fminf(x - left, right - x);
    float tear = sm(2, 92, y) * sm(15, -3, edge);
    float breakUp = (.5f + near + .72f * rise) * (n * 10 + f * 4) + (r - .48f) * (6 + 15 * tear);
    breakUp *= sm(.51f, .26f, z) + sm(10, -13, -edge) * sm(72, 113, y);
    float d = edge - breakUp;
    float splash = sm(length - 65, length + 15, y);
    float front = sm(.15f, .71f, lane * .47f + r * .53f);
    float inner = (.042f + .89f * front + .61f * wire + .47f * sq(caustic) + .25f * f);
    float light = .37f + .52f * sm(.04f, .5f, z) + .11f * gauss((z - .26f) / .2f);
    V3 body = mix(lapis, ice, .24f + .73f * front) * inner * light;
    V3 melt = unit(CYAN * CYAN * CYAN * BRIGHT_CYAN * BRIGHT_CYAN);
    body += melt * (.29f * sq(front) + .97f * gauss((vorticity - .48f) * 34) * sq(r));
    body += mix(ice, frost, caustic) * (sq(curl) * 1.58f * light + .49f * wire * sq(vorticity) + shine);
    body += frost * (gauss((vorticity - .5f) * 37) * sm(.31f, .73f, r) * .89f);
    body += ice * ((.49f + 1.05f * r) * gauss(d / 3));
    body *= .54f + .81f * sm(.28f, .67f, vorticity);
    body += ice * ((.044f + .84f * curl) * gauss((x - left - 22) / 17));
    body += frost * (gauss((x - left - 17 - 8 * lane) / 3) * (.18f + sq(r)));
    body += ice * (.57f * gauss((x - left - 79 + 9 * curl) / 7));
    float seam = gauss((x - left - 47 + 19 * lane) / 9);
    body *= 1 - .56f * seam;
    float scatter = fbm2(.17f * x + 9 * n, .16f * y + 5 * f, 5);
    float cascade = sm(.42f, .72f, scatter + .28f * n);
    float vap = gauss((edge + 3 + 32 * n + 9 * f) / 13);
    body += frost * (cascade * vap * .98f);
    body += melt * (.26f * gauss((x - right + 12) / 8));
    body += frost * (.92f * sm(.63f, .9f, r + .35f * f));
    body *= .79f + .57f * sm(0, .49f, t) + .32f * splash;
    float skirt = sm(.03f, .79f, r + lane * .32f - tear * .12f);
    float alpha = sm(-3, 2, d) * mixf(1, skirt, .31f + .66f * tear);
    alpha *= sm(length + 34, length - 11, y + n * 16);
    c = mix(c, body, alpha);
    float fray = sm(length + 27, length - 31, y) * sm(-37, -15, edge) * sm(-12, 79, y);
    c += ice * ((.15f * gauss(edge / 16) + 2.89f * sq(cascade) * vap) * fray);
    return c;
}
static V3 spray(V3 c, float x, float y, int id) {
    if (fabsf(x) > 235 || fabsf(y) > 126) return c;
    float a = fbm2(.044f * x + id * 97, .051f * y, 6) - .48f;
    float b = fbm2(.4f * x, .59f * y, 4) - .47f;
    float n = fbm2(.065f * x + 3 * a, .096f * y + 2.9f * a, 5);
    float v = fbm2(.019f * x + 47 * a * .1f, .061f * y + b * .51f, 6);
    float w = sq((x + 57 * a + 8 * b) / 146) + sq((y + 27 + 46 * a + 6 * b) / 45);
    float vapour = expf(-w) * sm(.17f, .83f, v) * sm(125, 76, fabsf(y)) * sm(235, 143, fabsf(x));
    c = mix(c, frost * (.64f + sq(n) * 1.65f), .87f * vapour);
    float swell = sq(fmaxf(0, fabsf(x + .18f * y) - 48 + 9 * a) / 29) + sq((y + 3 + 22 * a + 8 * b) / 21);
    float core = sm(2.1f, .35f, swell + .98f * (v - .47f));
    c = mix(c, mix(ice, frost, n) * (.57f + sq(v) * 5.8f + sq(n) * 2.1f), core);
    float skirt = sq(x / 123) + sq((y - 3 + 7 * a + 3 * b) / 12);
    c += ice * (sm(2.4f, .12f, skirt) * (.29f + 1.32f * sq(n)));
    return c + frost * (.32f * vapour + .27f * core);
}

static V3 lake(float x, float y, float coast) {
    float k = 106 / (y - 286);
    float u = (x - 390) * k, v = k * 407;
    float n = fbm2(u * .069f, v * .18f, 5) - .48f;
    float b = fbm2(u * .16f + n, v * .46f, 5) - .48f;
    float wave = fbm2(.026f * u + n, .076f * v + b, 5);
    float f = fbm2(.043f * x + 1.88f * wave, y * .44f + .44f * n, 5);
    float rip = .71f * n + .37f * b + .47f * (f - .48f);
    float d = y - coast;
    V3 reflected = pass::read(x + 12 * rip, coast - .86f * d + 47 * rip);
    float band = gauss((x - 591 + 37 * rip) / 95) + gauss((x - 163 + 32 * rip) / 73);
    float shaft = gauss((x - 343 + 71 * rip) / (19 + .26f * d));
    float hot = sm(.096f, .41f, rip + .24f * n + .39f * b);
    float caustic = gauss((f + .42f * b - .67f) * 31);
    float eddy = fbm2(.013f * u, .039f * v, 5);
    float p = .018f * (u + 32 * n) + 1.6f * wave + 2.31f * eddy;
    float flux = strand(p * .67f) + .51f * strand(p * 1.19f);
    V3 deep = mix(abyss, ice, sm(.39f, .78f, wave + .25f * n));
    V3 c = deep * (.039f + .26f * sq(f) + .13f * band + .08f * flux);
    c += ice * ((.019f + .42f * band + .14f * flux) * (.61f + 1.7f * rip));
    c += frost * ((.059f + .46f * band) * caustic + (.31f + 1.38f * band) * hot);
    c += ice * (.21f * sm(.66f, .91f, wave + .3f * b) * flux);
    float breeze = fbm2(x * .22f + .42f * b, y * 1.14f + .74f * n, 4);
    float spec = sm(.59f, .84f, breeze + .52f * b);
    c += frost * (spec * (.14f + .57f * band + .24f * shaft));
    c += ice * (.36f * sm(.35f, .7f, f) * gauss((eddy + .056f * wave + .06f * b - .51f) * 51));
    c += gold * (shaft * (.026f + .67f * hot));
    float glimmer = gauss((x - 808 + 19 * rip) / (7 + .29f * fmaxf(0, y - 420)));
    c += brass * (glimmer * sm(443, 492, y) * (.19f + hot * 3.4f));
    return mix(c, reflected, .55f * sm(133, -24, d));
}
} // namespace water
