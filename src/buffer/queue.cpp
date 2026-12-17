// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/light.h"
#include "queue/geometry.h"
#include "queue/station.h"
#include "queue/current.h"

namespace hall {
static V3 diffused(float a, float b, V3 col) { return col * (.22f / (1 + sq(a) + sq(b))); }
// Copper bands and hundreds of individually shuttered lens cells encircle
// the membrane that parts to let the leading packet through.
static V3 lock(V3 q) {
    float x = q.x, y = q.y, r = sqrtf(sq(x) + sq(y)), a = atan2f(y, x) / (2 * PI);
    float f = fbm2(x * 7, y * 7, 4), n = fbm2(x * 2, y * .31f, 5);
    float sector = fr(32 * a);
    float rib = center(a * 64);
    float bolt = center(a * 128);
    float light = h1(725 + int(floorf(32 * a)));
    V3 steelwork = steel * ((.049f + .167f * f + .076f * n) * (.22f + 1.12f * light));
    V3 c = steelwork;
    if (r > 8.85f) {
        float scale = fr(x * .73f), run = fr(y * 1.22f);
        c *= .28f + .49f * fbm2(x * .39f, y * .4f, 3);
        if (scale < .03f || run < .052f)
            c *= .28f;
        if (center(x * .28f) < .036f)
            c *= 2.2f;
        if (center(x * .68f) < .032f && y < 6.4f)
            c += sodium * (.03f + .32f * sm(.56f, .6f, fr(y * .79f)));
        return c;
    }
    if (r < 3.43f) {
        float l = fbm2(x * 4.8f, .64f * y + 3, 5);
        float j = fbm2(4 * x + 5 * f, y * 3 + 2 * n, 4);
        V3 c = lapis * (.079f + sq(l) * .66f);
        c += mint * (.041f + .22f * l + .64f * sq(j) + sq(sm(2.3f, 3.43f, r)) * 1.54f);
        c += frost * (.23f * thread(l * 3 + x * 4) + 1.37f * gauss((r - 3.39f) * 18));
        float hit = gauss((r - 1.31f + .28f * (f - .5f)) / .31f);
        c += ice * (hit * (.43f + sq(j) * 3.11f) + sparks(x, y, 3, 1.38f) * 4.4f);
        return c;
    }
    if (r < 4.47f) {
        c *= .22f;
        c += ice * (.081f + gauss((r - 3.53f) * 3.7f) * (.63f + f));
        if (fr(a * 96) < .16f)
            c *= .28f;
        if (fabsf(r - 4.03f) < .082f)
            c += frost * 3.23f;
        if (fabsf(r - 4.29f) < .034f)
            c += ice * 1.71f;
    } else if (r < 5.9f) {
        float theta = a + .037f * (r - 4.47f);
        float split = fr(theta * 48);
        float fall = gauss((r - 5.14f) / .52f);
        c *= fall * (.25f + 1.32f * split);
        if (split < .081f || split > .89f)
            c *= .21f;
        if (split < .029f)
            c += ice * (.49f * fall);
        if (fabsf(split - .54f) < .034f && r < 5.38f)
            c += sodium * (.46f + .76f * n);
        if (fabsf(r - 4.78f) < .051f && bolt > .134f)
            c += sodium * 1.91f;
    } else {
        c *= .22f + .37f * fr(r * 4);
        if (r < 6.27f && bolt < .34f)
            c = light > .23f ? sodium * (1.21f + light) : ice * .57f;
        if (fabsf(r - 6.54f) < .037f)
            c += gold * 1.87f;
        if (fabsf(r - 7.04f) < .097f && rib < .34f && sector > .19f && sector < .81f)
            c += gold * (.88f + 1.31f * n);
        if (fabsf(r - 7.82f) < .38f && sector > .21f && sector < .79f) {
            c = steelwork * (.16f + .79f * sector);
            if (fr(r * 11) < .39f)
                c *= .27f;
            if (fabsf(r - 7.82f) < .087f && bolt < .29f)
                c += sodium * .91f;
        }
        if (fabsf(r - 8.68f) < .054f)
            c += sodium * .74f;
    }
    c += ice * (.17f * gauss((r - 4) / 1.27f));
    return c + diffused(r - 5.98f, 0, sodium * .5f);
}
static V3 window(V3 q, int k) {
    float x = q.z, y = q.y + .6f;
    float arch = sqrtf(sq(x) + sq(fmaxf(0, y)));
    float u = x / .69f + .5f, v = y / .56f;
    float h = h3(floorf(u), floorf(v), k);
    float s = fbm2(x * 3, y * 1.4f + k * 3, 4);
    float flare = gauss((x - .58f) / 1.41f) * gauss((y + .42f) / 1.64f);
    V3 c = mix(rose, gold, .48f + .52f * flare) * ((.051f + .31f * s + 1.97f * flare) * (.26f + 1.37f * h));
    if (center(u) < .049f || center(v) < .052f)
        c *= .068f;
    else if (center(v) < .14f && center(u) < .17f)
        c *= .31f;
    else
        c += gold * (sq(flare) * sq(s) * 6.8f);
    if (y > 0) {
        float p = atan2f(y, x) * 16 / PI;
        if (center(p) * arch < .095f || fabsf(arch - 1.82f) < .046f || arch < .3f)
            c *= .084f;
    }
    if (arch > 2.33f)
        c = steel * (arch < 2.41f ? .119f : .023f);
    return c;
}
static V3 metal(const Ray &r, const Hit &h) {
    const auto &obj = *h.obj;
    V3 p = r.at(h.t), q = h.q, n = h.n, s = obj.size;
    float rough = fbm2((p.x + p.z) * 4, p.y * 3.1f - p.z * 2, 4);
    float streak = fbm2((p.x - p.z) * 13, p.y * 1.6f + .38f * p.z, 4);
    float k = rough * .7f + .3f * streak;
    float z = fr((p.z - start) / pitch + .5f) - .5f;
    float lamp = (fr((p.z - .4f) / pitch) - .5f) * pitch;
    V3 fromCell = v3(0, 0, p.z - z * pitch) - p;
    V3 fromWall = {p.x < 0 ? -7.94f : 7.94f, p.y < -.8f ? -1.14f : 2.67f,
                   p.z - (lamp - 1.83f * floorf(lamp / 1.83f + .5f))};
    fromWall = fromWall - p;
    V3 fromGate = v3(0, .65f, gate) - p;
    V3 view = r.dir - n * (2 * dot(r.dir, n));
    auto shade = [&](V3 offset, float power, V3 color, float sharp) {
        float d2 = dot(offset, offset);
        V3 l = offset / sqrtf(fmaxf(.00001f, d2));
        float hit = sat(dot(n, l));
        float spec = sat(dot(view, l));
        float gloss = powf(spec, sharp * (.74f + k));
        return color * ((.031f + .97f * hit + gloss * 8.92f) * power / (1 + d2));
    };
    float rim = dot(view, Y);
    float d = fr((p.z - .4f) / pitch);
    float ambient = (.35f + .65f * sm(-1, 7, p.y)) * (.61f + .56f * n.y);
    float sun = sm(-.2f, .93f, -n.x + .51f * n.y) * sm(.04f, .21f, fminf(d, 1 - d));
    float direct = gauss((p.x + 8) * .19f) * gauss((p.y - 4.29f) * .31f);
    V3 light = steel * (.013f + .079f * ambient + .041f * sat(rim));
    light += sodium * (direct * (.038f + .72f * sun));
    light += shade(fromCell, 2.31f, ice, 12);
    if (p.x < 1.58f && p.x > -1.58f && p.y < -1.01f && p.y > -2.52f) {
        float h = gauss(z * pitch / .95f);
        light += mint * (.56f * h * (.31f + .69f * sat(n.y)));
        light += ice * (.26f * gauss((fabsf(p.x) - .79f) / .23f) * gauss((p.y + 1.24f) / .18f));
    }
    light += shade(fromGate, 7.f, mint, 7);
    light += shade(fromWall, 1.92f, sodium, 33);
    light +=
        shade(v3(4.55f, -.15f, 2.9f + 2.6f * fminf(3, roundf((p.z - 2.9f) / 2.6f))) - p, 1.14f, brass, 76) *
        sm(17, 11, p.z);
    if (p.z > 42.6f) {
        float range = len(fromGate);
        light += shade(fromGate, 4.65f * range, ice, 5);
        light += shade(v3(1.6f, 7, -6), 18, sodium, 7);
        light += sodium * (gauss((range - 6.1f) / 1.48f) * (.17f + .24f * k));
    }
    V3 c = light * (.072f + 1.02f * sq(k));
    float angle = atan2f(q.y, q.x) / (2 * PI);
    float a = fr(angle * 13);
    float grooves = center(q.z * 21);
    float v = fr(q.z * 2.35f);
    float pool = gauss((p.z - 2.9f - 2.6f * fminf(3, roundf((p.z - 2.9f) / 2.6f))) / .71f);
    float tf = gauss((p.x - 4.88f) / .82f);
    float seam = 0;
    V3 b = absv(q), edge = s - b;
    float border = edge.x + edge.y + edge.z - biggest(edge) - smallest(edge);
    float bevel = sm(.008f, .001f, border);
    switch (obj.material) {
    case GLAZE:
        c = steel * (.028f + .61f * rough * sm(.36f, .44f, center(q.y * .83f)));
        if (center(q.x * 2.5f) < .036f)
            c *= .26f;
        break;
    case IRON:
        c *= .33f;
        break;
    case MOTOR:
        c *= .72f + 1.29f * k;
        if (fabsf(q.x) < .047f && s.z > .3f)
            c *= .32f;
        if (center(q.z * 6) < .082f)
            c *= .46f;
        c += sodium * (.081f * bevel);
        break;
    case TRUSS:
        c *= .66f;
        if (s.x > 1 && fabsf(q.y) < .11f && n.z < -.4f) {
            float off = center(q.x * 1.5f);
            c *= .26f;
            if (off < .048f)
                c += steel * .053f;
            if (off < .026f && fabsf(q.y) > .076f)
                c += sodium * .37f;
            if (fabsf(q.y) < .012f && fr(q.x * .32f) < .37f)
                c += sodium * .58f;
        }
        break;
    case RIM:
        c *= 2.1f;
        break;
    case PIPE:
    case COPPER:
        c *= .24f + .54f * sat(n.y + .28f) + sq(sq(sat(-n.z + .27f)));
        c += steel * (sq(sq(sat(dot(view, norm(v3(-1, 1, -1)))))) * .29f);
        if (obj.material == COPPER)
            c = c * (ORANGE * 1.81f) + brass * (.007f + .084f * sq(sq(sat(n.y))));
        if (s.x > .25f) {
            c += sodium * (.042f * gauss((p.y - 1.21f) / 1.36f));
            if (a < .021f || v < .023f)
                c *= .27f;
            if (a > .027f && a < .055f)
                c += steel * .11f;
            if (v < .12f && grooves < .17f)
                c *= .39f;
            if (v > .13f && v < .18f && a < .19f)
                c += sodium * .21f;
            if (a < .048f && v > .84f)
                c += steel * .24f;
        }
        break;
    case WALL:
    case CONCRETE:
        c *= .42f + .51f * streak;
        seam = fminf(center((p.x + p.z) * .61f), center(p.y * 1.27f));
        if (seam < .012f)
            c *= .35f;
        if (seam > .012f && seam < .022f)
            c *= 1.63f;
        break;
    case CLAMP:
        if (b.y < .082f && center((q.z + q.y) * 16) < .22f)
            c += gold * (.051f + .31f * k);
        if (fabsf(q.y - .121f) < .006f || fabsf(q.y + .136f) < .008f)
            c *= .26f;
        if (fabsf(q.y - .118f) < .002f)
            c += steel * .14f;
        if (fabsf(q.z) > .101f && fabsf(q.x) < .059f && fabsf(q.y) < .089f) {
            float j = fr(q.y * 41);
            c *= .21f;
            if (j < .36f)
                c += light * (.24f + .31f * j);
        }
        if (fabsf(q.x) > .078f && fabsf(q.y - .094f) < .012f)
            c += brass * .14f;
        break;
    case PLATE:
        if (b.y < .082f && center((q.z + q.y) * 16) < .22f)
            c += gold * (.051f + .31f * k);
        if (s.y > .26f) {
            if (fabsf(q.z) < .056f)
                c *= .43f;
            if (fabsf(q.y - .23f) < .032f && fabsf(q.z) < .035f)
                c += sodium * .51f;
            if (fabsf(q.y - .31f) < .04f)
                c += brass * (.26f + .46f * k);
            if (fabsf(q.y + .26f) < .042f && center(q.y * 86) < .37f)
                c *= .19f;
        }
        break;
    case TRACK:
        if (n.y > .5f) {
            c *= .52f;
        } else if (s.z < .1f) {
            float recess = sm(.047f, .03f, fabsf(q.y));
            c *= 1 - .7f * recess;
            if (fabsf(q.y) < .04f && center(q.x * 19) < .18f)
                c += light * .23f;
            if (fabsf(q.y + .067f) < .007f && center(q.x * 3) < .29f)
                c += sodium * .45f;
        } else {
            float t = fr((p.z + .083f) / .49f);
            if (q.y > -.107f && q.y < .068f && fabsf(t - .5f) < .39f) {
                c *= .28f;
                if (center(q.y * 42) < .17f)
                    c += steel * .16f;
                if (fabsf(q.y) < .019f)
                    c += mix(ice, gold, sm(.72f, .83f, t)) * (.32f + sm(.63f, .87f, t));
            }
            if (fabsf(q.y - .092f) < .014f)
                c += gold * .56f;
        }
        break;
    case LANDING: {
        float x = p.x - 4.5f, u = fr(x / .73f), v = fr((p.z + .05f) / 1.3f);
        float e = fminf(center(u), center(v));
        float mark = center((x - p.z) * 6.4f);
        float shelter = 1 - .32f * gauss((p.x - 4.48f) / .49f) * gauss((center((p.z + 1) / 1.3f)) / .14f);
        c *= .56f + .47f * sq(k);
        c += sodium * (pool * tf * (.033f + .25f * sq(k)));
        if (fabsf(center(u) - .033f) < .012f && fabsf(center(v) - .022f) < .007f)
            c += steel * .19f;
        if (e < .013f)
            c *= .16f;
        if (e > .013f && e < .018f)
            c *= 1.72f;
        if (x < .23f && x > .08f && mark < .28f)
            c += brass * (.058f + sq(k) * .22f);
        if (x > .29f && x < .51f) {
            c *= .27f;
            if (center(p.z * 32) < .17f)
                c += light * .17f;
        }
        if (x > .62f && e > .06f) {
            float diamond = fminf(center((x * 2 + p.z) * 21), center((x * 2 - p.z) * 21));
            c *= .56f + .73f * sm(.16f, .04f, diamond);
        }
        c *= shelter;
        break;
    }
    default:
        break;
    }
    if (obj.shape != TUBE)
        c += light * (bevel * .44f);
    return c;
}
// Resolve bright slits in the vault analytically. The projected chord
// through each fan of dusty air ends at the nearest opaque surface.
static V3 skylight(const Ray &r, float t) {
    V3 slope = {.39f, 0, .64f};
    V3 v = r.dir - slope * r.dir.y;
    v.y = 0;
    V3 q = r.eye - slope * r.eye.y;
    q.y = 0;
    float inv = 1 / (.0001f + dot(v, v));
    float glow = 0;
    for (int i = 0; i < 4; ++i) {
        V3 o = q - v3(0, 0, start + pitch * i);
        float at = -dot(o, v) * inv;
        if (at > t + 2.4f || at < 0)
            continue;
        float d = (o.x * v.z - o.z * v.x) * sqrtf(inv);
        float y = r.eye.y + r.dir.y * at;
        float shaft = gauss((d + .17f) / .41f) + .69f * gauss((d - .47f) / .131f) +
                      .52f * gauss((d - .86f) / .081f) + .22f * gauss((d + .91f) / .13f);
        float fog = gauss((y - 3.6f) / 4.3f);
        glow += sm(at - .8f, at + .81f, t) * (.071f * shaft + .027f * gauss(d / 1.3f)) * fog;
    }
    float motes = sparks(r.dir.x, r.dir.y, 84, 1.41f);
    return mix(steel, ice, .61f) * (glow * (1 + 12 * motes));
}
static V3 lamps(const Ray &r, float t) {
    if (r.dir.x >= -.061f)
        return {};
    float at = (-7.98f - r.eye.x) / r.dir.x;
    if (at > t + 1 || at < 0)
        return {};
    V3 p = r.at(at);
    if (p.z > 41)
        return {};
    float z = (fr((p.z - .4f) / pitch) - .5f) * pitch;
    float y = p.y > -.69f ? 2.61f : -1.16f;
    float height = y - p.y;
    float dz = z - 1.83f * roundf(z / 1.83f);
    float spread = .09f + fabsf(height) * .32f;
    float cone = sm(-.042f, .14f, height) * gauss(height / 1.07f) * gauss(dz / spread);
    float shine = .64f / (1 + sq(dz / .082f) + sq(height / .061f));
    float visible = sm(at - 1, at + .27f, t) * sm(3.41f, 2.69f, fabsf(z));
    return gold * ((.117f * cone + shine) * visible);
}

static V3 medium(const Ray &r, V3 c, float t) {
    V3 p = r.at(t);
    float haze = 1 - expf(-t * .017f);
    float door = sq((p.x) / 8) + sq((p.y - .65f) / 7) + sq((gate - p.z) / 12);
    float fog = fbm2(.28f * p.x + p.z * .12f, p.y * .83f, 4);
    V3 air = mix(steel, ice, sm(19, 44, p.z)) * (.028f + .079f * fog);
    c = mix(c, air, haze * .49f) + ice * (expf(-door) * .084f);
    c += skylight(r, t) + lamps(r, t);
    // A thin band of vapour collects over the transfer line.
    if (r.dir.x < -.04f) {
        float u = -r.eye.x / r.dir.x;
        V3 w = r.at(u);
        float density = sm(2, 0, u - t) * gauss((w.y + 1.22f) / .59f) * sm(46, 35, w.z);
        if (density > .0001f) {
            float f = fbm2(w.z * .54f, w.y * 2.5f, 5);
            float vapour = fbm2(w.z * 1.42f + f * 1.6f, w.y * 4.3f + f * 2.81f, 5);
            c += ice * (density * sq(vapour) * (.18f + .21f * f));
        }
    }
    // Window shafts terminate at the surface hit by the ray.
    float scale = 9.37f + r.eye.x;
    float denom = r.dir.y + .51f * r.dir.x;
    float at = (5.91f - r.eye.y - .51f * scale) / denom;
    float span = 2.39f / (.02f + fabsf(denom));
    float a = fmaxf(0, at - span), b = fminf(t, at + span);
    if (b > a) {
        float shafts = 0;
        for (int i = 0; i < 28; i++) {
            V3 q = r.at(mixf(a, b, (i + .5f) / 28));
            float z = fr((q.z - .27f * (q.x + 9) - .4f) / pitch) - .5f;
            float height = q.y + .51f * (q.x + 9.37f) - 5.91f;
            float density = gauss((q.x + 7.53f) / 6.13f) * gauss(z / .25f) * gauss(height / 1.18f);
            shafts += density * (.37f + .63f * sm(.021f, .39f, center(z * 7)));
        }
        c += mix(sodium, gold, .35f) * (shafts * .032f * (b - a) / 28);
    }
    return c;
}
static V3 paint(const Ray &r, bool reflected = false) {
    Hit h = findSurface(r);
    if (!h.obj)
        return steel * .029f;
    V3 p = r.at(h.t), q = h.q, c;
    switch (h.obj->material) {
    case PORTAL:
        c = lock(q);
        break;
    case EMIT:
        c = h.obj->tint;
        break;
    case CUBE:
        c = cell(r, h);
        break;
    case GLASS:
        c = window(q, int(h.obj->tint.x));
        break;
    case WET: {
        c = steel * .019f;
        if (!reflected) {
            float a = fbm2(p.x * 2, p.z * 2.87f, 4) - .47f, b = fbm2(p.x * 8, p.z * 11, 4) - .47f;
            V3 normal = norm(v3(a * .056f, 1, b * .052f));
            Ray bounce(p + Y * .001f, norm(r.dir - normal * (2 * dot(normal, r.dir))));
            c += paint(bounce, true) * (.31f + .28f * (1 - fabsf(r.dir.y)));
        }
        break;
    }
    default:
        c = metal(r, h);
    }
    c = medium(r, c, h.t);
    float l = lum(c);
    return c * (.65f + .35f * sm(.004f, .18f, l));
}
} // namespace hall

static void build_scene() {
    hall::station();
    BLOOM = .76f;
    EXPOSURE = .73f;
    VIGN = .39f;
}
static V3 valley(float x, float y) {
    float u = (x - 480) / 625.f, v = (216 - y) / 625.f;
    constexpr float k = .65f;
    V3 d = norm(v3(u - k, v * sqrtf(1 + k * k), 1 + u * k));
    return hall::paint({{6.2f, 1.36f, 0}, d});
}
