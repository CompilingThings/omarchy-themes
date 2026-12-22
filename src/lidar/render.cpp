// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Lidar: six places seen by a laser scanner. Usage: render out.png scene width light
#include "base.h"
#include "palette.h"
#include "scenes.h"
int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render out.png scene width light\n"); return 2; }
    int W = std::atoi(argv[3]); Canvas c(W, W * 9 / 16); float expo = 1, bloom = .2f; void (*f[6])(Canvas&, float, float&, float&) = {street, cathedral, forest, bridge, city, metro};
    f[std::clamp(std::atoi(argv[2]), 1, 6) - 1](c, float(std::atof(argv[4])) / 100, expo, bloom);
    if (!finish(c, argv[1], expo, bloom)) { std::fprintf(stderr, "could not write %s\n", argv[1]); return 1; }
}
