// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "inlay.h"

namespace valley {
constexpr dusk::Evening sun{.221f, .103f, .151f, -.039f, false};
constexpr float eye = 1.65f, pitch = .364f;
Crests lines;
Reflection mirror;
ranges::Range mountains;

V sky(float x, float y, bool reflected) {
    using dusk::Cloud;
    static constexpr Cloud clouds[] = {
        {-.68f, .216f, .25f, .020f, .67f},  {-.49f, .203f, .15f, .007f, .52f},
        {-.32f, .166f, .288f, .049f, .50f}, {-.072f, .146f, .097f, .0086f, .39f},
        {.584f, .154f, .147f, .026f, .58f}, {.488f, .141f, .11f, .006f, .39f},
        {.824f, .265f, .22f, .025f, .49f},  {.873f, .264f, .14f, .01f, .32f},
        {.031f, .019f, .17f, .0047f, .36f}, {.425f, .005f, .21f, .009f, .54f}};
    V c = sun.air(x, y) + sun.emission(x, y);
    if (y > .19f && !reflected)
        c += stars(x, y) * (.76f * sm(.19f, .393f, y) * sm(.185f, .49f, fabsf(x - sun.sx) + y - .14f));
    return dusk::cloudBank(c, x, y, sun, clouds, std::size(clouds));
}

struct Massif {
    float x, t, h, w, d, slant;
};
float shape(float x, float t) {
    // Rock spurs on alternate sides of the pass.
    static constexpr Massif peaks[] = {
        {-.962f, 2.60f, .287f, .490f, .49f, -.44f},  {-.628f, 2.63f, .190f, .348f, .49f, .15f},
        {-.42f, 2.836f, .138f, .34f, .44f, .22f},    {-.842f, 3.358f, .354f, .63f, .81f, -.29f},
        {-.526f, 3.546f, .467f, .472f, .62f, -.08f}, {-.407f, 3.621f, .397f, .406f, .43f, .11f},
        {-.195f, 3.359f, .27f, .318f, .72f, .22f},   {-.037f, 3.97f, .109f, .226f, .534f, .24f},
        {-.108f, 4.42f, .224f, .334f, .58f, -.05f},  {.044f, 4.81f, .157f, .177f, .46f, .06f},
        {.8f, 2.52f, .215f, .28f, .5f, -.12f},       {.94f, 2.678f, .33f, .31f, .638f, -.12f},
        {.634f, 3.186f, .227f, .237f, .52f, -.205f}, {.550f, 3.243f, .156f, .219f, .498f, -.17f},
        {.778f, 3.976f, .427f, .36f, .63f, .17f},    {.613f, 3.74f, .34f, .266f, .538f, -.13f},
        {.472f, 4.126f, .184f, .211f, .406f, -.21f}, {.391f, 4.836f, .142f, .159f, .42f, .035f},
        {.319f, 5.31f, .075f, .127f, .36f, .036f}};
    float u = x + .069f * (n2(x * 8, t * 7) - .5f);
    float v = t + .124f * (n2(x * 5 + 69, t * 6) - .5f);
    float peak = -1;
    for (auto p : peaks) {
        float dy = v - p.t;
        if (fabsf(dy) > p.d * 1.49f) continue;
        float a = fabsf((u - p.x - dy * p.slant) / p.w), b = fabsf(dy / p.d);
        float q = p.h * (1 - (.77f * fmaxf(a, b) + .23f * (a + b)));
        peak = fmaxf(peak, q);
    }
    if (peak < -.12f) return -.1f;
    float scale = mix(.067f, .166f, sm(.12f, .68f, fabsf(x - sun.sx)));
    float r = ranges::rock(8.4f * u, 4.82f * v, 8);
    float ridge = peak + scale * r * mix(.73f, 1.17f, sm(0, .23f, peak));
    float span = x - sun.sx + .031f * (n2(38, t * 4) - .5f);
    return ridge - .069f * expf(-sq(span / .108f));
}

V stone(const ranges::Range &field, int i, int j, V n, float ao) {
    float x = field.xAt(i), z = field.z[j], h = field.grid[j * field.nx + i].h, a = h - eye / z;
    float rockZ = z * (x - sun.sx);
    float gridX = fabsf(fract(rockZ / pitch) - .5f);
    float gridZ = fabsf(fract(z / pitch + .848f) - .5f);
    float spill = expf(-sqrtf(sq(h * z) + sq(pitch * fminf(gridX, gridZ))) * 10.f);
    float sunlit = field.visibility(i, j, h);
    V incoming = norm(V(x - sun.sx, a, 1));
    V light = norm(V(.118f * (x < sun.sx ? 1 : -1), .241f, 1));
    float tint = sat(.49f + .24f * n.x - .32f * n.z);
    float diff = sat(dot(n, light) * .84f + .029f);
    float edge = 1 - sat(-dot(n, incoming));
    float skyView = ao * (.18f + .82f * n.y);
    V c = (DARKER_BACKGROUND * .48f + mix(SELECTION, LIGHTER_BACKGROUND, tint) * (.43f * skyView));
    c += ORANGE * ((.12f + .83f * ao) * diff * sunlit * (1.42f + 1.9f * sq(edge)));
    c += GREEN * expf(-h * z * .92f) * (.021f + .106f * ao) * (.52f + .57f * fabsf(n.x));
    c += mix(GREEN, CYAN, .29f) * spill * (.141f + .185f * ao);
    float l = fabsf(x - sun.sx);
    // Integrate the visibility of the sun along the sight line. More
    // dust collects near the floor, where the beams become tangible.
    float lightPath = 0;
    for (int k = 0; k < 16; k++) {
        int q = j * (2 * k + 1) / 32;
        float d = field.z[q];
        lightPath += d * field.visibility(i, q, eye / d + a) * expf(-fmaxf(0, a * d + eye) * .073f);
    }
    lightPath *= (field.dt * j) / 16;
    float air = 1 - expf(-.0114f * z);
    float warm = expf(-l * l * 6.97f);
    V fog = mix(SELECTION * .68f, RED * .32f, warm) + LIGHTER_BACKGROUND * .65f;
    c = mix(c, fog, air);
    c += mix(RED, YELLOW, warm) * ((.085f + .27f * warm) * (1 - expf(-lightPath * .011f)));
    return c;
}

V glass(float x, float a) {
    float z = eye / fmaxf(a, .00001f), X = z * (x - sun.sx);
    float u = X / pitch + .5f, v = z / pitch + .348f;
    float dx = x - sun.sx;
    float view = a / sqrtf(1 + sq(dx) + sq(a));
    float du = pixel * z / pitch, dv = du / fmaxf(a, .00001f);
    float fu = .28f * sqrtf(sq(du) + sq(dx * dv)), fv = .28f * dv;
    float vertical = coverage(u, .0056f, fu), horizontal = coverage(v, .0087f, fv);
    float trace = vertical + horizontal - vertical * horizontal;
    float rail = coverage(u, .017f, fu) + coverage(v, .024f, fv);
    float collar = coverage(u, .026f, fu) + coverage(v, .036f, fv);
    float seed = hash(int(floorf(u)), int(floorf(v))) - .5f;
    float ridges = n2(X * 5, z * 8) * .71f + .29f * n2(X * 25, z * 41);
    float polish = .45f * n2(X * .68f, z * 1.31f) + .55f * ridges;
    float offset = sm(.032f, .242f, a) * (.0076f * (ridges - .5f) + .0012f * seed);
    float spec = .086f + .74f * powf(1 - view, 5);
    float side = sm(.073f, .267f, fabsf(dx));
    float edge = sm(.129f, .285f, fabsf(dx));
    float rough = sat(sm(.015f, .239f, a) * (.644f + .19f * polish - .692f * edge) + .133f - .112f * edge);
    V reflected = mirror.fetch(x + .3f * offset, a + offset, rough);
    V c = DARKER_BACKGROUND * .73f +
          reflected * ((spec + .403f * side) * (.61f + .292f * polish + .048f * seed));
    c *= 1 - .73f * sat(rail);
    float glow = spill(u, .048f, fu) + spill(v, .066f, fv);
    float halo = spill(u, .146f, fu) + spill(v, .187f, fv);
    float near = expf(-.011f * z);
    V tube = mix(GREEN, LIGHT_FOREGROUND, .38f);
    c += GREEN * (.048f * halo + .201f * glow + .085f * collar + .29f * rail) * near;
    c += tube * ((2.88f * trace + 1.75f * vertical * horizontal) * near);
    float haze = 1 - expf(-.0092f * z);
    V air = mix(SELECTION * .35f, sun.air(x, sun.base) * (.67f + .33f * haze), expf(-sq(dx * 4.35f)));
    return mix(c, air, haze);
}
} // namespace valley
void setup() {
    using namespace valley;
    mountains.build(-.93f, .93f, 3.48f, 342, eye, sun.sx, .17f, .129f, shape, stone);
    lines.build(mountains, false);
    Crests below;
    below.build(mountains, true);
    mirror.build([&](float x, float a) {
        float iz;
        V c;
        if (!mountains.mirror[mountains.index(x)].sample(a, c, iz)) c = sky(x, a + sun.base, true);
        return c + below.glow(x, a);
    });
}

V scene(float x, float y) {
    using namespace valley;
    float a = y - sun.base;
    V rock;
    float dep;
    if (mountains.direct[mountains.index(x)].sample(a, rock, dep)) return rock + lines.glow(x, a);
    if (a >= 0) return sky(x, y, false) + lines.glow(x, a);
    return glass(x, -a);
}
