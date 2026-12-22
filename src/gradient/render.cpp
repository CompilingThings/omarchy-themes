// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
// Gradient: six views of real training. Usage: render out.png scene width samples
#include "learn.h"
#include "palette.h"
#include <functional>
#include "scenes.h"
int main(int argc, char** argv) {
    if (argc < 5) { std::fprintf(stderr, "usage: render out.png scene width samples\n"); return 2; }
    int W = std::atoi(argv[3]); Canvas c(W, W * 9 / 16); float expo = 1, bloom = .22f;
    void (*f[6])(Canvas&, int, float&, float&) = {gradient, network, embedding, boundary, epochs, descent};
    f[std::clamp(std::atoi(argv[2]), 1, 6) - 1](c, std::atoi(argv[4]), expo, bloom);
    if (!finish(c, argv[1], expo, bloom)) { std::fprintf(stderr, "could not write %s\n", argv[1]); return 1; }
}
