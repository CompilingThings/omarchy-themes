// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT

#pragma once
#include "engine.h"

static V3 unit(V3 c) { return c / fmaxf(c.x, fmaxf(c.y, c.z)); }
static const V3 abyss = unit(BLUE * BLUE * BLUE * BLUE * BLUE * MAGENTA);
static const V3 lapis = unit(BLUE * BLUE * BLUE * BLUE * BLUE);
static const V3 ice = unit(CYAN * CYAN * CYAN * BLUE * BLUE);
static const V3 frost = unit(CYAN * CYAN);
static const V3 steel = unit(BLUE * BLUE * BLUE * MAGENTA),
                soot = unit(BACKGROUND * DARKER_BACKGROUND * BLUE);
static const V3 brass = unit(YELLOW * ORANGE * ORANGE);
static const V3 signal = unit(ORANGE * ORANGE * RED);
static const V3 gold = unit(YELLOW * YELLOW * ORANGE);
static inline float gauss(float a) { return expf(-a * a); }
static inline float center(float a) { return fabsf(fr(a + .5f) - .5f); }
