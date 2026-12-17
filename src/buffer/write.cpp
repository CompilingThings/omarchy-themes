// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#include "buffer/light.h"
#include "write/pass.h"
#include "write/intake.h"
#include "write/water.h"
#include "write/air.h"
#include "write/pier.h"
#include "write/bank.h"

static void build_scene() {
    EXPOSURE = .53f;
    pass::init();
    stations();
    water::init();
    air::init();
    bank::init();
}
static V3 valley(float x, float y) {
    float coast = shore(x);
    V3 c = y < coast ? pass::read(x, y) : water::lake(x, y, coast);
    // Paint the outlets from far to near, preserving the mountain and
    // aqueduct reflections below the falling sheets.
    for (const auto &f : feeds) {
        float u = (x - f.x) * f.dir / f.size;
        if (u < -465) continue;
        float v = (y - f.y) / f.size;
        float h = v + .108f * u;
        float length = f.fall;
        if (f.id != 0 && ((h < -163 && v < length - 140) || (h > length + 48 && v > length + 158))) continue;
        V3 under = c;
        if (f.id == 0) c = pier::cabin(c, x, y);
        c = pipe(c, u, h, f.id);
        c = water::pour(c, u, h, f.id, length);
        float center = water::impact(length);
        c = water::spray(c, u + center, v - length - .108f * center, f.id);
        float fog = (.62f * sm(.44f, .03f, f.size) + .07f * sm(1, .41f, f.size));
        if (c.x != under.x)
            c = mix(c, mix(c, steel * .118f + frost * .124f, fog),
                    sm(.028f, .23f, fabsf(c.x - under.x) + fabsf(c.z - under.z)));
    }
    return air::paint(x, y, bank::paint(x, y, c));
}
