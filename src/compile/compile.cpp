// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

// Compile – the last hour in dry dock.
#include "ship.h"

static V3 sky(V3 d) {
    float z = dot(d, cam.fwd);
    if (z < .5f)
        return LIGHTER_BACKGROUND;
    V3 q = d * (cam.focal / z);
    return orbit(.5f + .5625f * dot(q, cam.right), .5f - dot(q, cam.up));
}

static void build_scene() {
    set_camera(norm({.48f, .21f, -.84f}) * 250, {0, 0, 0}, 30.4f);
    float roll = .39f;
    cam.right = cam.right * cosf(roll) - cam.up * sinf(roll);
    cam.up = cross(cam.fwd, cam.right);
    AMB_SKY = CYAN * .25f;
    AMB_GND = GREEN * .103f + BACKGROUND * .72f;
    SUN_ON = true;
    SUN_DIR = norm({.4f, .85f, .42f});
    SUN_COL = mix(FOREGROUND, LIGHT_FOREGROUND, .87f) * 4.9f;
    FOG_S = 0;
    AO_DIST = 3;
    TOP_CALM = .57f;
    FIREFLY = 16;
    BLOOM = .98f;
    VIGN = .44f;
    LIGHT_CUT = .13f;
    ship();
    command();
    yard();
    dryDock();
}
