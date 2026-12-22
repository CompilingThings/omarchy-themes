// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
#include "palette.h"

static const V3 SUN = CYAN * v3(1.81, 1.62, 1.55), toSun = norm({.77, .22, .58});
static void build_shadows() {}
static inline V3 sunlight(V3 p) {
    return CYAN * v3(.12, .078, .064) * sm(14, 30, p.y);
}
static inline V3 mist(V3 o, V3 d, float T, float jitter, int N) {
    // Above the basin, the last strip of gold hangs in the clear air.
    float x = d.x - .36f;
    float far = sm(60, 360, T);
    return CYAN * v3(.68, .52, .51) * (far * expf(-sq(x / .36f) - sq((d.y + .012f) / .089f))) +
           GREEN * v3(.058, .2, .54) * (sm(20, 143, T) * expf(-sq((d.y + .095f) / .071f)));
}
