// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Attractor: six rules of chaos. Usage: render out.png scene width steps-in-millions
#include "base.h"
#include "palette.h"
#include "scenes.h"
int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render out.png scene width steps-in-millions\n"); return 2; }
    int W = std::atoi(argv[3]); Canvas c(W, W * 9 / 16); float expo = 1, bloom = .2f; void (*f[6])(Canvas&, double, float&, float&) = {silk, butterfly, bloomed, coil, veil, propeller};
    f[std::clamp(std::atoi(argv[2]), 1, 6) - 1](c, std::atof(argv[4]) * 1e6, expo, bloom);
    if (!finish(c, argv[1], expo, bloom)) { std::fprintf(stderr, "could not write %s\n", argv[1]); return 1; }
}
