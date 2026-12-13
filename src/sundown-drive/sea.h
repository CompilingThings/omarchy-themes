// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "range.h"
#include "palms.h"

namespace sea {
constexpr dusk::Evening sun{-.293f, .068f, .223f, -.086f, true};
constexpr float eye = 1.75f;
ranges::Range reef;
grove::Grove palms;

// A few low banking terns. Left and right wings are foreshortened
// independently. The inner edge is wider than the swept flight feathers.
bool flock(float x, float y) {
    if (x < -.082f || x > .179f || y < .046f || y > .139f) return false;
    struct Bird {
        float x, y, span, bank, pitch, yaw;
    };
    static constexpr Bird birds[] = {
        {-.053f, .103f, .012f, .078f, .19f, .81f},  {-.002f, .086f, .0081f, -.161f, .55f, .87f},
        {.039f, .109f, .0156f, -.236f, .35f, .71f}, {.109f, .075f, .0091f, .23f, -.19f, .81f},
        {.144f, .066f, .0059f, .14f, .33f, .62f},   {.092f, .092f, .0063f, .15f, .28f, .87f}};
    for (auto b : birds) {
        float u = (x - b.x) / b.span;
        if (fabsf(u) > 1) continue;
        float h = (y - b.y) / b.span - b.bank * u;
        float body = (y - b.y) / b.span - .32f * b.bank * u;
        if (sq(u - .024f) * 21 + sq(body + .022f) * 181 < 1) return true;
        if (sq(u - .187f) * 138 + sq(body - .026f) * 293 < 1) return true;
        if (u > .221f && u < .395f && fabsf(body - .022f + .16f * (u - .22f)) < .032f * (.395f - u) / .175f)
            return true;
        if (u < -.08f && u > -.32f && fabsf(fabsf(body + .044f) - .23f * (-u - .08f)) < .16f * (.32f + u))
            return true;
        float t = fabsf(u) * (u < 0 ? 1 / b.yaw : 1);
        if (t > 1) continue;
        float k = t * b.pitch + (.82f + u * .35f) * t * (1 - t) - .114f * sm(.34f, .98f, t);
        if (fabsf(h - k) < (.067f + .044f * t) * sm(1, .38f, t)) return true;
    }
    return false;
}

V sky(float x, float y, bool bounced) {
    if (flock(x, y)) return DARK_BACKGROUND + RED * .028f;
    static constexpr dusk::Cloud bank[] = {
        {-.828f, .270f, .334f, .073f, .74f},  {-.649f, .23f, .22f, .025f, .63f},
        {-.803f, .201f, .196f, .032f, .77f},  {-.607f, .194f, .17f, .008f, .68f},
        {-.891f, .077f, .302f, .049f, .91f},  {-.692f, .073f, .22f, .014f, .58f},
        {-.627f, .064f, .203f, .0058f, .42f}, {-.532f, .042f, .176f, .0086f, .38f},
        {-.677f, -.016f, .39f, .034f, .71f},  {-.584f, -.024f, .393f, .007f, .65f},
        {-.067f, .020f, .198f, .009f, .49f},  {.213f, .036f, .318f, .05f, .76f},
        {.397f, .072f, .33f, .052f, .79f},    {.028f, .033f, .144f, .008f, .57f},
        {.092f, .142f, .182f, .009f, .42f},   {.381f, .165f, .357f, .043f, .52f},
        {.624f, .22f, .341f, .056f, .66f},    {.714f, .169f, .26f, .018f, .79f},
        {.892f, .239f, .15f, .018f, .73f}};
    V c = sun.air(x, y) * (.58f + .32f * expf(-sq((x - sun.sx) * 3.1f)));
    c = mix(c, BACKGROUND * .67f, sm(.145f, .55f, y) * .84f);
    V light = sun.emission(x, y);
    if (light.x > 0) {
        float portion = sm(.117f, -.083f, y);
        c = c * (1 - portion * .76f) + mix(light, RED * 1.29f, portion);
    }
    if (y > .205f && !bounced) c += stars(x + .627f, y) * (.32f * sm(.26f, .42f, y));
    return dusk::cloudBank(c, x, y, sun, bank, std::size(bank));
}

// Cross-sections through the near volcanic spit and two receding islands.
float ridge(float x) { return 3.22f - .424f * x + .071f * sinf(12 * x); }
float land(float x, float t) {
    if (t > 4.13f) {
        float a = fmaxf(-x - .312f, x + .064f);
        if (a < .068f) return -.1f;
        float scale = .149f * sm(.054f, .76f, a);
        float peak =
            fmaxf(.49f - .62f * fabsf(t - 4.96f - .26f * x), 1 - 1.32f * fabsf(t - 5.58f - .14f * x));
        float h = scale * (peak + .22f * sinf(14 * x - 5 * t) + ranges::rock(x * 12, t * 5, 7)) - .029f;
        return h;
    }
    if (x < -.12f || t < 2.047f) return -.05f;
    float u = x + .041f * (n2(x * 16, t * 6) - .5f);
    float axis = ridge(u);
    float depth = fabsf(t - axis);
    float h = .015f + .121f * sm(.075f, .764f, u) - .347f * depth;
    h += .021f * sinf(u * 16 - 3.28f) + .010f * cosf(33 * u);
    h = fminf(h, .28f * (u - .094f));
    // Tidal rocks below the continuous shoulder of the cape.
    static constexpr V stacks[] = {{.064f, 3.077f, .013f}, {.136f, 2.93f, .02f},   {.37f, 2.724f, .027f},
                                   {.48f, 2.614f, .018f},  {.598f, 2.530f, .035f}, {.721f, 2.33f, .016f},
                                   {.849f, 2.39f, .031f}};
    for (V p : stacks)
        h = fmaxf(h, p.z - .39f * fabsf(t - p.y) - .74f * fabsf(u - p.x));
    if (h < -.048f) return h;
    return h + ranges::rock(x * 17.6f, t * 13.2f, 7) * .067f;
}

V volcanic(const ranges::Range &f, int i, int j, V n, float ao) {
    float x = f.xAt(i), z = f.z[j], h = f.grid[j * f.nx + i].h;
    float sunShade = f.visibility(i, j, h);
    float direct = sat(dot(n, norm(V(-.425f, .18f, 1))) + .062f) * sunShade;
    V c = DARKER_BACKGROUND * .35f + LIGHTER_BACKGROUND * ((.21f + .51f * ao) * (.37f + .63f * n.y));
    c += ORANGE * ((.56f + .47f * ao) * sq(direct));
    V v = norm(V(x, h - eye / z, 1));
    V r = refl(v, n);
    float spec = sm(.873f, .955f, dot(r, norm(V(sun.sx, .156f, 1))));
    c += YELLOW * spec * sunShade * (.12f + .4f * sm(.031f, .002f, h));
    float haze = 1 - expf(-.0044f * z);
    return mix(c, mix(SELECTION * .81f, RED * .48f, expf(-sq((x - sun.sx) * 1.7f))), haze);
}
void growTrees() {
    palms.init(eye);
    auto palm = [](int id, float x, float size, float lean, float curve) {
        float t = ridge(x), z = expf(t);
        float y = fmaxf(land(x, t) - .006f, .001f);
        palms.tree(id, V(x, y, 1) * z, z * size, lean, curve);
    };
    palm(95, .671f, .339f, -.372f, -.338f);
    palm(312, .703f, .148f, .019f, .26f);
    palm(27, .887f, .364f, -.163f, .092f);
    palm(42, .433f, .209f, -.25f, -.361f);
    palm(24, .456f, .143f, .129f, .241f);
    palm(39, .289f, .109f, -.431f, -.31f);
    palm(84, .330f, .077f, -.06f, -.25f);
    for (int i = 0; i < 83; i++) {
        float x = .19f + .789f * hash(i, 5);
        palm(253 + i, x, .009f + .032f * hash(i, 6), hash(i, 8) - .55f, hash(i, 102) - .5f);
    }
}

// At close range the parallax of an individual wave exceeds the angular
// size of the small tidal rocks. Trace the reflected ray from that wave
// against cross sections of the same seabed, uniformly spaced in 1/Z.
struct Soundings {
    static constexpr int rows = 256, cols = 3584;
    static constexpr float nearInv = .133f, farInv = .025f, step = (nearInv - farInv) / rows;
    std::vector<float> level;
    void chart() {
        level.resize(cols * rows);
#pragma omp parallel for schedule(dynamic, 2)
        for (int j = 0; j < rows; j++) {
            float t = -logf(nearInv - j * step);
            for (int i = 0; i < cols; i++)
                level[j * cols + i] = land(i * 1.09f / cols, t);
        }
    }
    bool trace(float x, float z, float u, float y, V &light) const {
        if (z >= 1 / farInv || fmaxf(x, u) < .001f) return false;
        int k = std::max(0, int((nearInv - 1 / z) / step) + 1);
        float pitch = fmaxf(.0015f, y);
        for (; k < rows; k++) {
            float iz = nearInv - k * step;
            float dist = 1 - z * iz;
            float h = pitch * dist;
            if (h > .224f) break;
            float screen = mix(x, u, dist), section = screen * (cols / 1.09f);
            int i = int(section);
            if (i < 0 || i >= cols - 1) continue;
            float a = level[k * cols + i], b = level[k * cols + i + 1];
            if (mix(a, b, section - i) < h) continue;
            V shade;
            float depth;
            if (!reef.direct[reef.index(screen)].sample(h - eye * iz, shade, depth)) shade = BACKGROUND;
            light = shade * .83f + DARKER_BACKGROUND * .17f;
            return true;
        }
        return false;
    }
};
Soundings spit;

struct Mode {
    float k, kx, kz, phase, amp;
};
static Mode waves[27];
void spectrum() {
    for (int i = 0; i < 27; i++) {
        float k = .66f * expf(.211f * i + .16f * hash(205, i));
        float dir = (hash(58, i) - .5f) * 1.64f + .117f;
        float a = (.0117f + .011f * hash(91, i)) * expf(-.0108f * i) * sm(-4, 8, i);
        waves[i] = {k, sinf(dir) * k, cosf(dir) * k, TAU * hash(i + 345), a / k};
    }
}
// Find the intersection with the swell before adding the smaller waves.
// Waves too short for the projected footprint lose contrast continuously.
V water(float x, float a) {
    a = fmaxf(a, .00002f);
    float z = eye / a;
    float far = sm(.057f, .198f, a);
    if (far > 0)
        for (int step = 0; step < 3; step++) {
            float lift = 0;
            for (int k = 0; k < 8; k++) {
                const Mode &m = waves[k];
                lift += m.amp * sinf((m.kx * x + m.kz) * z + m.phase);
            }
            z = (eye - lift * far) / a;
        }
    float X = z * x;
    float footprint = z * pixel / a;
    float dx = 0, dz = 0;
    for (const Mode &m : waves) {
        float weight = sm(5.35f, .74f, m.k * footprint);
        if (weight == 0) break;
        float phase = m.kx * X + m.kz * z + m.phase;
        float slope = m.amp * weight * cosf(phase) * (1 + .26f * sinf(phase));
        dx += slope * m.kx;
        dz += slope * m.kz;
    }
    float farRipples = sm(.077f, .012f, a);
    if (farRipples > 0) {
        // At the horizon replace unresolved capillary waves with
        // the visible envelope of longer interference crests.
        float f = n2(x * 25.4f + a * 13, a * 483) + .54f * n2(x * 52, a * 862);
        float envelope = farRipples * sm(.0003f, .017f, a);
        dz += .035f * (f - .77f) * envelope;
        dx += .021f * (n2(x * 31, a * 695) - .5f) * envelope;
    }
    V n = norm(V(-dx, 1, -dz));
    V inc = norm(V(x, -a, 1));
    V r = refl(inc, n);
    float spread = fract((sampleIndex + .5f) * .618034f) - .5f;
    float y = fabsf(r.y / r.z + spread * (.003f + .015f * sm(.04f, .31f, a)));
    float u = r.x / r.z;
    // Correct the mirror projection for the distance between the
    // displaced water sample and the profile of the headland.
    float shore = 1.f / mix(1.f / 239, expf(-ridge(x)), sm(-.045f, .169f, x));
    float ratio = fminf(z / shore, .91f);
    float uy = mix(y, a, ratio);
    float ux = mix(u, x, ratio);
    V reflected;
    float iz = 0;
    bool hit = spit.trace(x, z, u, y, reflected);
    if (!hit) {
        bool grove = palms.reflection.ray(ux, uy, reflected, iz);
        hit = grove && iz * z < 1;
        if (!hit && ux < .16f) {
            hit = reef.mirror[reef.index(ux)].sample(uy, reflected, iz) && iz * z < 1 && iz < .024f;
        }
    }
    if (!hit) reflected = sky(u, y + sun.base, true);
    float fresnel = .023f + .977f * powf(sat(1 + dot(n, inc)), 5);
    float shade = .4f + .6f * sm(-.02f, .068f, r.y);
    float trans = expf(-z * .0017f);
    V ocean = mix(BACKGROUND * .63f, GREEN * .108f, sat(.51f - dz * 4));
    V c = mix(ocean, reflected, fresnel * shade);
    // The sky above the cape illuminates the windward side of the
    // capillary crests even when their main reflection is in shadow.
    float crest = sm(.012f, .111f, dz + .34f * dx);
    float fill = .048f * sm(.17f, .4f, a) + (hit ? .036f : 0.f);
    c += mix(SELECTION, CYAN, .24f) * (fill * (.17f + .83f * crest));
    if (x > -.12f && a > .033f && a < .229f) {
        float t = logf(eye / a);
        float shelf = land(x, t);
        float edge = fmaxf(0, -shelf);
        float foam = n2(X * 1.7f, z * 5.7f) + .54f * n2(X * 9, z * 32);
        float penumbra = sm(.026f, .0001f, edge);
        float wash = sm(.017f, .001f, edge) * sm(.69f, 1.21f, foam);
        c = mix(c, DARK_BACKGROUND + SELECTION * (.015f + .06f * crest), penumbra * .725f);
        float lip = expf(-edge * 325) * foam * (.46f + 1.12f * crest);
        c += mix(CYAN, ORANGE, .64f) * (.116f * wash + .066f * lip);
    }
    V horizon = mix(sun.air(x, sun.base) * .35f, sky(x, sun.base, true) * .64f, sm(.008f, .0002f, a));
    return mix(horizon, c, trans);
}
} // namespace sea

void setup() {
    using namespace sea;
    reef.build(-1.12f, 1.12f, 3.82f, 420, eye, 0, .157f, .123f, land, volcanic);
    spit.chart();
    growTrees();
    spectrum();
}
V scene(float x, float y) {
    using namespace sea;
    float a = y - sun.base;
    V c;
    float iz = 0;
    bool hit = reef.direct[reef.index(x)].sample(a, c, iz);
    if (palms.canopy.ray(x, a, c, iz)) hit = true;
    if (hit) return c;
    return a >= 0 ? sky(x, y, false) : water(x, -a);
}
