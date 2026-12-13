// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace route {
constexpr float eye = 1.82f, lens = 1.15f, skyline = -.196f;
inline float centre(float z) { return .206f * z - 1.33f; }
inline float grade(float z) {
    return .117f * z - .0027f * sq(fmaxf(z - 32, 0)) * sm(32, 38, z) * (1 - sm(52, 150, z)) -
           .16f * fmaxf(z - 52, 0);
}
// Intersect two sets of inclined cleavage planes. Restricting each
// triangle to its own half-cell keeps the fragments joined at the base.
float cleavage(float a, float b) {
    int i = int(floorf(a)), j = int(floorf(b));
    float u = a - i, v = b - j;
    int s = hash(i + 23, j) > .5f ? -1 : 1;
    if (s < 0) {
        ++i;
        u = 1 - u;
    }
    float m = hash(i + s, j), n = hash(i, j + 1);
    if (u + v < 1) return m * u + n * v + hash(i, j) * (1 - u - v);
    return m * (1 - v) + n * (1 - u) + hash(i + s, j + 1) * (u + v - 1);
}

float elevation(float x, float z) {
    float d = fabsf(x - centre(z));
    float h = grade(z);
    if (d < 4.35f && z < 145) return h;
    // Grit and detached scree give way to blocks on the upper slopes.
    float m = n2(x * .022f + 1, z * .022f + 2);
    float block = fabsf(2 * n2(.087f * x + .035f * z, .094f * z) - 1);
    float chips = n2(x * .74f + z * .43f, z * .74f - x * .43f);
    float shear = n2(.023f * x - .07f * z, .09f * z) * 3;
    float facets = .115f * fabsf(.87f - 2 * n2(.12f * x + shear * .31f, .078f * z));
    float bank =
        .55f * (m - .62f) + .19f * (.55f - block) + .16f * (n2(x * .35f, z * .30f) - .45f) - facets;
    float stone = 0;
    if (z < 145) {
        float a = cleavage(x * 2.49f + .63f * z, z * 2.78f - x * 1.11f);
        float b = cleavage(6.81f * z - 3.31f * x, 6.4f * x + 3.28f * z);
        stone = .12f * chips + .047f * sm(.56f, .78f, n2(x * 4, z * 5)) + .118f * a + .044f * b +
                .018f * n2(x * 13, z * 13);
    }
    float skirt = (.16f * (d - 4.35f) + 7.5f * sm(4.35f, 14.f, d)) * bank - .75f;
    float scale = .075f + .168f * sm(.06f, .90f, fabsf(d / z));
    float warp = 11 * n2(x * .018f, z * .019f) + 3 * n2(x * .046f, z * .051f);
    float r = 1 - fabsf(2 * n2((x + warp) * .008f, z * .006f) - 1);
    float face = x * .0018f + warp * .0024f;
    float buttress = fabsf(2 * n2(face * 14 + warp * .062f, z * .005f) - 1);
    float rock = .44f + .28f * sq(r) + .19f * m + .33f * n2(face * 5 + 12, z * .004f) + .25f * buttress;
    float talus = fabsf(2 * n2(x * .091f, z * .042f) - 1) + .42f * n2(x * .15f, z * .17f);
    float tooth = fabsf(2 * n2(x * .051f + 1.73f * talus, z * .027f + face * 12) - 1);
    float peaks = sm(62, 260, z) * z * scale *
                  (rock + .17f * n2(face * 39, z * .021f) + .072f * n2(face * 113, z * .036f) +
                   .063f * talus + .094f * tooth);
    float mountain = mix(h, 0, sm(52, 150, z)) + peaks;
    if (z > 82 && z < 560) {
        float breakage = cleavage((x + warp) * .18f + z * .041f, z * .132f - x * .068f);
        float banked = cleavage(x * .324f - z * .155f, z * .353f + x * .073f);
        float slope = sm(82, 132, z) * sm(560, 245, z);
        mountain += slope * z * (.014f * (breakage - .50f) + .0054f * (banked - .51f));
    }
    return mix(h + sat((d - 4.35f) * 3) * stone + sm(4.35f, 7, d) * skirt, mountain, sm(82, 145, z));
}
} // namespace route
#include "road.h"

namespace orbit {
const V primarySun = norm(V(-.79f, -.49f, -.64f));
const V companionSun = norm(V(-.81f, -.29f, -1.18f));

V lunarSurface(V p, int seed) {
    const V sun = seed ? companionSun : primarySun;
    // Use stereographic coordinates for round crater bowls. Derivatives
    // in the local basis preserve the elliptical foreshortening at the limb.
    float u = p.x / (1 + p.z), v = p.y / (1 + p.z);
    V rock = seed ? V(p.y, p.z, -p.x) : p;
    float rubble = n3(rock * 14) + .44f * n3(rock * 39) + .23f * n3(rock * 119) + .14f * n3(rock * 310);
    float basin = .67f * n3(5 * rock) + .33f * rubble;
    float rough = .05f + .2f * sm(.48f, .8f, basin);
    V tu = V(1, 0, 0) - u * (p + V(0, 0, 1)), tv = V(0, 1, 0) - v * (p + V(0, 0, 1));
    V bump = rough * (V(n3(p * 126), n3(p * 147), n3(p * 171)) - .5f);
    float cavity = 1;
    for (int j = 0; j < 6; j++) {
        float m = 3.7f * powf(1.91f, j);
        float a = (u * cosf(j * 2.1f) - v * sinf(j * 2.1f)) * m + 11 * j + seed,
              b = (v * cosf(j * 2.1f) + u * sinf(j * 2.1f)) * m + 8 * j - seed;
        int ia = floorf(a), ib = floorf(b);
        if (hash(ia + 725, ib) > .52f) continue;
        float px = a - ia - .22f - .56f * hash(ia, ib), py = b - ib - .22f - .56f * hash(ia + 87, ib);
        float r = .048f + .157f * hash(ia, ib + 27);
        float d = sqrtf(px * px + py * py) / r;
        if (d > 1.4f) continue;
        float h = sm(1.35f, 1, d) * sm(.38f, .84f, d);
        float k = .52f * h * (sm(.97f, 1.14f, d) * 1.54f - 1);
        bump += (k / r) * (tu * (px * cosf(j * 2.1f) + py * sinf(j * 2.1f)) +
                           tv * (py * cosf(j * 2.1f) - px * sinf(j * 2.1f)));
        float occlusion = .48f - .22f * sm(2, 5, j);
        cavity *= 1 - occlusion * sm(1.01f, .56f, d);
    }
    V normal = norm(p + bump);
    // Rock highlands, iron-rich plains and a spray of ejecta. The
    // radial streaks all come from one impact on the larger moon.
    float highlands = sm(.44f, .9f, basin);
    float ash = 0;
    if (!seed) {
        V crater = norm(V(-.29f, -.71f, .64f));
        V p1 = norm(cross(crater, V(1, 0, 0)));
        V p2 = cross(crater, p1);
        V ray = norm(p - crater * dot(crater, p));
        float f = dot(p1, ray), g = dot(p2, ray);
        float r = len(p - crater);
        float dust = .54f * n2(13 * f, 13 * g) + .29f * n2(33 * f, 33 * g) + .17f * n2(76 * f, 76 * g);
        ash = sm(.32f, .80f, dust) * (.24f + .76f * sm(.49f, .034f, r)) + .31f * expf(-r * 9);
        ash *= sm(.94f, .14f, r);
    }
    float incidence = dot(p, sun);
    float direct = sm(-.094f, .161f, incidence) * powf(sat(dot(normal, sun)), .65f);
    float rim = powf(1 - p.z, 3);
    float albedo = .27f + .53f * highlands + .45f * rubble + .49f * ash;
    float shadowLight = sat(dot(normal, norm(V(.71f, .38f, .28f))));
    V cold = DARK_BACKGROUND * .69f + GREEN * (.014f + .066f * shadowLight) + CYAN * .06f * rim;
    V dawn = mix(RED, ORANGE, sm(-.11f, .40f, incidence));
    if (seed) {
        dawn = mix(RED, YELLOW, sm(-.03f, .72f, incidence));
        cold = mix(DARK_BACKGROUND, GREEN * .031f, .58f) + CYAN * .042f * rim;
        albedo = .88f + .63f * sm(.45f, .68f, basin);
    }
    V stone = mix(dawn, FOREGROUND, sat((seed ? .03f : .13f) + .71f * incidence)) * direct * 1.82f;
    V air = (.44f * YELLOW + .61f * FOREGROUND) * (rim * sm(-.52f, .73f, incidence));
    return (cold + stone) * cavity * albedo + air;
}

struct Moon {
    float x, y, r;
    int seed;
};
constexpr Moon primary{.318f, .161f, .191f, 0}, companion{.614f, .291f, .056f, 142};

V moon(float x, float y, V sky) {
    for (Moon m : {primary, companion}) {
        V uv = {(x - m.x) / m.r, (y - m.y) / m.r, 0};
        float r2 = dot(uv, uv);
        if (r2 > 6.5f) continue;
        if (r2 <= 1) return lunarSurface(uv + V(0, 0, sqrtf(1 - r2)), m.seed);
        float glow = expf(-10 * (sqrtf(r2) - 1));
        float hot = sm(-.55f, .79f, dot(uv, m.seed ? companionSun : primarySun));
        sky += glow * (GREEN * .042f + hot * ORANGE * (.22f + .76f * sq(sq(glow))));
    }
    return sky;
}

// Magnetic field lines converge at a common vanishing point. Rasterize
// ionization profiles along those lines in a sheared coordinate system,
// integrating the overlapping folds before projection onto the film.
struct Aurora {
    static constexpr float zenithX = .412f, zenithY = 2.36f, left = -1.48f, bottom = -.16f;
    int nx, ny;
    float res, along;
    struct Beam {
        float foot, depth, strength, scale, bottomWidth;
    };
    std::vector<V> emission;
    std::vector<std::vector<Beam>> rays;
    float dip(float x, float y) const {
        // A slight bend with increasing altitude lets the highest
        // filaments sweep above the nearer curtain.
        return zenithX + (x - zenithX) / (1 - y / zenithY) - .336f * sq(y - .176f);
    }
    void ribbon(const V *path, int count, int seed) {
        // Path coordinates give azimuth, elevation of the field line
        // at 100 km, and deposited energy. Cardinal tangents let the
        // curtains fold back over themselves without a hard join.
        // Keep the projected knot spacing below the narrowest beam width.
        int steps = std::clamp(int(res * .88f), 700, 1440);
        for (int i = 1; i + 2 < count; i++) {
            V a = path[i], b = path[i + 1], m = (b - path[i - 1]) * .5f, n = (path[i + 2] - a) * .5f;
            for (int j = 0; j < steps; j++) {
                float t = (j + .5f) / steps, p = i + t;
                V pos = (a * (1 + 2 * t) + m * t) * sq(1 - t) + (b * (3 - 2 * t) - n * (1 - t)) * sq(t);
                float turbulence = .018f * (n2(p * 3, seed) - .5f) + .007f * (n2(p * 8, seed + 7) - .5f) +
                                   .0024f * (n2(p * 26, seed + 19) - .5f) +
                                   .0009f * (n2(p * 64, seed + 2) - .5f);
                pos.y += turbulence;
                float power = .37f * n2(p * 13, seed) + .26f * n2(p * 41, seed) + .22f * n2(p * 106, seed) +
                              .15f * n2(p * 258, seed);
                float altitude = .58f + .89f * n2(p * 4, seed + 9) + .17f * n2(p * 32, seed - 8);
                float x = dip(pos.x, pos.y);
                V d = 6 * t * (1 - t) * (b - a) + (1 - 4 * t + 3 * sq(t)) * m + (3 * sq(t) - 2 * t) * n;
                float w = 1 - pos.y / zenithY;
                float across =
                    d.x / w + (pos.x - zenithX) * d.y / (zenithY * w * w) - .672f * (pos.y - .176f) * d.y;
                float turn = sm(.151f, .005f, fabsf(across));
                float speed = sqrtf(sq(d.x) + sq(.47f * d.y));
                float spread = (.00079f + .00172f * n2(p * 8, seed - 5)) * (.56f + pos.y * 2);
                // Foreshortened folds catch particles from a wider swath
                // of the field. Widen these filaments at constant energy.
                spread += .012f * turn;
                float energy = (.36f + power * power * 3.33f) * pos.z * speed / (steps * spread * 1.77245f);
                float edge = 1 / (.46f + .69f * n2(p * 3, seed + 37));
                int k0 = std::max(0, int((x - left - spread * 3) * res));
                int k1 = std::min(nx - 1, int((x - left + spread * 3) * res));
                for (int k = k0; k <= k1; k++) {
                    float weight = expf(-sq((left + k / res - x) / spread));
                    rays[k].push_back(
                        {pos.y, 1 / (pos.y - route::skyline), energy * weight, altitude, edge});
                }
            }
        }
    }
    void build() {
        res = height * 1.47f;
        // Profiles vary more slowly up field lines than across them.
        along = fminf(res, height * .82f + 360);
        nx = int(2.74f * res) + 2;
        ny = int(.74f * along) + 2;
        emission.resize(nx * ny);
        rays.resize(nx);
        constexpr V near[] = {{-1.29f, .33f, 0},      {-1.04f, .169f, .083f}, {-.804f, .270f, .237f},
                              {-.607f, .318f, .361f}, {-.401f, .238f, .29f},  {-.366f, .173f, .247f},
                              {-.544f, .202f, .216f}, {-.317f, .123f, .391f}, {-.119f, .121f, .257f},
                              {-.025f, .061f, .278f}, {-.148f, .067f, .122f}, {.022f, .009f, .159f},
                              {.161f, -.021f, .075f}, {.321f, -.075f, 0},     {.72f, -.11f, 0}};
        constexpr V far[] = {{-1.39f, .21f, 0},      {-1.06f, .17f, .083f},  {-.734f, .178f, .127f},
                             {-.529f, .116f, .072f}, {-.353f, .05f, .09f},   {-.127f, .039f, .156f},
                             {-.016f, .009f, .13f},  {-.116f, .004f, .076f}, {.067f, -.026f, .086f},
                             {.266f, -.055f, .023f}, {.52f, -.1f, 0},        {.74f, -.1f, 0}};
        ribbon(near, std::size(near), 51);
        ribbon(far, std::size(far), 177);
#pragma omp parallel for schedule(dynamic, 8)
        for (int i = 0; i < nx; i++) {
            for (const Beam &b : rays[i]) {
                int base = std::max(0, int((b.foot - .068f - bottom) * along));
                for (int j = base; j < ny; j++) {
                    float y = bottom + j / along;
                    float h = (y - b.foot) * b.depth / (1 - y / zenithY);
                    float flux =
                        sm(-.023f, .049f, h * b.bottomWidth) * expf(-3.84f * fmaxf(0, h - .052f) / b.scale);
                    float corona = expf(-sq((h - .046f) * b.bottomWidth / .056f));
                    float line = expf(-sq((h - .024f) * b.bottomWidth / .027f));
                    emission[i * ny + j] += (GREEN * (flux * 1.23f) + CYAN * (flux * corona * .27f) +
                                             FOREGROUND * (.071f * line) + BLUE * (corona * .23f)) *
                                            (b.strength);
                }
            }
        }
        rays.clear();
        // The lower-energy component excites adjacent field lines.
        // Convolve along isohypses rather than across the arc itself.
        int stride = std::max(1, int(res * .0026f));
#pragma omp parallel
        {
            std::vector<V> column(nx);
#pragma omp for schedule(dynamic, 16)
            for (int j = 0; j < ny; j++) {
                for (int i = 0; i < nx; i++)
                    column[i] = emission[i * ny + j];
                for (int i = 0; i < nx; i++) {
                    V diffuse;
                    for (int k = -8; k <= 8; k++)
                        diffuse += column[std::clamp(i + k * stride, 0, nx - 1)] * (9 - abs(k));
                    emission[i * ny + j] = .55f * column[i] + diffuse * (.54f / 81);
                }
            }
        }
    }
    V light(float x, float y) const {
        float u = (dip(x, y) - left) * res, v = (y - bottom) * along;
        int i = int(u), j = int(v);
        if (i < 0 || i >= nx - 1 || j < 0 || j >= ny - 1) return {};
        auto p = &emission[i * ny + j];
        return mix(mix(p[0], p[1], v - j), mix(p[ny], p[ny + 1], v - j), u - i);
    }
};
Aurora aurora;

struct Pinpoint {
    float x, y, size, flux;
    V color;
};
constexpr int tiles = 240;
std::vector<Pinpoint> clusters[tiles][2 * tiles];
void clusterStars() {
    for (int i = 0; i < 218000; i++) {
        float x = 2 * hash(i, 43) - 1, y = hash(i, 27) - .5f;
        float core = .000109f + .000146f * hash(i, 87);
        float size = sq(core) + .13f * sq(pixel);
        float flux = sq(hash(i, 237)) * sq(core) / size;
        Pinpoint star{x, y, size, flux, mix(CYAN, FOREGROUND, hash(i, 433))};
        float r = sqrtf(size) * 2.9f;
        for (int j = int(tiles * (y + .5f - r)); j <= int(tiles * (y + .5f + r)); j++)
            for (int k = int(tiles * (x + 1 - r)); k <= int(tiles * (x + 1 + r)); k++)
                if (k >= 0 && j >= 0 && k < 2 * tiles && j < tiles) clusters[j][k].push_back(star);
    }
}
V galacticDust(float x, float y) {
    float a = x * .78f - y * .63f, b = .63f * x + .78f * y - .221f;
    b += .038f * sinf(7 * a) + .041f * n2(x * 8, y * 8);
    float band = expf(-sq(b / .109f) - sq((a + .32f) / .38f)) * sm(.182f, -.065f, x);
    V c = .33f * BACKGROUND;
    if (band > .002f) {
        float q = .53f * n2(a * 7, b * 7) + .32f * n2(x * 13, y * 13) + .15f * n2(a * 32, b * 32);
        float grain = .35f * n2(a * 77, b * 77) + .31f * n2(x * 142, y * 142) + .34f * n2(a * 387, b * 387);
        float dust = .58f * n2(a * 15 + q * .6f, b * 19) + .30f * n2(x * 37, y * 37) + .12f * grain;
        float gas = (.24f + .76f * q) * (.28f + .75f * grain);
        float fil = b + .135f * (.5f - q) - .044f * (.5f - dust) - .009f * (.5f - grain);
        float lane = 1 - .73f * sm(.14f, .64f, dust) * expf(-sq(fil / (.016f + .044f * q)));
        lane *= 1 - .67f * expf(-sq((fil + .05f * dust) / .009f)) * sm(.18f, .65f, grain);
        c += mix(GREEN, CYAN, .53f * sq(q)) * gas * lane * band * .46f;
        c += FOREGROUND * .041f * lane * band * expf(-sq(fil / .049f));
        for (auto &s : clusters[int((y + .5f) * tiles)][int((x + 1) * tiles)]) {
            float d = sq(x - s.x) + sq(y - s.y);
            if (d < 8 * s.size) c += s.color * (s.flux * expf(-d / s.size) * band * lane * 1.48f);
        }
    }
    return c + stars(x, y) * .83f;
}

V sky(float x, float y) {
    V c = moon(x, y, galacticDust(x, y));
    V curtain = aurora.light(x, y);
    c += curtain / (1 + .76f * curtain);
    float t = fmaxf(y + .097f, 0), opacity = expf(-t * 14);
    c = mix(c, GREEN * .7f, opacity * .94f);
    c += expf(-sq((x - .16f) / .28f) - sq(t / .066f)) * (ORANGE * .61f + FOREGROUND * .36f);
    return c;
}

V surface(route::Hit h) {
    V p = h.p;
    float z = p.z;
    float u = p.x - route::centre(z);
    float d = fabsf(u);
    float g = route::grit(p.x, z, z * pixel / route::lens);
    if (d < 4.28f && z < 98) {
        float stripe = n2(p.x * 2, z * 2) + .48f * n2(p.x * 10, z * 10);
        float oil = n2(p.x * 1.45f, z * .42f);
        float lo = sm(.29f, .08f, fabsf(fabsf(d - 1.8f) - .81f - .08f * oil));
        float beam = expf(-sq((u / z - .048f) / (.087f + .06f * oil)));
        V base = mix(BACKGROUND, LIGHTER_BACKGROUND, .55f + g) * (.57f + .32f * oil);
        base += mix(GREEN, CYAN, .21f) * (.077f + .084f * g) * (1 - lo * (.27f + .19f * oil));
        base += (.069f * CYAN + ORANGE * .09f) * beam * (.67f + .48f * oil + g * 1.73f);
        float rx = p.x / z * route::lens, ry = route::eye / z * route::lens - .058f;
        float alpha = .033f + .064f * oil;
        float phi = 2.4f * sampleIndex;
        float r = sqrtf((sampleIndex + .5f) / samples) * alpha;
        rx += .055f * (oil - .5f) + r * cosf(phi);
        ry += .044f * g + .74f * r * sinf(phi);
        V veil = aurora.light(rx, ry);
        V uv = {(rx - primary.x) / primary.r, (ry - primary.y) / primary.r, 0};
        uv.z = sqrtf(sat(1 - dot(uv, uv)));
        V lunar =
            ORANGE * (sm(1.46f, .82f, dot(uv, uv) - uv.z * uv.z) * sm(-.23f, .64f, dot(uv, primarySun)));
        base += (veil * .82f + lunar * .35f) * ((.19f + .24f * oil) * sat(.65f + g));
        float lineWidth = .077f + stripe * .015f + g * .022f;
        if (fabsf(d - .16f) < lineWidth || fabsf(d - 3.74f) < lineWidth) {
            float worn = sm(.05f, .34f, n2(p.x * 18, z * 15) + .47f * g);
            base += (d < 1 ? ORANGE * .59f : CYAN * .46f) * sat(.64f + 1.07f * g + .24f * stripe) *
                    (.37f + .63f * worn);
        }
        float seam = fabsf(fract((z + .2f * u + .048f * n2(p.x * 8, z * 8) + .12f * oil) / 7.1f) - .04f);
        base *= 1 - .49f * sm(.0032f, .0004f, seam) * (.45f + .55f * oil);
        if (fabsf(d - 3.99f) < .105f && fract(z * 1.78f) < .5f) base *= .65f;
        if (d < .11f) {
            float stud = 5 * fract(z / 5) - 2.5f;
            float edge = fmaxf(d, fmaxf(fabsf(stud), .619f * (d + fabsf(stud))));
            base *= 1 - .69f * sm(.094f, .059f, edge);
            if (edge < .063f) {
                base = DARKER_BACKGROUND + .029f * CYAN;
                if (edge > .049f) {
                    float side = sat(.52f + .38f * u / .063f + .26f * stud / .063f);
                    base += CYAN * (.14f * side);
                } else if (stud < -.018f)
                    base += ORANGE * (1.28f + 2.1f * sm(.048f, .027f, d));
                else
                    base += mix(GREEN, ORANGE, sm(-.018f, .051f, stud)) * .12f;
            }
        }
        if (d > 4.03f) base *= .54f + .48f * oil + .42f * g;
        if (d > 3.87f) {
            float post = fract((z - 2) / 6) - .5f;
            base *= 1 - .93f * expf(-sq((d - 4.23f) / .14f) - sq(post / .034f));
        }
        return base;
    }
    V strataCoord = p / (.75f + .0012f * z);
    float flake = n3(strataCoord * .82f), seam = n3(strataCoord * 2.73f), shard = n3(strataCoord * 6.14f);
    V chipped = norm(h.normal + .39f * (V(flake, seam, shard) - .50f));
    if (z < 60) {
        float lode = n3(p * 27.6f) - .5f;
        V tangent = V(seam, flake, shard) - .5f;
        chipped = norm(chipped + tangent * (.78f * sm(60, 16, z) * lode));
        g += .48f * sm(60, 16, z) * lode;
    }
    float k = sat(dot(chipped, norm(V(.34f, .24f, 1))));
    float light = sq(k) * h.ao;
    float sunward = sm(.25f, .92f, dot(chipped, norm(V(-u / z, .18f, .55f))));
    V rock =
        BACKGROUND * (.29f + .38f * h.ao) + GREEN * .077f * sat(h.normal.y) * h.ao + CYAN * .09f * light;
    rock += ORANGE * .25f * sq(light) * expf(-sq(u / (.72f * z))) + CYAN * .091f * sunward * h.ao;
    rock += GREEN * (.14f * h.ao * sat(dot(chipped, norm(V(-.64f, .54f, .32f)))));
    float strata = sm(.32f, .71f, .53f * flake + .31f * seam + .16f * shard);
    return rock * (.53f + .29f * shard + g * .46f + .53f * strata);
}
} // namespace orbit

void setup() {
    using namespace route;
    orbit::aurora.build();
    orbit::clusterStars();
    survey(2.1f, 1200);
    for (float side : {-1.f, 1.f}) {
        for (float z = 5; z < 77; z += 6) {
            V p = {centre(z) + side * 4.23f, grade(z), z};
            V top = p + V(0, .76f, 0);
            stem(p, top, .061f, .045f, DARK_BACKGROUND, -.41f);
            stem(p, p + V(0, .116f, 0), .081f, .072f, BACKGROUND, -.54f);
            stem(top - V(0, .21f, 0), top, .057f, .057f, CYAN * .26f, -.86f);
            stem(top - V(0, .15f, .045f), top - V(0, .042f, .045f), .048f, .048f, DARKER_BACKGROUND);
            stem(top - V(0, .13f, .085f), top - V(0, .065f, .085f), .03f, .03f,
                 side > 0 ? ORANGE * 3 : CYAN * 2);
            stem(top - V(0, .191f, .052f), top - V(0, .191f, .052f), .012f, .012f, BACKGROUND);
            stem(p + V(0, .125f, -.07f), p + V(0, .125f, -.07f), .014f, .014f, MUTED * .34f);
        }
    }
}

V scene(float x, float y) {
    using namespace route;
    Hit h;
    bool land = trace(x, y, h);
    float depth = land ? h.p.z : 1e6f;
    V c;
    if (!details(x, y, depth, c)) {
        if (!land) return orbit::sky(x, y);
        c = orbit::surface(h);
    }
    float fog = 1 - expf(-.00187f * depth);
    V scatter = mix(GREEN, CYAN, .28f) * (.28f + depth * .00021f);
    scatter += ORANGE * .64f * expf(-sq((x - .16f) / .28f) - sq((y + .09f) / .066f));
    return mix(c, scatter, fog);
}
