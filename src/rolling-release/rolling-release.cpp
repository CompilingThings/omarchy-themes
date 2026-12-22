// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#include "tide/engine.h"
#include "palette.h"
#include "tide/light.h"
#include "tide/packages.h"
#include "tide/sunset.h"
#include "tide/breaker.h"
#include "tide/port.h"
#include "tide/spindrift.h"
#include "tide/shore.h"
#include "tide/undertow.h"

static void build_scene() {
    using namespace tide;
    set_camera({0, 32, 0}, {0, 32, 1}, plane / 540.f);
    EXPOSURE = .681f;
    VIGN = .76f;
    TOP_CALM = .56f;
    BLOOM = 1.24f;
    scale = 7;
    backdrop();
    breaker();
    pulses();
    spindrift();
    shallows();
    port::build();
}

namespace tide {
static V3 bay(float x, float y, V3 d) {
    float h = y - horizon;
    V3 at = cam.pos + d * (-cam.pos.y / fminf(d.y, -.00085f));
    // Limit projected frequencies near the horizon. Rows of ripples
    // recede below a pixel there, especially in the lights on the quay.
    float band = sm(22, 118, h);
    float u = at.x * (.031f + .012f * band), v = 3041.28f / (h + 33);

    // Shelter behind the breakwater softens short waves in the lights.
    float shelter = bell((x - 631) / 142, (h - 62) / 54);
    float a = mixf(fbm2(u, v, 5) - .49f, fbm2(u, v, 3) - .438f, .78f * shelter);
    float b = fbm2(u * 2.6f + 7 * a, v * 2.5f + 4 * a, 4) - .49f;
    float q = (n2(12 * u + 6 * b, 11 * v + 5 * a) - .5f) * (.087f + .48f * band);
    b *= (.34f + .56f * band) * (1 - .47f * shelter);
    q *= 1 - .51f * shelter;
    float close = sm(0, 103, h);
    V3 n = norm(v3((a * .19f + b * .16f + q * .014f) * close, 1, (a * .33f - b * .29f + q * .026f) * close));
    V3 ray = d - n * (2 * dot(n, d));
    float X = 480 + 720 * ray.x / ray.z, Y = 350 - 720 * fabsf(ray.y / ray.z);
    Hit hit;
    V3 c = read(X, Y);
    if (ray.y > 0 && at.z < 1200 && trace_prims(at, ray, .001f, 2000, &hit, false))
        c = port::shade(at, ray, hit);
    float br = gauss((x - 228) / 237) * (.019f + .08f * sq(.54f + b));
    return (c * (.19f + .44f * sm(197, 2, h)) + ink * .6f + sea * (br + .013f)) *
           sm(swell(x) + 29, swell(x) - 24, y);
}
static V3 scene(float x, float y) {
    V3 d = norm(v3(x - 480, horizon - y, plane));
    float depth = d.y < 0 ? -32 / d.y : 5000;
    Hit h;
    V3 c;
    if (trace_prims(cam.pos, d, .0001f, depth, &h, false))
        c = port::shade(cam.pos, d, h);
    else {
        c = read(x, y);
        float edge = 350;
        if (y > edge)
            c += bay(x, y, d) * sm(350, 353, y) * mixf(1, sm(355, 446, y), sm(468, 330, x));
    }
    c += poppy * (.051f * bell((x - 606) / 219, (y - 345) / 37));
    // Light scattered by the mist under the wave.
    c += jade *
         (.037f * bell((x - 414) / 70, (y - 235) / 122) + .039f * bell((x - 537) / 137, (y - 133) / 101));
    c += ice * (.077f * bell((x - 679) / 58, (y - 213) / 81));
    c += sun * (.052f * bell((x - 634) / 88, (y - 262) / 32));
    float dx = x - 632, dy = y - 257;
    c += amber * (bell(dx / 13, dy / 13) * .33f + bell(dx / 51, dy / .54f) * .72f +
                  bell(dx / .51f, dy / 18) * .58f + bell(dx / 3, dy / 3) * 8);
    return c;
}
} // namespace tide
static V3 radiance(V3 d) {
    return tide::scene(480 + 720 * d.x / d.z, 270 - 720 * d.y / d.z);
}
