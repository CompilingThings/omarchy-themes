// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once

// Low tide. The glow between the ridges, the weather, and the dark sun
// are beyond the volume of harbour fog traced with the boats.
namespace night {
// Warm light reaches the lower faces of the piled-up cloud, blue
// skylight touches its upper shoulders. Evaluate density in displaced
// coordinates so the silver lining follows the fine billows as well.
static float density(float x, float y) {
    float q = fbm2(x * .012f + 12, y * .021f + 7, 6);
    float m = fbm2(x * .023f - .78f * q, y * .029f + .86f * q, 7);
    float n = fbm2(x * .043f + .84f * m, y * .049f + q - .72f * m, 6);
    float top = 205 - 14 * gauss((x - 838) / 16) - 118 * gauss((x - 916) / 147) -
                66 * gauss((x - 354) / 118) - 91 * gauss((x + 26) / 156);
    float w = fbm2(x * .104f + q + n, y * .103f + m + q, 6);
    return (y - top) * .015f + (q - .5f) * 1.74f + (m - .5f) * .72f + (n - .5f) * .46f + (w - .5f) * .19f;
}

static V3 dusk(float x, float y) {
    float dx = x - CENTER_X, dy = y - CENTER_Y, r = sqrtf(dx * dx + dy * dy);
    float west = gauss(dx / 300);
    float base = sm(-18, 248, y);
    float belt = gauss((y - 190) / 93);
    float wind = fbm2(x * .004f, .014f * y, 6) - .5f;
    float m = fbm2(x * .005f + .49f * wind, y * .028f + 1.1f * wind, 7) - .5f;
    float cloud = fbm2(x * .0075f + .94f * m, y * .033f + 1.63f * m - x * .00077f, 7);
    float t = sm(.06f, .98f, base + wind * .16f);
    V3 c = mix(cobalt * .071f + ice * .024f, rose * .279f, sm(.03f, .78f, t));
    c += azure * (.11f * gauss((y - 103) / 52) + .06f * base);
    c += ORANGE * (.42f * belt * west) + MAGENTA * (.19f * belt);
    c += YELLOW * (.62f * west * gauss((y - 172) / 56));
    c += ACCENT * (.68f * gauss(r / 74));
    // Low sunlight catches only the advancing edges of the cloud banks.
    float bank = cloud + .45f * m + .17f * wind - .16f * west;
    float k = sm(.458f, .63f, bank);
    V3 shadow = mix(cobalt * .025f, rose * .13f + azure * .069f, t) * (1.42f - .97f * cloud);
    c = mix(c, shadow, k * .88f);
    c += mix(rose, ORANGE, .66f * west) * (gauss((bank - .505f) / .042f) * .51f * t);
    c += MAGENTA * (.31f * gauss((bank - .546f) / .018f) * t * cloud);
    float df = density(x, y);
    float edgeC = gauss((df - .014f) / .046f);
    float relief = df - density(x - .94f, y + .34f);
    float edgeGlow = gauss((df - .058f) / .168f);
    float fleck = (cloud + .37f * m) * .67f;
    V3 bankCol =
        mix(rose * .21f + azure * .065f, cobalt * .046f + rose * .033f, sm(.18f, .87f, df + .19f * m));
    bankCol += MAGENTA * (.32f * sm(133, 213, y) * sq(fleck + .32f));
    bankCol += mix(azure, rose, .41f * west) * (.41f * sm(.006f, .086f, relief) * fleck);
    bankCol += (ORANGE + rose * .26f) * (edgeGlow * (.27f + 1.72f * relief));
    float cumulus = sm(.0f, .068f, df) * sm(207, 164, y + 15 * m);
    c = mix(c, bankCol, cumulus * .94f);
    c += mix(RED, YELLOW, west) * edgeC * (.44f + .86f * west) * sm(212, 157, y);
    c += mix(rose, ORANGE, .52f) * gauss((y - 176 + 23 * m + 9 * wind) / 27) * (1 - .59f * west) *
         (.041f + .68f * sq(cloud));
    // Feather clouds drawn nearly horizontal above the strait.
    float veil = fbm2(.011f * x - 7, y * .153f + .34f * m - .003f * x, 6);
    float h = veil + .22f * m;
    c *= 1 - .54f * sm(.57f, .82f, h) * belt;
    c += mix(rose, YELLOW, west) * (.32f * gauss((h - .58f) / .052f) * belt * veil);
    // Headlands with different coast profiles and warm mist in the straits.
    for (int i = 0; i < 4; i++) {
        float v = fbm2(x * (.004f + .0017f * i) + 42 * i, 63.12f + i, 9);
        float coast = 1.13f - .74f * gauss((x - 596) / 198);
        float crags = fbm2(.039f * x + 18.7f * i, 21.11f + i, 7) - .5f;
        float top = horizon - (103 - 22 * i) * coast * (v + .34f * crags) - 8 + i * 3;
        V3 rock = mix(rose * .18f + MAGENTA * .14f, azure * .062f + rose * .023f, i / 3.f);
        rock += ORANGE * (.12f * west * (1 - .17f * i));
        float crag = fbm2(.074f * x + .036f * y, y * .025f + 12.1f * i, 6);
        rock *= (.79f + .26f * crag);
        rock += azure * (.066f * crag);
        rock += MAGENTA * (.072f * sm(top, horizon, y + crag * 12));
        c = mix(c, rock, sm(-.13f, .13f, y - top));
    }
    c = mix(c, azure * .057f + MAGENTA * .031f, sm(245, 275, y) * .58f);
    float edge = r - SHADOW;
    c *= .81f;
    c += ACCENT * .96f * expf(-fabsf(edge) * .12f);
    c = mix(v3(.003f, .002f, .006f), c, sm(-.2f, .2f, edge));
    c += BRIGHT_YELLOW * (.58f * gauss(edge / 2) + 4.9f * gauss(edge / .53f));
    return c;
}

static Img currents;
static void horizon_light() {
    scale = std::clamp(2 * image_width / 960, 3, 5);
    plate.w = 960 * scale;
    plate.h = 324 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
#pragma omp parallel for schedule(dynamic, 2)
    for (int j = 0; j < plate.h; j++)
        for (int i = 0; i < plate.w; i++)
            plate.p[j * plate.w + i] = dusk((i + .5f) / scale, (j + .5f) / scale);
    Rng r{159};
    for (int j = 0; j < 830; j++) {
        P p{960 * r.f(), 133 * r.f()};
        if (len(p - pt(CENTER_X, CENTER_Y)) > SHADOW + 4)
            dotlight(p, .1f + .17f * r.f(), CYAN * (r.f() * sm(140, 62, p.y)));
    }
    gem(pt(CENTER_X - SHADOW * .8f, CENTER_Y + SHADOW * .6f), 1.27f, BRIGHT_YELLOW * 5.6f, 1.67f);
    std::swap(plate, currents);
    plate.w = 960 * scale;
    plate.h = 340 * scale;
    plate.p.resize(size_t(plate.w) * plate.h);
}

// Each wharf sheds a coil of shining fragments. The colour moves up the
// temperature scale as the pieces stretch and approach the small sun.
static void current(Path path, int n, float width, float power, int seed) {
    Rng r{uint32_t(seed)};
    for (int i = 0; i < n; i++) {
        float angle = h2(seed, i % 9) * 6.28f;
        float bend = h2(seed + 3, i % 9) * 6 + 3;
        float start = dust(r), speed = 8 + r.f() * 11, offset = dust(r);
        auto pos = [&](float t) {
            P D = norm(path(t + .013f) - path(t - .013f));
            float curl = .53f * cosf(angle + bend * t) + .13f * sinf(speed * t + angle) + .67f * start;
            float spread = (.36f + .92f * sm(-.03f, .29f, t)) * sm(1.06f, .29f, t);
            curl += .23f * sinf(t * 15 + angle + offset * .19f) +
                    .15f * (n2(11 * t, angle * 7 + 1.63f * start) - .5f);
            return path(t) + pt(-D.y, D.x) * (spread * curl * width);
        };
        float gain = (.16f + 1.16f * sq(r.f())) * power;
        V3 blue = mix(azure * 1.83f, CYAN, r.f());
        if (r.f() < .24f)
            blue = mix(ORANGE, MAGENTA, r.f());
        auto tone = [&](float t) {
            return mix(blue, YELLOW, sm(.39f, .87f, t + .06f * offset)) *
                   (gain * (1 - .79f * sm(.63f, .9f, t)));
        };
        float rad = .054f + .124f * r.f();
        P a = pos(0);
        for (int j = 1; j <= 173; j++) {
            float t = j / 173.f;
            P b = pos(t);
            float intensity = .09f + 1.2f * sq(n2(speed * t, offset * 38));
            silk(a, b, rad, tone(t) * intensity * sm(1.f, .84f, t));
            a = b;
        }
        for (int j = 0; j < 16; j++) {
            float t = .9f * r.f();
            P p = pos(t), D = norm(pos(t + .004f) - pos(t - .004f));
            p += pt(D.y, -D.x) * (dust(r) * width * (.23f + .96f * sq(r.f())) * (1 - t));
            float w = width / 19 * (.23f + 1.27f * sq(r.f())) * (1 - t * .78f);
            if (j < 2) {
                P u = pt(-D.y, D.x) * w, v = D * w * (1.13f + 5 * sq(t));
                V3 c = tone(t) * (1 + 4 * r.f());
                for (int s : {-1, 1}) {
                    silk(p + u * s - v, p + u * s + v, .16f, c);
                    silk(p + v * s - u, p + v * s + u, .13f, c);
                }
                silk(p - v, p + v, w, c * .43f);
                silk(p - v * 4, p, .21f, c * .31f);
            } else if (j < 6) {
                silk(p, p - D * (.33f + r.f() * 4), .13f, tone(t) * (1 + 4 * r.f()));
            } else {
                float q = .06f + sq(r.f()) * .26f;
                V3 col = tone(t) * (2 + 6 * r.f());
                if (r.f() < .064f)
                    gem(p, q * 1.54f, col, .93f);
                else
                    dotlight(p, q, col);
            }
        }
    }
    gem(path(0), width * .145f, CYAN * (7 * power), 1.83f);
    dab(path(0), width * 1.87f, .39f, BLUE * power * 2);
    dotlight(path(0), width * .88f, azure * power * .83f);
}
} // namespace night
