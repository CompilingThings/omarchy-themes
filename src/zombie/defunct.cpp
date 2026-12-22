// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

static constexpr bool GROUND_PLANE = true;
static constexpr float LENS_SHIFT = (-15.f / 540);
#include "kit.h"
#include "radiance.h"

namespace frost {
const V3 ice = GREEN * v3(.65f, 1.94f, 2.56f), blue = MAGENTA * v3(.16f, .55f, 1.21f);
const V3 violet = CYAN * v3(.99f, .91f, 2.2f), lilac = CYAN * v3(1.51f, 1.24f, 2.1f);
const V3 dusk = YELLOW * v3(.29f, .54f, 1.02f), ink = CYAN * v3(.065f, .079f, .13f);
const V3 rose = RED * v3(1.6f, .43f, .68f), gold = RED * v3(1.84f, 1.53f, 1.12f);
const V3 copper = RED * v3(.71f, .29f, .28f);
const float lens = 800, horizon = 255;
using night::gauss;
enum { CASE = M_USER, BRASS, TUBE, SEAL, DEW, MOSS, FLAKE, STEM, BLADE, PETAL, OLD };
static V3 centre = {3.25f, 6.47f, -32};
static V3 face = norm(v3(-.652f, .066f, .758f));
static V3 across = norm(cross(UP, face));
static V3 along = norm(across * cosf(.131f) + cross(face, across) * sinf(.131f));
static V3 above = cross(face, along);
V3 loc(float x, float y, float z) {
    return centre + along * x + above * y + face * z;
}
V3 coords(V3 p) {
    p = p - centre;
    return {dot(p, along), dot(p, above), dot(p, face)};
}
V3 radial(float a) {
    return v3(cosf(a), 0, sinf(a));
}
struct Vertex {
    V3 p, n, uv;
};
struct FaceData {
    Vertex v[3];
};
std::vector<FaceData> attributes;
void triangle(Vertex a, Vertex b, Vertex c) {
    Prim p = base();
    p.type = TRI;
    p.c = a.p;
    p.U = b.p - a.p;
    p.Vv = c.p - a.p;
    p.Wv = cross(p.U, p.Vv);
    if (dot(p.Wv, p.Wv) < 1e-20f)
        return;
    p.Wv = norm(p.Wv);
    p.seed = attributes.size();
    attributes.push_back({a, b, c});
    prims.push_back(p);
}
void tile(Vertex a, Vertex b, Vertex c, Vertex d) {
    triangle(a, b, c);
    triangle(a, c, d);
}
V3 interpolate(const Prim &pr, const Hit &h, Surf &s) {
    if (pr.type != TRI)
        return {};
    const auto &v = attributes[pr.seed].v;
    const float u = h.lp.x, w = h.lp.y, k = 1 - u - w;
    s.n = norm(v[0].n * k + v[1].n * u + v[2].n * w);
    if (dot(s.n, h.n) < 0)
        s.n = -s.n;
    return v[0].uv * k + v[1].uv * u + v[2].uv * w;
}

V3 highlands(V3 d) {
    float x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    float n = fbm2(x * .0027f + 3.1f, y * .007f, 5);
    float m = fbm2(x * .004f + 3 * n, y * .013f + n, 6);
    float sun = gauss((x - 220) / 215) * gauss((y - 200) / 95);
    float haze = sm(0, 210, y + 42 * (m - .4f));
    V3 c = mix(dusk * .084f, violet * (.32f + .28f * m), haze);
    c += lilac * (sm(.35f, .71f, m) * haze * .48f);
    c += mix(rose, gold, haze * .39f) * ((.36f + .92f * m) * sun);
    c += gold * (.86f * gauss((x - 223) / 64) * gauss((y - 176) / 42));
    for (int i = 0; i < 3; i++) {
        float u = x * .004f + 37 * i;
        float peak = fbm2(u, 4.9f, 7) + .22f * fbm2(4 * u, 8.5f, 5);
        float ridge = 130 + i * 29 + 146 * (peak - .57f) + 77 * gauss((x - 225) / 160);
        V3 land = mix(dusk, lilac, .2f) * (.39f - .066f * i);
        land += rose * (sun * (.74f - .17f * i)) + violet * (.27f * sm(ridge, ridge + 48, y));
        c = mix(c, land, sm(ridge - 3, ridge + 2, y));
    }
    return c;
}
V3 reflection(V3 d) {
    float n = fbm2(d.x * 9, d.z * 9 + 4 * d.y, 4);
    float ridge = .191f + .146f * n;
    float k = sm(ridge - .011f, ridge + .015f, d.y);
    V3 above = mix(lilac, rose, sm(-.18f, -.69f, d.x)) * (.27f + 1.15f * gauss((d.y - .31f) / .073f));
    return mix(ink * .18f, above * (1.2f - .59f * n), k);
}
// Each pinhead contains a tiny, inverted reflection of the sky.
V3 bead(V3 n, V3 d, V3 tint) {
    float edge = sq(1 - sat(dot(n, -d)));
    float sun = powf(sat(dot(n, norm(v3(-.46f, .62f, .58f)))), 38);
    float cold = powf(sat(dot(n, norm(v3(.48f, .28f, .83f)))), 81);
    return tint * (.02f + edge * .53f + .79f * sq(sat(-n.y))) + gold * (sun * 3.87f) + FG * (cold * 2.9f);
}
void glass(V3 q, V3 d, Surf &s) {
    float x = q.x, y = q.y, u = x / 7.11f, v = y / 5.12f;
    s.n = norm(face + along * (.207f * u) + above * (.238f * v));
    float a = fabsf(u), b = fabsf(v), r = powf(sq(sq(a)) + sq(sq(b)), .25f);
    float hu = u * (1 + .084f * v * v), hv = v * (1 + .086f * u * u);
    float beam = .95f + .05f * cosf(hv * PI * 239);
    float veil = fbm2(1.47f * x, .72f * y, 6);
    float fall = sm(1.047f, .87f, r);
    float bloom = .054f + .29f * sq(1 - .74f * r) + .034f * gauss((hv - .32f) / .195f);
    V3 glow = mix(blue, ice, .33f) * bloom;
    glow += ice * (.018f * gauss((hv - .48f) / .053f));
    // One bright phosphor dash. The corners fall away with the bowed scan.
    float dx = fmaxf(fabsf(hu + .077f) - .141f, 0), dy = fabsf(hv - .025f) * .743f;
    float k = sqrtf(dx * dx + dy * dy);
    glow += ice * (7.1f * sm(.032f, .027f, k) + .74f * gauss(k / .072f) + .18f * gauss(k / .185f));
    glow *= beam * fall;
    float stain = sm(.48f, .81f, veil);
    float mist = sm(.61f, 1.09f, r + stain * .16f + .07f * fbm2(x * 15, y * 15, 3));
    // Fine dust, a few long scuffs and the chalky residue of dried drops.
    float dust = 0;
    for (float f : {2.67f, 10.2f, 20.1f}) {
        float a = x * f + 19, b = y * f + 41;
        int i = floorf(a), j = floorf(b);
        float h = h3(i, j, 48);
        if (h < .85f - .15f * mist)
            continue;
        float dx = fr(a) - .12f - .76f * h2(i, j), dy = fr(b) - .12f - .76f * h2(j, -i);
        float r = sqrtf(dx * dx + dy * dy);
        dust += sm(.035f + .06f * h, 0, r) * (.21f + .79f * sq(h2(i + 1, j)));
        if (f < 3 && h > .973f)
            dust += .34f * gauss((r - .097f) / .018f);
    }
    float scratch = sm(.78f, .87f, n2((x - .24f * y) * .58f, (y + .24f * x) * 91)) * stain;
    V3 reflected = d - s.n * (2 * dot(d, s.n));
    V3 refl = reflection(reflected);
    float edge = gauss((r - .932f) / .057f);
    refl += rose * (.93f * edge * sm(.07f, .66f, hv - .29f * hu));
    refl += ice * (.47f * gauss((r - .944f) / .018f) * sm(-.58f, -.89f, hv));
    s.emis = glow * (1 - .26f * mist - .086f * stain - .33f * dust) + refl * (.119f + .161f * mist);
    s.emis += lilac * (.012f + .035f * mist * veil + .16f * dust + .086f * scratch);
    s.alb = {};
    s.refl = 0;
}
void enamel(const Prim &pr, V3 q, V3 d, Surf &s) {
    float x = q.x + q.z, y = q.y;
    float n = fbm3(q * 1.77f, 5);
    float grime = fbm2(x * 4.12f + n, y * .48f, 5);
    float pit = fbm3(q * 24, 3);
    float salt = sm(.51f, .68f, n * .55f + pit * .45f);
    float fleck = sm(.48f, .7f, grime * .63f + pit * .37f);
    float cut = sm(.76f, .84f, n2(.88f * x, (y + .077f * x) * 94));
    float facing = sat(dot(s.n, face));
    float rim = sq(1 - sat(-dot(s.n, d)));
    float k = sm(.31f, .79f, n);
    s.alb *= (.74f + .65f * k + .16f * cut + .3f * pit) * (1 - .52f * fleck);
    if (pr.mat != SEAL)
        s.alb = mix(s.alb, copper, salt * .68f);
    V3 refl = d - s.n * (2 * dot(d, s.n));
    s.emis += reflection(refl) *
              ((.03f + rim * .22f) * (pr.mat == BRASS ? 1.2f : .62f) * (.38f + 1.27f * n) * (.56f + pit));
    s.emis += blue * ((.013f * salt + .008f * cut + .004f * k) * (.32f + .7f * facing));
    float gleam = sm(.71f, .98f, dot(s.n, above));
    s.emis += rose * (gleam * (.044f + .37f * n) * sm(-6, .42f, q.z));
    s.emis += violet * (.16f * sat(dot(s.n, along)) * sm(-7, 1, q.z) * (.38f + n));
    if (q.z > -.86f && q.z < .8f && fabsf(x) < 8.7f) {
        float edge = fmaxf(fabsf(q.x) - 6.97f, fabsf(q.y) - 5);
        float incident = gauss(q.y / 5.6f) * .21f + gauss(q.x / 5.4f) * .28f;
        float wear = .72f + .51f * n - .21f * fleck;
        s.emis += ice * (sat(.91f - facing) * gauss(edge / .46f) * (.096f + .15f * incident) * wear);
        s.emis += violet * (.076f * salt * sq(1 - facing));
    }
    if (pr.mat == CASE && dot(s.n, along) > .97f) {
        float u = q.z;
        float line = fr((u + .048f) * 4.3f);
        float lo = fabsf(q.y - 2.2f);
        if (u < -.82f && u > -4.24f && lo < 1.58f) {
            float depth = sqrtf(sq((line - .28f) / 4.3f) + sq(fmaxf(lo - 1.5f, 0)));
            float slot = sm(.065f, .051f, depth);
            float mesh = sm(.7f, .89f, sinf((q.y + q.z) * 88)) * sm(.12f, .5f, line);
            s.alb *= 1 - .973f * slot;
            s.emis *= 1 - .94f * slot;
            s.emis += violet * (gauss((depth - .072f) / .011f) * (.034f + .23f * n) * sm(.14f, .54f, line));
            s.emis += copper * (.12f * mesh * slot);
        }
    }
}
void surface_detail(const Prim &pr, const Hit &h, V3 p, V3 d, float dist, Surf &s) {
    V3 uv = interpolate(pr, h, s);
    if (pr.mat == CASE || pr.mat == SEAL || pr.mat == BRASS) {
        enamel(pr, coords(p), d, s);
    } else if (pr.mat == TUBE)
        glass(coords(p), d, s);
    else if (pr.mat == DEW)
        s.emis = bead(s.n, d, pr.col);
    else if (pr.mat == FLAKE) {
        float n = n3(p * 14);
        float rim = 1 - sat(dot(-d, s.n));
        s.emis = ice * (.067f + .19f * n + .316f * rim) * pr.par;
        s.emis += rose * (.74f * sat(dot(SUN_DIR, s.n))) * pr.par;
        s.emis += FG * (1.42f * sm(.74f, .9f, n) * rim);
    } else if (pr.mat == OLD && h.face == 2) {
        float u = h.lp.x / pr.h.x, v = h.lp.y / pr.h.y;
        float r = powf(sq(sq(u)) + sq(sq(v)), .25f);
        s.emis = ice * (pr.par * sm(.96f, .78f, r) * (.78f - .5f * r));
    } else if (pr.mat == PETAL) {
        float t = uv.x, u = uv.y;
        float ridge = powf(fabsf(cosf(u * 12.1f + 1.72f * t)), 6.f);
        float vein = gauss(u / .042f) + .61f * ridge;
        float glint = sm(.64f, 1, fabsf(u)) + .52f * sm(.74f, 1, t);
        float facing = fabsf(dot(s.n, d));
        float fleck = fbm3(p * 38, 3);
        float light = (1 - .66f * facing) * (.49f + .62f * fleck + .42f * vein);
        V3 colour = mix(rose, pr.col, sm(.08f, .61f, t));
        s.alb = colour * (.34f + .42f * vein + .34f * fleck);
        s.emis = colour * (.088f + .29f * light + .18f * glint + .1f * vein) * pr.par;
        s.emis += gold * (1.19f * gauss(t / .28f));
        s.emis += ice * (glint * sm(.65f, .79f, fleck) * .51f);
    } else if (pr.mat == BLADE || pr.mat == STEM) {
        float k = sm(.33f, .79f, n3(p * 8));
        float rim = 1 - sat(-dot(d, s.n));
        float tip = uv.x;
        s.emis += pr.col * ((.031f + .089f * k + .184f * rim) * tip + .012f);
        s.emis += rose * (sat(dot(-d, SUN_DIR)) * rim * .039f);
    } else if (pr.mat == MOSS)
        s.alb *= .33f + .92f * fbm3(p * 8, 4);
}

// Each section of the enclosure has a true compound radius along the lip.
// The cross section changes from tall and boxy at the back to a round
// aperture at the seal. Carry the side normals all the way round each turn.
struct Rim {
    float x, y, z, r, dy;
};
void lathe(Rim a, Rim b) {
    constexpr int steps = 24;
    auto point = [](Rim k, int corner, float angle) {
        float cx = corner == 0 || corner == 3 ? 1 : -1;
        float cy = corner < 2 ? 1 : -1;
        return loc((k.x - k.r) * cx + k.r * cosf(angle), (k.y - k.r) * cy + k.r * sinf(angle) + k.dy, k.z);
    };
    auto pair = [&](int i, float t) {
        V3 p = point(a, i, t), q = point(b, i, t);
        V3 n = norm(cross(q - p, above * cosf(t) - along * sinf(t)));
        return FaceData{{{p, n, {}}, {q, n, {}}, {}}};
    };
    FaceData prev = pair(3, 2 * PI);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j <= steps; j++) {
            float t = .5f * PI * (i + j / float(steps));
            auto cur = pair(i, t);
            tile(prev.v[0], prev.v[1], cur.v[1], cur.v[0]);
            prev = cur;
        }
}
void shell(std::initializer_list<Rim> list) {
    auto a = list.begin();
    for (auto b = a + 1; b != list.end(); a = b++)
        lathe(*a, *b);
}
void disc(float x, float y, float z, float r, float l) {
    cyl(loc(x, y, z), loc(x, y, z + l), r);
}
void detail(float x, float y, float z, float w, float h, float d) {
    boxF(loc(x, y, z), v3(w, h, d) * .5f, along, above, face);
}
void fastener(float x, float y, float z, float size) {
    pen(SEAL, ink * .38f);
    disc(x, y, z - .026f, size, .036f);
    pen(BRASS, copper * .72f, .13f, .25f);
    disc(x, y, z + .007f, size * .72f, .031f);
    pen(SEAL, ink * .25f);
    detail(x, y, z + .039f, size * 1.15f, .024f, .003f);
    detail(x, y, z + .039f, .024f, size * 1.15f, .003f);
}
float curvature(float x, float y) {
    return .31f - .74f * sq(x / 7.11f) - .61f * sq(y / 5.12f);
}
void monitor() {
    Rng rng{560};
    auto r = [&]() { return rng.f(); };
    V3 alloy = mix(ink, dusk, .57f);
    pen(CASE, alloy, .075f, .41f);
    shell({{6.2f, 5.77f, -12, .55f, -.53f},
           {6.5f, 6.14f, -11.78f, .79f, -.53f},
           {7.16f, 6.35f, -6.25f, .82f, -.53f},
           {7.37f, 6.42f, -5.91f, .82f, -.53f},
           {8.23f, 7.11f, -5.49f, .8f, -.64f},
           {8.5f, 7.35f, -5.21f, .75f, -.64f},
           {8.55f, 7.39f, -5.08f, .68f, -.64f},
           {8.55f, 7.39f, -4.83f, .68f, -.64f}});
    pen(SEAL, ink * .35f);
    shell({{8.55f, 7.39f, -4.83f, .68f, -.64f},
           {8.5f, 7.34f, -4.75f, .68f, -.64f},
           {8.5f, 7.34f, -4.61f, .68f, -.64f},
           {8.55f, 7.39f, -4.54f, .68f, -.64f}});
    pen(CASE, alloy, .09f, .39f);
    shell({{8.55f, 7.39f, -4.54f, .68f, -.64f},
           {8.55f, 7.39f, .07f, .68f, -.64f},
           {8.53f, 7.37f, .16f, .68f, -.64f},
           {8.48f, 7.32f, .23f, .68f, -.64f},
           {8.39f, 7.23f, .27f, .68f, -.64f},
           {8.3f, 7.14f, .28f, .68f, -.64f},
           {7.77f, 5.81f, .28f, 1.38f, 0}});
    pen(SEAL, ink * .38f);
    shell({{7.77f, 5.81f, .28f, 1.38f, 0},
           {7.72f, 5.76f, .23f, 1.37f, 0},
           {7.64f, 5.68f, .23f, 1.34f, 0},
           {7.57f, 5.61f, .36f, 1.39f, 0}});
    pen(BRASS, copper * .63f, .126f, .34f);
    shell({{7.57f, 5.61f, .36f, 1.39f, 0}, {7.48f, 5.52f, .39f, 1.38f, 0}, {7.43f, 5.47f, .35f, 1.37f, 0}});
    pen(SEAL, ink * .81f, .051f, .57f);
    shell({{7.43f, 5.47f, .35f, 1.37f, 0},
           {7.13f, 5.17f, .23f, 1.39f, 0},
           {7.02f, 5.06f, .12f, 1.42f, 0},
           {6.97f, 5.01f, -.17f, 1.44f, 0},
           {6.97f, 5.01f, -1.46f, 1.44f, 0}});
    pen(TUBE, {});
    auto pt = [](int i, int j) {
        float x = .122f * i, y = .128f * j;
        return Vertex{loc(x, y, curvature(x, y)), face, {}};
    };
    for (int j = -41; j < 41; j++)
        for (int i = -59; i < 59; i++)
            tile(pt(i, j), pt(i + 1, j), pt(i + 1, j + 1), pt(i, j + 1));
    for (int side : {-1, 1}) {
        fastener(side * 8.03f, 6.17f, .28f, .175f);
        fastener(side * 8.03f, -7.32f, .28f, .175f);
        fastener(side * 8.03f, -4.76f, .28f, .13f);
    }
    // Radio grille and a couple of worn brass trim wheels.
    pen(SEAL, ink * .38f);
    detail(-2.56f, -6.65f, .295f, 9.48f, 1.12f, .052f);
    for (int j = 0; j < 47; j++) {
        float x = -7.18f + j * .201f;
        pen(CASE, alloy, .073f, .35f);
        detail(x, -6.65f, .368f, .12f, 1.11f, .096f);
        pen(BRASS, copper * .43f, .061f);
        detail(x - .051f, -6.65f, .42f, .018f, .86f, .012f);
    }
    pen(SEAL, ink * .46f);
    detail(5.03f, -6.64f, .312f, 4.28f, 1.12f, .085f);
    for (int j = 0; j < 3; j++) {
        float x = 3.42f + j * .66f;
        pen(BRASS, copper, .13f);
        disc(x, -6.63f, .34f, .21f, .13f);
        pen(SEAL, ink);
        disc(x, -6.63f, .47f, .17f, .04f);
        pen(M_GLOW, {});
        penEmis = (j == 0 ? rose : ice) * (j == 2 ? .22f : 2.42f);
        sph(loc(x, -6.63f, .47f), .139f);
    }
    for (int j = 0; j < 2; j++) {
        float x = 5.62f + .97f * j;
        pen(BRASS, copper, .157f, .36f);
        disc(x, -6.64f, .34f, .434f, .28f);
        pen(SEAL, ink);
        disc(x, -6.64f, .62f, .39f, .3f);
        for (int i = 0; i < 28; i++) {
            float a = i * 2 * PI / 28;
            pen(BRASS, copper * .46f, .067f);
            disc(x + .396f * cosf(a), -6.64f + .396f * sinf(a), .63f, .023f, .27f);
        }
    }
    // Ice pellets on the glass, rime on top and a braided cable.
    for (int j = 0; j < 96; j++) {
        float x = 6.82f * (r() * 2 - 1), y = 4.81f * (r() * 2 - 1);
        if (sq(x / 4.3f) + sq(y / 2.8f) < 1)
            continue;
        float size = .019f + .086f * powf(r(), 4);
        pen(DEW, ice * .61f, 0);
        sph(loc(x, y, curvature(x, y) - size * .49f), size);
    }
    // Tiny branches grow on both sides of each crystal. Keep some crystals
    // flat against the top lip, where they catch the grazing sunset.
    Rng iceRng{931};
    auto rand = [&]() { return iceRng.f(); };
    for (int j = 0; j < 2100; j++) {
        float x = 16 * rand() - 8, z = .12f - .86f * rand();
        float n = sm(.34f, .72f, fbm2(x, 1.2f * z, 5));
        float h = .36f * n * (.29f + sq(rand()));
        if (h < .034f)
            continue;
        V3 p = loc(x, 6.73f, z);
        V3 up = norm(v3(-.96f + 1.43f * rand(), 1, .44f * rand()));
        if (z > .06f) {
            p = loc(x, 6.54f, .266f);
            up = norm(above * (-.55f - rand()) + along * (rand() - .45f));
            h *= 1.73f;
        }
        V3 side = cross(face, up);
        pen(FLAKE, mix(blue, lilac, rand()), .071f, .32f);
        penPar = .19f + .92f * sq(rand());
        rcone(p, p + up * h, .018f, .003f);
        for (int i = 0; i < 5; i++) {
            float t = .17f + i * .148f;
            V3 a = p + up * (t * h);
            for (int j : {-1, 1}) {
                V3 branch = (side * j + up * .81f) * h * (.31f - .23f * t) * (.43f + .67f * rand());
                rcone(a, a + branch, .011f, .0023f);
                if (i < 3 && h > .19f) {
                    V3 b = a + branch * .52f;
                    rcone(b, b + up * (h * .081f), .0051f, .0023f);
                }
            }
        }
    }
    // Stamped steel channel around the vent with old brass hardware.
    pen(BRASS, copper * .39f, .077f);
    for (float y : {.43f, 3.98f}) {
        rcone(loc(8.56f, y, -4.34f), loc(8.56f, y, -.69f), .034f, .034f);
        for (float z : {-4.12f, -.92f}) {
            V3 p = loc(8.54f, y + (y < 2 ? -.23f : .23f), z);
            pen(BRASS, copper * .81f, .16f);
            cyl(p, p + along * .07f, .13f);
            pen(SEAL, ink * .32f);
            cyl(p + along * .065f, p + along * .073f, .089f);
            pen(BRASS, copper * .52f, .071f);
        }
    }
    for (float z : {-4.34f, -.69f})
        rcone(loc(8.56f, .43f, z), loc(8.56f, 3.98f, z), .034f, .034f);
    for (int j = 0; j < 2; j++) {
        V3 a = loc(-6, -5, -7.4f), c = {-12, 1, -23};
        V3 b = {-14.f - j, 6.f - j, -34};
        V3 prev = a;
        for (int i = 1; i <= 73; i++) {
            float t = i / 73.f;
            V3 p = mix(mix(a, b, t), mix(b, c, t), t);
            pen(SEAL, ink * .51f);
            rcone(prev, p, .13f, .13f);
            if (i % 5 == 1) {
                pen(BRASS, copper * .68f);
                cyl(prev, mix(prev, p, .11f), .144f);
            }
            prev = p;
        }
    }
}

// Each flower leans with the stem. The petals open from a dark calyx and
// curl down at their tips. Their veins follow the curve of the surface.
void flower(Rng &rng, V3 root, V3 top, float size, bool bud) {
    auto r = [&]() { return rng.f(); };
    V3 mid = mix(root, top, .67f) + radial(6 * r()) * .41f;
    V3 axis = norm(top - mid + Z * (.2f + .75f * r()));
    V3 a = perp(axis), b = cross(axis, a);
    V3 prev = root;
    pen(STEM, dusk, .021f);
    for (int i = 1; i <= 11; i++) {
        float t = i / 11.f;
        V3 p = mix(mix(root, mid, t), mix(mid, top, t), t);
        rcone(prev, p, .057f * size, .053f * size);
        prev = p;
    }
    pen(STEM, dusk, .044f);
    sph(top, size * .17f);
    int count = 5 + int(r() * 3);
    float turn = 6.28f * r();
    V3 colour = mix(ice, lilac, sq(r()));
    float light = .36f + r() * .86f;
    for (int i = 0; i < count; i++) {
        float angle = turn + (i + .093f * r()) * 2 * PI / count;
        V3 u = a * cosf(angle) + b * sinf(angle), v = cross(axis, u);
        float len = size * (.82f + .27f * r());
        float lift = bud ? .958f : .13f + .38f * r();
        float openness = bud ? .153f : 1.f;
        float bend = .32f + .21f * r();
        float width = (2.45f + r() * .65f) / count;
        auto position = [&](float t, float s) {
            float w = powf(fmaxf(0.f, sinf(PI * t)), .78f) * (.73f + .31f * t);
            float h = t * lift + w * (.18f * sq(s) + s * .07f + bend);
            return top +
                   len * (u * (openness * t + .16f * w) + axis * h + v * (s * w * width * (bud ? .52f : 1)));
        };
        Vertex row[7]{};
        pen(PETAL, colour, .027f, .46f);
        penPar = light;
        for (int j = 0; j <= 11; j++) {
            float t = (j + .03f) / 11.06f;
            Vertex prev = {}, old = {};
            for (int k = 0; k <= 6; k++) {
                float s = (k - 3) / 3.f;
                V3 along = position(t + .002f, s) - position(t - .002f, s);
                V3 side = position(t, s + .002f) - position(t, s - .002f);
                Vertex pt{position(t, s), norm(cross(along, side)), {t, s, 0}};
                if (j && k)
                    tile(old, row[k], pt, prev);
                old = row[k];
                row[k] = prev = pt;
            }
        }
        if (r() > .43f) {
            pen(DEW, colour * .74f, 0);
            sph(position(.43f + .34f * r(), .94f), size * (.025f + .067f * r()));
        }
    }
    for (int i = 0; i < 13 && !bud; i++) {
        float ang = i * 2.399f, l = .34f + .14f * r();
        V3 tip = top + (axis * l + (a * cosf(ang) + b * sinf(ang)) * (.11f + .18f * r())) * size;
        pen(STEM, copper);
        penEmis = rose * .26f;
        rcone(top, tip, size * .021f, size * .012f);
        pen(M_GLOW, {});
        penEmis = mix(rose, gold, r()) * (.8f + 1.9f * r());
        float anther = size * (.023f + .027f * r());
        rcone(tip, tip + norm(tip - top) * anther * 1.4f, anther * .83f, anther);
    }
}
void meadow() {
    Rng rng{63456};
    auto r = [&]() { return rng.f(); };
    auto place = [](float x, float d) { return v3((x - 480) * d / lens, 0, -d); };
    for (int j = 0; j < 1900; j++) {
        float z = 17 + 42 * sq(r());
        V3 p = place(-25 + 1010 * r(), z);
        if (z > 27 && p.x > -3 && p.x < 15)
            continue;
        float k = fbm2(.43f * p.x, .39f * p.z, 4);
        float height = .23f + 2.3f * sq(r()) * k;
        if (r() < .22f) {
            float s = .19f + 1.23f * r() * k;
            pen(MOSS, dusk * .36f);
            ell(p, v3(s, s * .46f, s * .67f), r() * 3);
        }
        for (int i = 0; i < 12; i++) {
            V3 base = p + radial(6.28f * r()) * r() * .65f - UP * .15f;
            float h = height * (.63f + 1.24f * r()) * (1 - .57f * gauss((p.x - 5.6f) / 3.1f));
            V3 bend = radial(6.28f * r()) * (h * .61f * r()) + X * (.27f * h);
            V3 dir = radial(6.28f * r());
            float width = .01f + .038f * r();
            V3 tip = base + UP * h + bend;
            V3 tint = mix(dusk, blue, .49f * sq(r()));
            pen(BLADE, tint, .035f);
            Vertex a{}, b{};
            for (int l = 0; l <= 4; l++) {
                float t = l * .25f;
                V3 n = norm(cross(UP * h + bend * (2 * t), dir));
                V3 q = base + UP * h * t + bend * t * t;
                float w = width * (1.03f - t * t);
                Vertex c{q - dir * w, n, {t, 0, 0}}, d{q + dir * w, n, {t, 1, 0}};
                if (l)
                    tile(a, b, d, c);
                a = c;
                b = d;
            }
            if (r() < .071f) {
                pen(DEW, tint, 0);
                sph(tip, (.016f + .035f * r()));
            }
        }
    }
    for (int j = 0; j < 220; j++) {
        float x = -70 + r() * 1100;
        float z = 18 + 22 * r();
        if (x > 409 && x < 815 && z > 26)
            continue;
        V3 p = place(x, z);
        float s = sm(.27f, .71f, fbm2(.27f * p.x, .31f * z, 4));
        if (s < .15f)
            continue;
        int count = 1 + int(r() * 5);
        for (int i = 0; i < count; i++) {
            float h = (.81f + (1.3f + 3.3f * r()) * s) * (1 - .67f * gauss((x - 665) / 132));
            V3 b = p + radial(r() * 6.28f) * .41f;
            V3 tip = b + UP * h + radial(r() * 6.28f) * h * .29f + X * (.25f * h);
            V3 mid = mix(b, tip, .59f) - X * h * .127f;
            pen(STEM, dusk);
            V3 prev = b;
            for (int k = 1; k <= 9; k++) {
                float t = k / 9.f;
                V3 q = mix(mix(b, mid, t), mix(mid, tip, t), t);
                rcone(prev, q, .021f, .017f);
                prev = q;
            }
            V3 v = norm(tip - mid);
            V3 tint = r() > .35f ? mix(blue, ice, r()) : rose;
            float glow = .18f + 1.5f * sq(r());
            for (int k = 0; k < 13; k++) {
                float t = k / 13.f;
                V3 q = tip - v * (.14f * h * t);
                V3 twig = q + v * (.096f + .13f * r()) + radial(k * 2.399f) * (.019f + .12f * t);
                pen(STEM, dusk);
                penEmis = tint * (.23f * glow);
                float seed = h3(j, i, k + 73);
                float size = .016f + .018f * seed;
                rcone(q, twig, size * .47f, size);
                rcone(twig, twig + (twig - q) * (.32f + .67f * seed), size, .002f);
                float dew = r();
                if (dew > .44f) {
                    pen(DEW, tint, 0);
                    sph(twig, .018f + .036f * sq(dew));
                }
            }
        }
    }
    auto bunch = [&](float x, float z, float height, float size, int count) {
        V3 base = place(x, z);
        for (int i = 0; i < count; i++) {
            V3 radialSpread = radial(2.4f * i + r() * .27f) * sqrtf(float(i));
            V3 top = base + radialSpread * size * 1.29f + UP * (height * (1 - .53f * r() * sm(0, 2, i)));
            flower(rng, base + radialSpread * .21f, top, size * (1 - .52f * r() * sm(0, 2, i)),
                   r() > .72f && i);
        }
    };
    bunch(331, 24, 3.74f, 1.01f, 8);
    bunch(425, 26, 2.3f, .78f, 7);
    bunch(169, 29, 3.62f, .74f, 8);
    bunch(68, 24, 2.72f, .69f, 7);
    bunch(824, 23, 3.55f, .93f, 8);
    bunch(902, 27, 4.31f, .74f, 6);
    bunch(483, 23, 1.13f, .52f, 4);
    bunch(278, 20, 1.83f, .67f, 5);
    bunch(26, 16, 2.09f, 1.03f, 3);
}
void rows() {
    Rng rng{6278};
    auto r = [&]() { return rng.f(); };
    auto old = [&](float x, float z, float w, float tall, float yaw, float lean) {
        V3 f = v3(sinf(yaw), 0, cosf(yaw));
        V3 u = cross(UP, f) * cosf(lean) + UP * sinf(lean);
        V3 v = cross(f, u);
        V3 p = v3((x - 480) * z / lens, 0, -z) + v * (tall - .41f) * w;
        auto box = [&](float dy, float dz, float wd, float ht, float dp) {
            boxF(p + (v * dy + f * dz) * w, v3(wd, ht, dp) * (.5f * w), u, v, f);
        };
        float power = .19f + .8f * sq(r());
        pen(M_PLAIN, ink * .81f);
        box(-.72f, -.37f, .89f, 2.18f, .7f);
        pen(M_PLAIN, dusk * .44f);
        box(0, 0, 1, .86f, .46f);
        pen(OLD, ink * .23f);
        penPar = power;
        box(.037f, .24f, .83f, .61f, .044f);
        for (int j = 0; j < 3; j++) {
            pen(M_GLOW, {});
            penEmis = (j == 0 ? rose : ice) * power * 1.9f;
            sph(p + (f * .24f - v * .338f + u * (.18f + .061f * j)) * w, w * .016f);
        }
    };
    for (float z = 332; z > 112; z -= 23) {
        for (float x = -30; x < 1020; x += lens * 17 / z) {
            if (r() < .19f)
                continue;
            old(x + 24 * r(), z + 6 * r(), 8 + 7 * r(), .61f + .74f * r(), r() - .51f, (r() - .5f) * .77f);
        }
    }
    old(48, 71, 13, 1.16f, .66f, -.19f);
    old(212, 92, 11, .92f, .38f, .26f);
    old(304, 112, 10, .71f, -.14f, -.32f);
    old(387, 84, 9, 1.16f, -.31f, .094f);
    old(956, 62, 11, 1.32f, -.58f, -.18f);
    using namespace night;
    scale = 4;
    plate.w = 960 * scale;
    plate.h = 540 * scale;
    plate.p.resize(plate.w * plate.h);
    for (int i = 0; i < 552; i++) {
        float u = 960 * r(), y = 40 + r() * 391;
        if (u > 349 && u < 844)
            continue;
        float radius = .19f + 3.02f * powf(r(), 6);
        V3 light = mix(gold, ice, r()) * (.14f + 1.65f * sq(r())) / (1 + sq(radius));
        gem(pt(u, y), radius, light, .22f);
    }
    for (int i = 0; i < 46; i++) {
        float u = 960 * r(), y = 45 + 344 * r();
        if (u > 420 && u < 816)
            continue;
        float r0 = 1.58f + 6.18f * r();
        V3 c = mix(rose, ice, r()) * (.022f + .11f * sq(r()));
        for (int j = 0; j < 36; j++) {
            float ang = 2 * PI * j / 36;
            dotlight(pt(u + .77f * r0 * cosf(ang), y + .77f * r0 * sinf(ang)), r0 * .28f, c * .18f);
        }
        dotlight(pt(u, y), r0 * .68f, c * 1.07f);
    }
}
void ground(V3 p, float dist, Surf &s) {
    s.alb = ink * (.44f + fbm3(p * 2, 4));
    s.refl = .01f;
}
V3 haze(V3 o, V3 d, float dist, float &tr) {
    tr = 1;
    if (d.z > -.13f)
        return {};
    float z = -d.z * dist, x = 480 - lens * d.x / d.z, y = horizon + lens * d.y / d.z;
    float k = sm(45, 217, z);
    float n = fbm2(x * .0061f, y * .034f + 1.6f * fbm2(x * .017f, y * .039f, 4), 5);
    float low = sm(203, 319, y + 52 * (n - .53f));
    float fog = k * (.29f + low * 1.42f) * (.59f + .87f * n);
    float sun = gauss((x - 205) / 254) * gauss((y - 199) / 94);
    V3 tint = mix(blue, violet, .46f) * (.18f + .29f * n) + rose * (.85f * sun);
    tr = expf(-fog);
    V3 curtain = tint * (1 - tr);
    float vapour = sm(42, 114, z) * gauss((y - 293) / 46) * sm(.21f, .79f, n);
    curtain += lilac * (.18f * vapour);
    curtain += rose * (sm(27, 106, z) * sun * (.15f + .44f * n));
    float rays = sm(.38f, .71f, fbm2((x - 220) / (189 + fabsf(y - 171)) * 21, 4.29f, 4));
    curtain += gold * (rays * sm(57, 156, z) * gauss((x - 203) / 147) * gauss((y - 235) / 76) * .29f);
    return curtain;
}
// Splat image samples through an open circular aperture. Difference
// arrays let each scanline of the iris cost just two deposits. Keep the
// near blur separate so the sharp glass wins at its silhouette.
struct Weight {
    V3 c;
    float w;
};
void focus(Img &film, const std::vector<float> &depth) {
    int w = film.w, h = film.h;
    float scale = image_width / 960.f;
    struct Iris {
        int radius, group;
        float k;
    };
    std::vector<Iris> aperture(w * h);
    int reach = int(ceilf(scale * 9));
    std::vector<float> area(reach + 1, 0);
    for (int r = 0; r <= reach; r++)
        for (int i = -r; i <= r; i++)
            area[r] += 1 + 2 * int(sqrtf(r * r - i * i));
#pragma omp parallel for
    for (int i = 0; i < w * h; i++) {
        float d = depth[i];
        int r = int(.5f + scale * fminf(9.f, fmaxf(0, fmaxf(23 / d - 1, 1 - 40 / d)) * 8.17f));
        int layer = d < 23 ? 0 : d < 41 ? 1 : d < 96 ? 2 : 3;
        aperture[i] = {r, layer, 1 / area[r]};
    }
    // Narrow bands at depth boundaries should keep their local colour.
    Img source = film;
#pragma omp parallel for
    for (int y = 0; y < h; y++) {
        std::vector<Weight> line((w + 1) * 4);
        for (int j = std::max(0, y - reach); j <= std::min(h - 1, y + reach); j++) {
            int dy = y - j;
            for (int i = 0; i < w; i++) {
                auto p = aperture[j * w + i];
                int q = p.radius * p.radius - dy * dy;
                if (q < 0)
                    continue;
                int r = int(sqrtf(q));
                int a = p.group * (w + 1) + std::max(i - r, 0),
                    b = p.group * (w + 1) + std::min(i + r + 1, w);
                V3 c = source.p[j * w + i] * p.k;
                line[a].c += c;
                line[a].w += p.k;
                line[b].c += -c;
                line[b].w -= p.k;
            }
        }
        Weight sum[4] = {};
        for (int x = 0; x < w; x++) {
            V3 c = {};
            float remain = 1;
            for (int j = 0; j < 4; j++) {
                auto &s = sum[j];
                auto p = line[j * (w + 1) + x];
                s.c += p.c;
                s.w += p.w;
                if (s.w < .0004f)
                    continue;
                float alpha = sat(s.w);
                c += s.c * (remain * alpha / s.w);
                remain *= 1 - alpha;
            }
            film.p[y * w + x] = c / fmaxf(.0001f, 1 - remain);
        }
    }
}
V3 grade(V3 c, float x, float y) {
    c *= 1 - .62f * sm(.331f, .553f, -y);
    c += night::read(480 + 540 * x, 270 - 540 * y);
    return c * mix(v3(.34f, .49f, .79f), v3(1.31f, 1.17f, 1.12f), sm(.009f, .37f, lum(c)));
}
} // namespace frost
static V3 sky(V3 d) {
    return d.z < -.16f ? frost::highlands(d) : frost::reflection(d);
}
static void build_scene() {
    using namespace frost;
    cam = {v3(0, 7.05f, 0), -Z, X, UP, lens / 540};
    T_FAR = 680;
    FOG_S = .00061f;
    FOG_H = 24;
    FOG_AMB = lilac * .23f;
    AMB_SKY = {.34f, .44f, .69f};
    AMB_GND = {.095f, .122f, .19f};
    SUN_ON = true;
    SUN_DIR = norm(v3(-.72f, .31f, -.76f));
    SUN_COL = mix(rose, gold, .43f) * 4.7f;
    SUN_SOFT = .069f;
    SHIN_MAX = 128;
    AO_DIST = 1.72f;
    FIREFLY = 18;
    BLOOM = 1.74f;
    GROUND_USER = ground;
    USER_SURF = surface_detail;
    FILTER = grade;
    FOCUS = focus;
    EMIT = haze;
    VOL_LAMP_MIN = 1e9f;
    PXK = 960.f / image_width / lens * .49f;
    monitor();
    meadow();
    rows();
    lamp(loc(0, -2.4f, 2), ice * 31, face, .02f, .56f, 1.2f);
    lamp(loc(-4, -3.8f, 2), blue * 24, face, .02f, .56f, .93f);
    lamp(loc(2.4f, -5, 2.9f), ice * 18, face, .02f, .57f, .73f);
}
