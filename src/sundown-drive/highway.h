// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

namespace route {
constexpr float eye = 22, lens = 1.08f, skyline = .096f;
struct Waypoint {
    float z, x, slope;
};
constexpr Waypoint road[] = {{0, -62, .86f},   {39, -23, 1.47f},  {70, 18.4f, .07f}, {127, -22, -.26f},
                             {176, -16, .52f}, {269, 32, .15f},   {358, 23, .11f},   {562, 110, .53f},
                             {982, 300, .35f}, {1700, 548, .46f}, {9000, 3100, .3f}};
constexpr float halfWidth = 4.55f;

inline float centre(float z) {
    int i = 0;
    while (i < 9 && z > road[i + 1].z)
        i++;
    Waypoint a = road[i], b = road[i + 1];
    float length = b.z - a.z, t = (z - a.z) / length;
    float u = 1 - t;
    return (a.x * (1 + 2 * t) + length * t * a.slope) * u * u +
           (b.x * (1 + 2 * u) - length * u * b.slope) * t * t;
}

inline float distance(float x, float z) {
    float m = (centre(z + .12f) - centre(z - .12f)) / .24f;
    return (x - centre(z)) / sqrtf(1 + sq(m));
}

struct Mesa {
    float x, z, width, depth, height;
};
constexpr Mesa mesas[] = {
    {-253, 453, 49, 54, 119},   {-217, 468, 25, 49, 106},  {-198, 475, 11, 18, 92},
    {-151, 569, 26, 43, 104},   {-108, 607, 9, 30, 86},    {-142, 583, 16, 31, 119},
    {-396, 505, 81, 78, 64},    {-11, 802, 64, 133, 39},   {40, 810, 32, 95, 52},
    {340, 612, 42, 92, 84},     {398, 715, 69, 63, 108},   {458, 688, 50, 58, 82},
    {490, 629, 14, 34, 48},     {397, 510, 35, 48, 54},    {-849, 1150, 240, 180, 132},
    {798, 1526, 134, 183, 172}, {657, 1405, 79, 115, 118}, {145, 1160, 43, 74, 69},
    {193, 1386, 58, 72, 61},    {280, 1430, 74, 121, 53}};
inline float buttes(float x, float z) {
    if (z < 221 || z > 2050) return 0;
    float highest = 0;
    for (auto &m : mesas) {
        float u = (x - m.x) / m.width, v = (z - m.z) / m.depth;
        if (fabsf(u) > 4 || fabsf(v) > 3.5f) continue;
        // Faulted sandstone cap with vertical joints and splayed talus.
        float radius = sqrtf(sqrtf(sq(sq(u + .17f * v)) + sq(sq(v - .18f * u))));
        float stria = .15f * n2(.067f * x, .059f * z) + .084f * n2(.196f * x, .191f * z) +
                      .06f * n2(.68f * x, .46f * z);
        float r = radius + .27f * n2(.025f * x, .019f * z) - stria;
        float ramp = sm(2.85f, 1.08f, r) * (.24f + .53f * stria);
        float wall = sm(1.91f, .93f, r) * .22f + .32f * sm(1.18f, .82f, r);
        float cap = .105f * sm(1.08f, .21f, r) + .053f * sm(.83f, .48f, r);
        float rock = (ramp + wall + cap) * (.94f + .083f * n2(.08f * x, .086f * z));
        highest = fmaxf(highest, rock * m.height);
    }
    return highest;
}

float elevation(float x, float z) {
    float d = fabsf(distance(x, z));
    if (d < halfWidth + .35f) return 0;
    float basin = n2(.017f * x + 21, .022f * z + 3);
    float ridges = n2(.072f * x + .014f * z, .043f * z - .021f * x);
    float pebbles = n2(x * .58f, z * .68f);
    float desert = 5 * (basin - .39f) + 2 * (ridges - .42f) + .41f * pebbles + .19f * n2(x * 2, z * 2);
    float canyon = 13 * sm(16, 81, d) * sm(164, 65, z) * (.32f + basin) * sm(27, 53, z);
    float foreground = sm(34, 18, z) * sm(-.23f, .69f, x / z) * (14.9f + basin + 1.47f * ridges);
    float slab = fabsf(2 * n2(x * 1.93f, z * 2.09f) - 1);
    float broken = sm(.38f, .72f, n2(x * 4.8f, z * 4.62f));
    foreground += sm(29, 17, z) * sm(.12f, .51f, x / z) *
                  (.27f * slab + .24f * pebbles + .12f * broken + .073f * n2(x * 9, z * 9));
    float backdrop = sm(619, 3000, z) * z *
                     (.005f + .056f * n2(.001f * x, .001f * z) + .024f * n2(.0029f * x, .0031f * z));
    return mix(-.21f * sm(halfWidth + .35f, halfWidth + 1.64f, d),
               desert + canyon + foreground + buttes(x, z) + backdrop, sm(halfWidth + .55f, 15, d)) *
           (.66f + .34f * sm(7, 17, z));
}

V ribbedStem(V pigment, float x, float y, float z, float a, float b, float radial, float flank) {
    V p(x * z / lens, eye + (y - skyline) * z / lens, z);
    float fibre = n3(p * 9);
    float rough = n3(p * 27);
    float transverse = sqrtf(fmaxf(0, 1 - flank * flank));
    float crown = sm(.33f, .82f, b) * sm(.19f, .52f, transverse - radial);
    float angle = 19 * atan2f(flank, mix(transverse, radial, crown)) + 1.5f * fibre + .52f * rough;
    float rib = .5f + .5f * cosf(angle);
    float sun = sm(-.22f, .95f, -a + .35f * b);
    float glow = sq(sun) * sm(.75f, .045f, radial);
    float cap = sm(.26f, .86f, b);
    V c = pigment * (.27f + .55f * fibre + .49f * sun + .31f * rough) * mix(.59f, 1.05f, rib);
    c += GREEN * (.018f * sq(rib) + .026f * cap) * (.55f + fibre);
    float areole = sm(.78f, .98f, rib) * sm(.59f, .85f, n3(p * 22));
    c += ORANGE * (areole * (.012f + .052f * sun));
    c += YELLOW * glow * (.16f + .29f * sq(rib)) * (.40f + .60f * n3(p * 32));
    return c;
}
} // namespace route
#define RIBBED_STEMS
#include "road.h"

namespace desert {
using namespace route;
constexpr float glowX = .287f;
inline float glow(float x) { return expf(-sq((x - glowX) / .32f)); }

// A low area light illuminates the ridge backs through the pass. From
// each vertex, find the visible fraction above the highest blocking slope.
static std::vector<float> sunset;
void shadowPass() {
    sunset.resize(grid.size());
    float light = (glowX - left) / (right - left) * nx;
#pragma omp parallel for
    for (int j = 0; j <= nz; j++) {
        float z = depths[j];
        for (int i = 0; i <= nx; i++) {
            int index = j * (nx + 1) + i;
            float slope = 0;
            for (int d = 2; j + d <= nz && d < nz / 2; d = 1 + int(d * 1.38f)) {
                float f = depths[j + d];
                float u = mix(i, light, 1 - z / f);
                int k = std::clamp(int(u), 0, nx - 1);
                auto *q = &grid[(j + d) * (nx + 1) + k];
                float blocker = mix(q[0].h, q[1].h, u - k);
                slope = fmaxf(slope, (blocker - grid[index].h) / (f - z));
                if (slope > .23f) break;
            }
            sunset[index] = sm(.23f, .014f, slope);
        }
    }
}
float sunlight(V p) {
    float a = (lens * p.x / p.z - left) * nx / (right - left);
    float b = nz * logf(p.z / 10) / logf(6400.f / 10);
    int i = std::clamp(int(a), 0, nx - 1), j = std::clamp(int(b), 0, nz - 1);
    float *q = &sunset[j * (nx + 1) + i];
    return mix(mix(q[0], q[1], a - i), mix(q[nx + 1], q[nx + 2], a - i), b - j);
}

// Bin plant roots in short strips so even a close crop can show the
// contact shade where the stem meets the ground.
struct Root {
    V p;
    float radius;
};
std::array<std::vector<Root>, 72> roots;
inline float rootShade(V p) {
    if (p.z >= 4 * roots.size()) return 1;
    float open = 1;
    for (const Root &r : roots[int(p.z * .25f)]) {
        V d = (p - r.p) / r.radius;
        if (dot(d, d) > 12) continue;
        float drop =
            .52f * expf(-dot(d, d)) + .25f * expf(-.32f * (sq(d.x - glowX * d.z) + sq(d.z + .71f)));
        open *= 1 - drop;
    }
    return open;
}

void cactus(float x, float z, float size, int seed) {
    V origin(x, elevation(x, z) - .09f, z);
    float radius = size * .086f;
    for (int i = int((z - 3.5f * radius) * .25f); i <= int((z + 3.5f * radius) * .25f); ++i)
        roots[i].push_back({origin + V(0, .09f, 0), radius});
    V pigment = mix(DARKER_BACKGROUND, GREEN, .016f + .047f * hash(seed));
    float lean = .115f * (hash(99, seed) - .5f);
    auto trunk = [&](float y) {
        return origin +
               V(size * (lean * y * y + .007f * sinf(y * 11)), size * y, .018f * size * sinf(y * 7));
    };
    auto stemWidth = [&](float t) {
        return size * mix(.041f, .024f, sm(.43f, 1.02f, t)) * (.96f + .09f * n2(seed, t * 20));
    };
    auto part = [&](V a, V b, float w, float e) {
        stem(a, b, w, e, pigment, 2);
        if (size / z < .09f) return;
        int count = 1 + int(169 * len(b - a) / size);
        V axis = norm(b - a), toward = norm(V(0, eye, 0) - a);
        V normal = norm(cross(toward, axis));
        for (int i = 0; i < count; i++) {
            float t = hash(seed + i, int(143 * b.y));
            float s = i % 2 ? 1 : -1, d = mix(w, e, t);
            V p = mix(a, b, t) + d * (s * .79f * normal + .49f * toward);
            for (int j = -1; j <= 1; j++) {
                float scale = .15f + .12f * hash(i + j * 313, seed + 4);
                V q = p + d * (axis * (.17f * j) + s * scale * normal + .055f * toward);
                V thorn = s < 0 ? YELLOW * (.084f + .18f * hash(i, seed + j)) : DARK_BACKGROUND;
                stem(p, q, .023f * d, .002f * d, thorn);
            }
        }
    };
    for (int i = 0; i < 26; i++) {
        float a = i / 26.f, b = (i + 1) / 26.f;
        part(trunk(a), trunk(b), stemWidth(a), stemWidth(b));
    }
    int count = 2 + (hash(9, seed) > .42f);
    for (int j = 0; j < count; j++) {
        float side = (j % 2 ? 1 : -1) * (seed == 101 ? -1 : 1);
        float base = .24f + .25f * hash(j, seed) + .15f * j;
        float k = .12f + .073f * hash(seed + 2, j);
        float stop = base + k + .128f + .108f * hash(seed + 83, j);
        float angle = .4f * hash(j, seed + 11) * (j == 2 ? -1 : 1);
        float w = size * (.027f + .009f * hash(seed, j));
        V p = trunk(base);
        int joints = z < 30 ? 42 : 11;
        for (int i = 1; i <= joints; i++) {
            float a = i * (.5f * PI / joints);
            float off = k * sinf(a);
            V q = trunk(base) + size * V(side * off, k * (1 - cosf(a)), angle * off);
            part(p, q, w, w);
            p = q;
        }
        V end = p + V((.004f + hash(seed, j + 64) * .044f) * size * side, size * (stop - base - k),
                      .008f * size);
        V mid = mix(p, end, .51f) + V(side * .08f * w, 0, 0);
        part(p, mid, w, w * .94f);
        part(mid, end, w * .94f, w * .69f);
    }
}
void yucca(V origin, float size, int seed) {
    V tint = BACKGROUND * (.26f + .42f * hash(99, seed));
    for (int i = 0; i < 35; i++) {
        float t = TAU * hash(seed, i + 95), u = hash(seed + 57, i + 3);
        float r = sqrtf(1 - u * u), h = size * (.68f + .54f * hash(i, seed + 66));
        V tip = origin + h * V(r * cosf(t), u, r * sinf(t));
        V mid = mix(origin, tip, .48f) + V(0, h * (1 - u) * .17f, 0);
        float w = size * (.012f + .028f * hash(i, seed));
        stem(origin, mid, w * .52f, w, tint, .09f);
        stem(mid, tip, w, .0005f, tint, .08f);
    }
}

V sky(float x, float y) {
    float h = fmaxf(0, y - skyline);
    float glowStrength = glow(x);
    V low = RED * .55f + ORANGE * (.40f + .90f * glowStrength);
    V high = BACKGROUND * .78f + GREEN * (.12f * expf(-sq((h - .23f) / .097f)));
    V out = mix(high, low, expf(-h * 15));
    out += RED * (.53f + .35f * glowStrength) * expf(-sq((h - .05f) / .053f));
    out += FOREGROUND * glowStrength * expf(-sq(h / .046f)) * 1.9f;
    // Thin rippled sheets of cirrus. Their undersides see the orange
    // light scattered through the long path below the horizon.
    float drift = .059f * n2(x * 3, y * 5) + .012f * n2(x * 16, y * 19);
    float q = h + drift + .048f * x;
    float a = .49f * n2(x * 4, q * 17) + .27f * n2(x * 8, q * 39) + .14f * n2(x * 20, q * 96) +
              .10f * n2(x * 97, q * 218);
    float wisps = sm(.475f, .706f, a) * sm(.014f, .075f, h) * sm(.36f, .19f, h);
    V sunlit = ORANGE * (.46f * expf(-sq((h - .093f) / .093f))) + DARK_BACKGROUND * .57f;
    sunlit += YELLOW * sm(.78f, .46f, a) * .24f * sm(.31f, .132f, h);
    out = mix(out, sunlit, .80f * wisps);
    out += stars(x + .45f, y * .98f) * sm(.126f, .32f, h) * (.81f - .7f * wisps);
    return out;
}

// Expose several passes of headlamps and tail lamps at different heights.
// Each lamp travels on its own path above the road surface.
inline V streak(float x, float y, float depth) {
    if (y >= skyline - .004f) return 0;
    float t = lens / (skyline - y);
    float zd = t * (eye - .9f), lateral = distance(x * zd / lens, zd);
    if (fabsf(lateral) > 4.8f + .006f * zd || zd > depth + 3) return 0;
    V flame;
    for (int pass = 0; pass < 3; pass++) {
        float z = t * (eye - .61f - .19f * pass);
        if (z > depth) continue;
        float u = distance(x * z / lens, z);
        float w = .043f + .006f * pass;
        float d = fabsf(fabsf(u) - 2.13f + .24f * pass + .068f * sinf(.046f * z + 2 * pass));
        float drift = fabsf(d - (.68f + .061f * pass));
        float radius = sqrtf(sq(w) + sq(.22f * pixel * z / lens) + sq(.12f * pixel * z * z / (eye * lens)));
        float core = expf(-sq(drift / radius)) * w / radius;
        float power = pass == 0 ? 1 : pass == 1 ? .41f : .23f;
        V light = u < 0 ? CYAN : RED;
        V center = u < 0 ? FOREGROUND : YELLOW;
        flame += (light * (2.2f * core + .71f * expf(-sq(drift / .17f)) + .23f * expf(-sq(drift / .38f))) +
                  center * (2.6f * expf(-sq(drift / (radius * .52f))) * w / radius)) *
                 power;
    }
    return flame;
}

// Keep the bases and their shadows at the same stations along the road.
V markerFoot(float z, float side) {
    float m = (centre(z + .1f) - centre(z - .1f)) / .2f;
    return {centre(z) + side * 4.87f * sqrtf(1 + sq(m)), 0, z};
}

float markerShadow(V p, float u) {
    float station = 37 + 8 * roundf((p.z - 37) / 8);
    if (station < 37 || station >= 487) return 1;
    V offset = p - markerFoot(station, u < 0 ? -1 : 1);
    float contact = expf(-21 * dot(offset, offset));
    // A wide low sun spreads the shadow as it falls towards the camera.
    float behind = sat(-offset.z);
    float spread = .099f + .205f * behind;
    float along = sm(.02f, -.14f, offset.z) * expf(-sq(offset.z * .98f));
    float shadow = along * expf(-sq((offset.x - glowX * offset.z) / spread));
    return (1 - .82f * contact) * (1 - .46f * shadow);
}

V shade(Hit h) {
    V p = h.p;
    float z = p.z, u = distance(p.x, z), d = fabsf(u), footprint = z * pixel / lens;
    float g = grit(p.x, z, footprint);
    V spill = u < 0 ? CYAN : RED;
    float laneLight = expf(-sq((d - 2.09f) / 2.2f));
    V asphalt;
    // Allow fine grit to break across both sides of the pavement seam.
    float shoulder = sm(halfWidth - .118f, halfWidth + .132f, d + .32f * g);
    if (shoulder < 1) {
        float longwave = n2(p.x * 1.43f, z * .78f);
        asphalt = (BACKGROUND * .87f + MUTED * .038f) * (1 + .61f * g + .34f * longwave);
        asphalt += spill * (.023f + .036f * longwave + .024f * g) * laneLight;
        float wear = sat(.78f + g * .42f);
        if (fabsf(d - 4.15f) < .109f) asphalt += wear * CYAN * .26f;
        if (fabsf(d - .16f) < .091f) asphalt += wear * ORANGE * .36f;
        if (d < .112f) {
            float station = roundf(z / 5) * 5;
            float radius2 = sq(d / .108f) + sq((z - station) / .105f);
            asphalt += ORANGE * (.59f * sm(1, .38f, radius2));
            asphalt += FOREGROUND * (1.26f * sm(.52f, .14f, radius2));
        }
        if (shoulder == 0) return asphalt;
    }
    float detail = fmaxf(sm(50, 38, z), sm(.82f, .54f, h.normal.y));
    if (detail > 0) {
        float r = n3(p * 2.21f), s = n3(p * 5.73f), t = n3(p * 11);
        h.normal = norm(h.normal + (.46f * detail) * (V(r, s, t) - .5f));
        float chips = .38f * (n3(p * 32) - .5f) + .22f * (n3(p * 62) - .5f);
        g = mix(g, chips, detail);
    }
    float strata = sm(.19f, .72f, n2(.064f * p.x + .57f * p.y, .61f * p.y - .049f * z));
    float diffuse = sat(dot(h.normal, norm(V(.39f, .32f, 1))));
    float rim = sat(dot(h.normal, norm(V(.81f, .11f, .43f))));
    float sky = sat(.18f + .81f * h.normal.y);
    V rock = BACKGROUND * (.24f + sky * .89f) + GREEN * .034f * sky;
    float sun = sunlight(p);
    rock += BROWN * (diffuse * .20f + sky * .019f) + RED * (.030f + .068f * sun) * sq(rim) * sq(rim);
    rock += ORANGE * ((.086f + .39f * sun) * sq(sq(diffuse)));
    rock *= h.ao * (.57f + .24f * strata + .42f * n2(.45f * p.x, .36f * z) + .55f * g);
    float mineralDetail = fmaxf(sm(64, 48, z), sm(.85f, .64f, h.normal.y));
    if (mineralDetail > 0) {
        float chunks =
            .33f * n3(p * 1.45f) + .29f * n3(p * 4.6f) + .24f * n3(p * 12.5f) + .14f * n3(p * 29);
        float fracture = sm(29, 17, z) * (.59f - fabsf(2 * n3(p * 16.34f) - 1));
        rock *= mix(1, .61f + .82f * sm(.28f, .72f, chunks) + .32f * fracture, mineralDetail);
    }
    rock += spill * (.079f * expf(-.76f * (d - halfWidth))) * h.ao;
    rock *= rootShade(p);
    V ground = mix(asphalt, rock, shoulder);
    if (d < 6.7f) ground *= markerShadow(p, u);
    return ground;
}
} // namespace desert

void setup() {
    using namespace desert;
    survey(10, 6400);
    shadowPass();
    cactus(10.7f, 17.1f, 7.1f, 67);
    cactus(13.5f, 18, 3.44f, 101);
    for (int i = 0; i < 37; i++) {
        float z = 14 + 7 * hash(i, 139);
        float x = z * (.39f + .41f * hash(i, 238));
        yucca({x, elevation(x, z) - .09f, z}, .26f + .72f * hash(i, 237), i + 987);
    }
    for (int i = 0; i < 73; i++) {
        float z = 34 + 231 * hash(i, 39);
        float x = z * (hash(73, i) - .5f) * 1.69f;
        // Separate the two saguaros inside the first hairpin in projection.
        if (i == 5) {
            x -= 3.9f;
            z = 76;
        }
        if (i == 61) z = 66;
        if (fabsf(distance(x, z)) > 8) cactus(x, z, 2.35f + hash(i, 91) * 3.44f, 197 + i);
    }
    for (int i = 0; i < 2900; i++) {
        float z = 15 + 142 * hash(i, 753);
        float x = z * (hash(1445, i) - .5f) * 1.66f;
        if (fabsf(distance(x, z)) < 5.6f) continue;
        yucca({x, elevation(x, z) - .05f, z}, .18f + .69f * hash(i, 287), i);
    }
    for (float z = 37; z < 487; z += 8) {
        for (float side : {-1.f, 1.f}) {
            V p = markerFoot(z, side);
            V q = p + V(0, .87f, 0);
            V trim = BACKGROUND + (side > 0 ? RED : CYAN) * .019f;
            stem(p, q, .063f, .048f, trim, -.21f);
            stem(p, p + V(0, .055f, 0), .108f, .093f, DARK_BACKGROUND, -.19f);
            stem(q - V(0, .159f, 0), q - V(0, .13f, 0), .066f, .066f, MUTED * .5f, -.52f);
            stem(q - V(0, .11f, 0), q, .06f, .06f, side > 0 ? ORANGE * 1.8f : CYAN * 1.2f);
        }
    }
}

V scene(float x, float y) {
    using namespace desert;
    Hit h;
    bool land = trace(x, y, h);
    float depth = land ? h.p.z : 1e6f;
    V c;
    if (!details(x, y, depth, c)) {
        if (!land) return sky(x, y);
        c = shade(h);
    }
    float fog = 1 - expf(-.00085f * depth);
    V scatter = mix(LIGHTER_BACKGROUND, RED, .23f) * .75f;
    float ground = expf(-sq((y - skyline + .009f) / .057f));
    scatter += ORANGE * ((.14f + .62f * glow(x)) * ground * sm(145, 1700, depth));
    scatter += RED * sq(fog) * .23f;
    return mix(c, scatter, fog) + streak(x, y, depth) * expf(-.00065f * depth);
}
