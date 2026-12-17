// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

namespace hall {
// Advection about a moving eddy and the smaller eddy pulled off its crest.
static void turn(float &u, float &v, float x, float y, float w, float h, float a) {
    float dx = (u - x) / w, dy = (v - y) / h;
    float t = a * expf(-sq(dx) - sq(dy));
    u = x + w * (dx * cosf(t) - dy * sinf(t));
    v = y + h * (dy * cosf(t) + dx * sinf(t));
}
static float thread(float a) {
    float d = center(a);
    return gauss(d * 32) + .42f * gauss(d * 9);
}
static float sparks(float x, float y, float rate, float weight) {
    float u = x * rate, v = y * rate;
    int i = floorf(u), j = floorf(v);
    float k = h2(i, j);
    if (k < .77f)
        return 0;
    float a = fr(u) - .2f - .6f * h3(i, j, 3), b = fr(v) - .2f - .6f * h3(i, j, 5);
    float r = sq(a) + sq(b), size = sq((.044f * weight) * (.35f + sq(h2(j, i))));
    return (sm(1.4f, .56f, r / size) + .19f * expf(-r / (size * 5))) * sq((k - .77f) / .23f);
}
// The water is sampled on several planes inside the cell, each carried by
// its own velocity field. The fine pulse trails travel with the currents.
static V3 drift(float x, float y, int seed) {
    float u = x + (h1(seed + 1) - .5f) * .65f, v = y + .06f;
    float j = h1(seed + 14), k = h1(seed + 5), sign = (seed & 1) ? -1.f : 1.f;
    u *= sign;
    v += .23f * sinf(u * 2.43f + j * 6) + .06f * sinf(u * 5.9f + 12 * k);
    turn(u, v, .58f, .02f, .42f, .31f, -1.5f - j);
    turn(u, v, -.31f, .09f, .7f, .61f, 1.77f + k);
    float w = fbm2(1.78f * u + seed, 2.17f * v + seed * .13f, 5) - .49f;
    float r = fbm2(3.3f * u + 3 * w, 5.8f * v + seed, 6) - .49f;
    float a = u + .21f * r, b = v + .23f * w + .056f * r;
    float n = fbm2(2 * a + seed, b * 6, 5);
    float cloud = fbm2(4.2f * a, 13 * b + 2 * n, 5);
    float lace = fbm2(3.1f * a + seed, 34 * b + 4.7f * cloud, 4);
    float rim = gauss((n - .57f) * 31);
    float streak = thread(6 * b + cloud * 1.4f) + .52f * thread(b * 12 + lace * .34f);
    float fall = gauss((b - .03f) / .42f);
    float filament = fall * (.25f + sq(n + .17f));
    float trail = (.38f * streak + .37f * rim + .75f * sq(lace) + .29f * cloud);
    float row = b * 16 + lace * .39f;
    float head = fr(a * 2.7f + h2(floorf(row), seed) * 17);
    float trace = gauss(center(row - .5f) * 13) *
                  (2.4f * gauss((head - .25f) * 24) + sm(.8f, .24f, head) * sm(.2f, .26f, head));
    return mix(lapis, mint, sm(.31f, .74f, n)) * (.22f * sq(n) + .092f * cloud + .48f * sq(lace) * fall) +
           mix(ice, frost, cloud) * (filament * (trail + .97f * trace));
}
// A fast shear layer rolls into a curl. Bright pulse heads split into
// neighbouring lanes and leave narrow tails going round the bend.
static V3 surge(float x, float y, int seed) {
    float u = x * (seed & 1 ? -1 : 1), v = y;
    float phase = seed * 1.76f;
    float height = .18f + .22f * h1(seed + 4);
    float speed = 2.52f + 1.79f * h1(seed + 6);
    if (seed == 0) {
        height = .27f;
        speed = 3.3f;
    }
    v -= height * sinf(speed * u + phase) - .08f * cosf(u * 1.5f - phase) + .05f * u +
         .23f * (h1(seed + 3) - .5f);
    turn(u, v, .31f + .27f * sinf(phase), .144f, .55f, .44f, 2.07f);
    turn(u, v, -.61f, -.091f, .37f, .32f, -2.38f);
    float a = fbm2(2.6f * u + seed, v * 3, 5) - .49f;
    float b = fbm2(5 * u + 8, v * 13 + 2 * a, 5) - .49f;
    float c = fbm2(u * 18 + 13, v * 21 + 4 * b, 4) - .49f;
    float offset = v + .19f * a + .052f * b + .027f * c;
    float lane = offset * 12 + .31f * b;
    float w = gauss(offset / .25f);
    float core = gauss((offset + .059f + .01f * b) / .045f);
    float n = fbm2(u * 1.45f + seed, 13 * offset + 1, 5);
    float m = fbm2(u * 4.3f + seed, lane * 2.1f, 4);
    float channel = (.31f + .91f * sq(n + .35f)) * (.61f + m);
    float loom = thread(lane * .71f + n * .23f) + .52f * thread(lane * 1.82f);
    float k = fr(u * 1.6f + h2(floorf(lane), seed) * 5);
    float head = gauss((k - .25f) * 31) * gauss(center(lane - .5f) * 6.4f);
    float dash = sm(.91f, .31f, k) * sm(.2f, .26f, k) * gauss(center(lane - .5f) * 13);
    V3 glow = mix(lapis, mint, sm(.12f, .92f, w)) * (.19f * w + (.46f * core + .41f * w) * sq(channel));
    glow += mix(ice, frost, n) * ((.43f * loom + 2.8f * head + .88f * dash) * w * channel);
    glow += frost * (w * sm(.44f, .71f, b + c * .85f + 2 * (m - .56f)) * 1.68f);
    float d = fbm2(u * 22 + 3 * c, v * 45 + 3 * b, 4);
    float g = fbm2(u * 46 + 1.7f * d, v * 112 + 2 * c, 3);
    float curl = gauss((offset + .047f + .011f * b + .039f * (d - .41f)) / .089f);
    glow += mint * (curl * (.21f + .92f * sq(g)) * sq(n + .21f));
    glow += frost * ((.27f * w + .88f * curl) * sm(.29f, .62f, d + .61f * g + .41f * n - .7f) * 3.44f);
    glow += ice * (w * thread(lane * 2.6f + .21f * g) * sq(d) * .81f);
    return glow;
}
static V3 cell(const Ray &r, const Hit &h) {
    int seed = h.obj->tint.x;
    V3 q = h.q, d = r.dir, n = h.n;
    float a = q.y, b = n.y ? q.z : (n.x ? q.z : q.x);
    if (n.y)
        a = q.x;
    float da = 1 - fabsf(a), db = 1 - fabsf(b), edge = fminf(da, db);
    float along = da < db ? b : a;
    // Snell refraction into the block determines magnification and the
    // distance the ray spends inside the blue volume.
    float cosi = -dot(d, n), eta = .78f;
    V3 rd = d * eta + n * (cosi * eta - sqrtf(1 - sq(eta) * (1 - cosi * cosi)));
    V3 inv = inverse(rd), wall = maximum((v3(1, 1, 1) - q) * inv, (-v3(1, 1, 1) - q) * inv);
    float depth = smallest(wall);
    V3 out = q + rd * depth;
    float u0 = dot(q, v3(d.z, 0, -d.x)), u1 = dot(out, v3(d.z, 0, -d.x));
    float u = mixf(u0, u1, .52f), v = mixf(q.y, out.y, .52f);
    float rough = fbm2(q.x * 3.1f + q.z * 4.3f, q.y * 8.3f + q.z + seed, 6);
    float fine = fbm2(u0 * 21, q.y * 26 + seed, 4);
    float bend = expf(-edge * 23) * .076f;
    u += bend * (rough + 1);
    v += bend * (.45f - fine);
    V3 water = drift(u, v, seed) * .52f;
    water += drift(u1 - .23f, -out.y * .93f, seed + 12) * .31f;
    water += drift(u0 + .13f, q.y, seed + 7) * .22f;
    float caustic = gauss((rough - .55f) * 24) * (.29f + sq(fine));
    float fill = sm(-.12f, .95f, depth);
    float surf = .81f + .066f * sinf(u0 * 4 + seed) + .24f * (rough - .48f) + .05f * (fine - .47f);
    float top = q.y - surf;
    float under = sm(.04f, -.04f, top);
    float low = gauss((q.y + .82f) / .17f);
    float high = gauss(top / .092f);
    float wave = gauss(top / .019f);
    float sparkle = sparks(u0, q.y, 13, 1.35f) * 3.1f + sparks(u1, out.y, 8, 1.03f) * 1.9f +
                    sparks(u, v, 27, 1.63f) * 2.1f;
    sparkle += sparks(u0, v, 23, 1.66f) * 5.7f * gauss(q.y / .54f);
    float plane = n.x ? .93f : n.y ? 1.22f : .44f;
    float w = (.48f + .57f * h1(seed + 8));
    V3 base = mix(abyss, indigo, gauss((a - .35f) / .6f)) * (.037f + .083f * plane);
    V3 col = base + water * (w * plane * fill * (.52f + .48f * under));
    V3 axis = q - d * dot(d, q);
    V3 curl = surge(u0, axis.y, seed);
    float trans = .49f + .51f * fill;
    col += curl * ((.68f + plane) * trans);
    col += mix(lapis, ice, low) * (.072f * caustic + .14f * low + plane * (.36f * high + 1.21f * wave)) *
           (.31f + rough * rough);
    col += mint * (sparkle + .35f * (1 - fill) * (.38f + rough));
    if (n.y) {
        float g = fbm2(a * 4 + 2 * rough, b * 4 + seed, 5);
        col += ice * (.3f + sq(g) + 1.34f * gauss((g - .51f) * 22));
    }
    // Internal reflection catches a second, much fainter frame at the back.
    V3 e = absv(out);
    float rear = 2 - biggest(e) - (e.x + e.y + e.z - biggest(e) - smallest(e));
    col += ice * (.22f * gauss(rear * 51) + .17f * gauss((rear - .047f) * 121));
    float reflected = gauss((a - .85f + .24f * b) / .24f);
    col += sodium * (reflected * sq(1 - cosi) * .62f);
    if (n.x && q.y > .1f) {
        float line = fr((q.z + .47f * q.y + rough * .12f) * 6.4f);
        float gleam = gauss((q.z + q.y * .4f + .57f) / .21f);
        col += sodium * (gleam * sm(.16f, .91f, q.y) * (.049f + .26f * gauss(center(line - .14f) * 6.3f)));
    }
    float seam = gauss((edge - .061f) * 243) + gauss((edge - .076f) * 431) * .48f;
    float glint = gauss((edge - .043f) * 273) * sm(.36f, .81f, n2(along * 9, seed));
    float scale = fr(along * 12);
    float mark = (edge > .099f && edge < .111f && scale < .22f && fabsf(along) > .43f);
    if (edge < .032f)
        col = mix(col, indigo * .23f, .69f);
    col += frost * (seam * .47f + 1.3f * glint + .72f * mark);
    col += mix(ice, mint, h1(seed + 74)) * (gauss(edge * 13) * (.29f + .16f * rough) +
                                            gauss((edge - .014f) * 155) * (2.8f + sq(rough) * 6.3f));
    col += frost * (3.1f * gauss(edge * 312) + gauss((edge - .024f) * 488) * 1.33f);
    // Entry into the membrane at the end of the line.
    if (seed == 6) {
        float flash = gauss(q.z / .26f);
        col += mint * (8.5f * flash + 1.36f * gauss(q.z / .84f));
        col += ice * (.59f + gauss(q.y / .86f)) * (1.52f + rough);
    }
    return col;
}
} // namespace hall
