// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

static const V3 sun = norm(v3(.47f, .24f, 1));
static float stationID(V3 p) {
    return fminf(stations - 1, fmaxf(0, floorf(.5f + dot(p - first, interval) / dot(interval, interval))));
}
static V3 surface(const Hit &hit, V3 o, V3 d, bool reflection) {
    auto &b = prims[hit.id];
    if (b.mat == LAMP)
        return b.emis;
    V3 p = o + d * hit.t, n = hit.n, q = hit.lp;
    V3 r = p - first - interval * stationID(p);
    V3 l = up(tip) - r;
    float rim = sq(1 - sat(-dot(n, d)));
    float directional = sat(dot(n, sun));
    if (!reflection && directional > 0 && trace_prims(p + n * .001f, sun, .001f, 31, nullptr, true))
        directional *= .23f;
    float y = p.y;
    V3 sky = BLUE * (.21f + .34f * sat(n.y)) + violet * (.39f * rim + 2.51f * directional);
    V3 light = sky + charge * ((.36f + 3.41f * sat(dot(norm(l), n))) * 4 / (2 + dot(l, l) * .11f));
    light += cool * ((.64f - .31f * n.y) * sm(15, 1, y));
    V3 c = b.col * light * (.34f + .81f * h1(b.seed)) * sm(-1.21f, 2.11f, y);
    float gloss = sq(sat(dot(norm(sun - d), n)));
    c += light * (.053f * rim + .18f * sq(sq(gloss))) * (.43f + .57f * h1(b.seed));
    if (b.mat == FACET) {
        float detail = fbm3(p * v3(3, 11, 4), 4);
        float slope = y + .36f * p.x - .28f * p.z + .25f * detail;
        c *= .21f + detail * .84f + .49f * n2(slope * 4, b.seed);
        c += cool * (.1f * sm(1.4f, -.31f, y) * detail);
        return c;
    }
    float u = b.type == BOX && hit.face % 3 == 0 ? q.z : q.x;
    float v = b.type == BOX && hit.face % 3 == 1 ? q.z : q.y;
    float a = u * 3, h = v * 2;
    c += light * (.014f * n2(u * 18, v * 22));
    c *= .8f + .36f * n2(u * 11, v * 14);
    float tile = h3(floorf(a), floorf(h), b.seed);
    c *= .8f + .42f * tile;
    c *= .53f + .47f * sm(0, .033f, fminf(fr(a), fr(h)));
    if (b.type == BOX) {
        V3 g = b.h - v3(fabsf(q.x), fabsf(q.y), fabsf(q.z));
        float edge = hit.face % 3 == 0   ? fminf(g.y, g.z)
                     : hit.face % 3 == 1 ? fminf(g.z, g.x)
                                         : fminf(g.x, g.y);
        c += light * (.084f * sm(.023f, .002f, edge));
        if (b.mat == CITY && fabsf(n.y) < .5f) {
            float U = u * 6, V = v * 8;
            float lit = h3(floorf(U), floorf(V), b.seed);
            if (fr(U) < .69f && fr(V) < .42f && lit > .48f && tile > .37f)
                c += b.emis * (.19f + 1.37f * sq((lit - .48f) / .52f));
            if (edge > .04f && edge < .062f)
                c += b.emis * .82f;
        }
    }
    return c;
}
static V3 front(float x) {
    float sunlit = bell((x - .45f) * 4.7f);
    return violet * (.14f + .55f * sunlit) + BLUE * (.047f + .27f * sunlit);
}
static V3 storm(V3 d) {
    float x = d.x / d.z, y = d.y / d.z;
    float r = sqrlen(x - .45f, (y - .034f) * 2);
    float sky = sm(.27f, .026f, y);
    V3 c = BACKGROUND * 1.5f + dusk * (.087f * sky + .02f) + front(x) * (.31f * sky);
    float n = fbm2(4 * x - 11, y * 9 + .9f * x, 6);
    float m = fbm2(11 * x + n * 1.7f, 31 * y + 2 * n, 7);
    float fine = fbm2(x * 31 + 2.41f * m, 62 * y + 2.19f * m, 6);
    float mass = .44f * n + .36f * m + .2f * fine + .11f * sm(-.03f, .17f, y);
    float sh = sm(.36f, .64f, mass);
    V3 fog = mix(ink * 3, dusk * .051f, m) * (.45f + fine);
    c += violet * (.42f * bell(r * 3.6f)) + BRIGHT_BLUE * (1.4f * bell(r * 9));
    c += (violet + BLUE) * (.086f * bell((mass - .46f) * 14) * (.3f + sky) * (1 + 5.7f * bell(r * 4)));
    c = mix(c, fog, sh * .89f);
    c += violet * (.059f * sq(fine) * sky);
    c += front(x) * (.56f * bell(y * 31));
    float beams = fbm2(18 * (x - y * .26f), 2 * y, 6);
    float rain = fbm2(133 * (x - y * .27f), 6.4f * y, 6);
    c += violet *
         (.16f * sm(.4f, .71f, beams) * sm(.25f, .69f, rain) * sm(.16f, .032f, y) * bell((x - .41f) * 1.81f));
    return c;
}
static V3 arch(V3 o, V3 d, float t) {
    V3 n = cross(interval, up(1));
    float z = dot(first - o, n) / dot(d, n);
    if (z <= 0 || z > t + 1.81f)
        return {};
    V3 p = o + d * z;
    float u = dot(p - first, interval) / dot(interval, interval);
    if (u < -.01f || u >= stations - 1)
        return {};
    float f = fr(fmaxf(0, u)), h = tip + 56 * f * (1 - f);
    float r = (p.y - h) / (1.12f + .21f * sinf(f * PI));
    float strength = expf(-z * .0064f) * sm(z - 1.81f, z + 1.2f, t);
    return charge * (strength * (.49f * spike(r * 2.45f) + .11f * bell(r * .42f) + .022f * bell(r * .17f)));
}
static V3 water(V3 p, V3 d, float t) {
    float x = p.x, z = p.z;
    float e = .081f;
    float a = (wave(x - e, z) - wave(x + e, z)) / (2 * e);
    float b = (wave(x, z - e) - wave(x, z + e)) / (2 * e);
    float n = fbm2(.46f * x + 17, 1.46f * z, 4);
    float chop = fbm2(2.4f * x + n * 3, z * 6 + n * 4 + x * 1.1f + .74f * p.y, 5);
    // Sample the steep faces in three dimensions to keep the bubbles
    // from elongating on the downwind side of the wave.
    float ripple = fbm3(v3(8.2f * x + chop * 2, 9.4f * p.y + n, 14.6f * z + 1.7f * n), 4);
    float salt = fbm3(v3(x * 26 + 2.13f * n, p.y * 25, z * 33 + 3.9f * ripple), 3);
    V3 N = norm(v3(a + .24f * (chop - .49f), 1, b + .43f * (ripple - .47f) + .38f * (chop - .47f)));
    V3 ref = d - N * (2 * dot(d, N));
    float fres = .08f + .73f * powf(1 - sat(-dot(d, N)), 4);
    V3 c = ink * 3 + dusk * (.039f * (.3f + n) * sat(.69f + p.y + .85f * b));
    float glitter = spike((ref.y - .073f) * 21) * spike((ref.x - .41f) * 14);
    V3 reflected = dusk * .08f + front(ref.x) * bell((ref.y - .13f) * 5) + BRIGHT_BLUE * (2.4f * glitter);
    if (ref.y > -.09f && t < 213) {
        Hit h;
        V3 v = p + N * .061f;
        float limit = 65;
        if (trace_prims(v, ref, .04f, limit, &h, false)) {
            float gain = sm(limit, 28, h.t) * sm(213, 130, t) * sm(-.09f, .12f, ref.y);
            if (prims[h.id].mat < LAMP || prims[h.id].type == BOX)
                reflected = mix(reflected, surface(h, v, ref, true), .76f * gain);
            limit = h.t;
        }
        reflected += arch(v, ref, limit) * 1.7f;
    }
    c += reflected * fres;
    // The broad reflection follows the route across the troughs. Surface
    // normals break it into finer glints on the faces of the swells.
    float route = bell((d.x + .159f) * 3.81f);
    float shine = sm(.29f, .83f, ref.y) * bell((ref.x + .069f) * 3);
    float glint = sm(.37f, .78f, ripple * .48f + chop * .66f + .19f * b);
    c += charge * (route * (.016f + .41f * shine * glint) * sm(1, .28f, t / 134));
    float foam = sm(.42f, 1.21f, p.y + .16f * b + .76f * (chop - .49f) + .54f * (ripple - .47f));
    float translucency = sm(.12f, .95f, p.y - .13f * b + .87f * (chop - .49f));
    c += dusk * (.061f * translucency * (.41f + 1.62f * sq(ripple)));
    float bubbles = sm(.28f, .59f, ripple + .51f * n - .18f);
    c += (BLUE + violet * .64f) * (.69f * foam * sq(bubbles) * (.19f + 1.02f * sm(.28f, .63f, salt)));
    V3 v = p - (first + interval * stationID(p));
    float r = sqrlen(v.x, v.z);
    float q = r + .43f * (chop - .5f) + .37f * (n - .56f);
    float ring = spike((q - 9.74f) * 6) + .46f * spike((q - 8.42f) * 13) + .37f * spike((q - 12) * 11);
    float hot = ring * (.16f + .83f * sq(bubbles) + .94f * foam) * (.49f + .93f * sm(.23f, .69f, salt));
    c += cool * (hot * 2.48f + (.071f + .34f * sq(n)) * spike((r - 9.74f) / 2.8f));
    c += charge * (.059f * spike(v.x / 4) * sm(0, -17, v.z) * n);
    return c;
}

static V3 radiance(V3 d) {
    float t = seaHit(d);
    Hit h;
    bool hit = trace_prims(cam.pos, d, .01f, fminf(601, t), &h, false);
    // Collect the light of the crossed strands without cutting a dark
    // groove into a brighter strand or the luminous cloud behind it.
    V3 pulse{};
    for (int j = 0; hit && prims[h.id].mat == FILAMENT; j++) {
        pulse += prims[h.id].emis * (sm(375, 122, h.t) * expf(-.0037f * h.t));
        hit = j < 7 && trace_prims(cam.pos, d, h.t + .003f, fminf(601, t), &h, false);
    }
    pulse *= 1 / (1 + .078f * pulse.y);
    V3 spray{};
    if (hit && h.id >= sprayBegin) {
        spray = prims[h.id].emis;
        hit = trace_prims(cam.pos, d, h.t + .026f, fminf(601, t), &h, false) && h.id < sprayBegin;
    }
    if (hit)
        t = h.t;
    V3 p = cam.pos + d * t;
    V3 c;
    if (t > 630)
        c = storm(d);
    else {
        c = hit ? surface(h, cam.pos, d, false) : water(p, d, t);
        c += spray;
        float haze = fbm2(p.x * .071f, p.z * .09f, 4);
        float air = fmaxf(0, t - 45) * .0057f * (.76f + .37f * haze);
        float blend = 1 - expf(-air);
        V3 mist = front(d.x / d.z) * (.16f + .37f * haze);
        c = mix(c, mist, blend);
        c += violet * (.089f * sm(14, 0, p.y) * sm(.51f, .76f, haze) * sm(162, 77, t) * sm(39, 72, t));
        // A veil of salt fills in the troughs first. The more distant
        // rain bank submerges both steel and sky in the same violet light.
        if (t > 78) {
            float veil = sm(78, 225, t) * sm(9, .6f, p.y);
            V3 salt = front(d.x / d.z) * (.34f + .08f * haze);
            c = mix(c, salt, veil * .69f);
        }
        if (t > 134) {
            float rain = fbm2(41 * (d.x - .26f * d.y), d.y * 7.1f, 5);
            V3 horizon = front(d.x / d.z) * (.41f + .22f * rain);
            float bank = sm(134, 346, t);
            c = mix(c, horizon, bank);
            c = mix(c, storm(d), sm(237, 521, t));
        }
    }
    return c + pulse + (scatter(d, t) + arch(cam.pos, d, t)) * sm(.67f, .47f, d.x / d.z);
}
