// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

constexpr float SHADOW = 91, CENTER_X = 515, CENTER_Y = 191;
constexpr float horizon = 347, lens = 584;
constexpr float LENS_SHIFT = (horizon - 270) / 540;
constexpr bool GROUND_PLANE = true;
constexpr float BLOOM_PROFILE[] = {.09f, .071f, .060f, .055f, .046f, .042f, .042f, .033f, .092f};
#include "strokes.h"

// Starship, in linear light. Deepen the cold blues with a sequence of filters.
const V3 ice = BLUE * CYAN * 1.64f, azure = BLUE * BLUE * BLUE * 2.42f, cobalt = azure * azure * azure,
         midnight = cobalt * cobalt;
const V3 fire = ACCENT, ruby = RED * RED, rose = MAGENTA * MAGENTA;
#include "orbit.h"
#include "flow.h"

static V3 sky(V3 d) {
    if (d.z >= -.1f)
        return azure * .025f;
    return night::read(480 - lens * d.x / d.z, horizon + lens * d.y / d.z);
}
#include "machines.h"
#include "relay.h"
static void build_scene() {
    cam = {{0, 126, 0}, {0, 0, -1}, {1, 0, 0}, {0, 1, 0}, lens / 540};
    VOL_LAMP_MIN = 19;
    DENOISE = 1;
    VIGN = .34f;
    BLOOM = 1.05f;
    FIREFLY = 21;
    T_FAR = 4200;
    FOG_S = .0029f;
    FOG_H = 106;
    FOG_AMB = azure * .097f;
    AMB_SKY = azure * .17f;
    AMB_GND = cobalt * .035f;
    SUN_ON = true;
    SUN_DIR = norm(v3(.09f, .35f, -1));
    SUN_COL = ORANGE * 2.6f;
    SUN_SOFT = .12f;
    night::heavens();
    night::gem({424.85f, 207.2f}, 1.74f, YELLOW * 6.1f, 1.5f);
    night::dab({424.85f, 207.2f}, 44, .43f, ACCENT * 2);
    night::lift();
    AIR_LIGHT = night::light;
    city();
    relay();
    route();
    coolers();
    transmitter(822, 267, 393, 8.1f);
    transmitter(694, 319, 479, 7.9f);
    transmitter(241, 310, 315, 5.4f);
}
