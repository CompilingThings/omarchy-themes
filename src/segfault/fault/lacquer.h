// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// Printed bands, anodised covers, grooves for the contacts and recessed
// hex fasteners. All coordinates stay attached when an array overturns.
static void lacquer(const Prim &pr, const Hit &h, float u, float v, float w, float l, float du, float dv,
                    float t, Surf &s) {
    int a = h.face % 3;
    float seed = h1(pr.seed);
    float edge = fminf(du, dv);
    if (t < 340) {
        float patina = n2(u * 3.4f, v * 21.7f) + n2(u * .62f, v * 3.46f);
        s.alb *= .76f + .27f * patina;
        s.rough += .16f * (patina - .91f);
        if (edge > .058f && edge < .089f)
            s.alb *= .17f;
    }
    if (pr.mat == BUS && a == 2 && edge > .16f) {
        float f = fr(u * 2);
        if (f < .4f)
            s.alb *= .25f;
        if (f < .15f)
            s.emis += alarm * (.21f + .56f * seed);
    }
    if ((pr.mat == PLATE || pr.mat == CHIP || pr.mat == STAR) && edge > .105f) {
        float m = pr.mat == STAR ? .69f : .18f;
        float radius = pr.mat == STAR ? .119f : .067f;
        float q = fmaxf(fabsf(du - m), fabsf(dv - m));
        float r = sqrtf(sq(du - m) + sq(dv - m));
        if (r < radius * 1.22f) {
            s.alb = r > radius || q < .44f * radius ? DARKER_BACKGROUND : FOREGROUND * .33f;
            return;
        }
        if (pr.mat != STAR && seed > .81f && edge < .168f)
            s.alb = brass * .43f;
    }
    if (pr.mat == PLATE && a != 1 && w > .39f && l > .4f && edge > .12f) {
        if (edge < .18f)
            s.alb *= .17f;
        if (dv > .23f && du > .25f && dv < .37f && v > 0) {
            s.emis += seed > .63f ? alarm * 1.1f : brass * .16f;
            if (fr(u * 3.f) > .68f)
                s.emis *= .07f;
        } else if (du > .32f && dv > .45f) {
            float f = fr(u * 4.5f);
            s.alb *= f < .22f ? .16f : f < .39f ? 1.47f : .59f;
            if (dv < .53f && seed > .41f)
                s.emis = fire * .63f;
        }
    }
    if (pr.mat == CHIP && a == 1 && edge > .084f && l > .41f) {
        float f = fr(v * 2.11f);
        float id = h2(pr.seed, floorf(v * 2.11f));
        s.alb *= f < .34f ? .16f : f < .41f ? 1.53f : .66f;
        if (f < .17f && id > .36f)
            s.emis = seed < .78f ? brass * (id * .75f) : ice * id;
    }
    if (pr.mat == STAR && h.face == 1) {
        float z = fabsf(v), x = fabsf(u);
        if (edge > .19f && edge < .239f) {
            s.alb = DARKER_BACKGROUND;
            s.emis = silver * .017f;
        }
        float bed = fmaxf(x - 3.72f, fmaxf(z - 1.89f, .707f * (x + z - 5.23f)));
        if (bed < 0) {
            s.alb *= .47f;
            if (bed > -.047f)
                s.emis += brass * .22f;
        }
        // Seven dogleg traces fan out from the contacts on each side.
        if (z > 2.19f && z < 3.61f) {
            float at = x - .59f * sat((z - 2.66f) / .59f);
            float i = floorf((at - .12f) / .51f);
            float dx = at - (.375f + .51f * i);
            if (i >= 0 && i < 7) {
                if ((fabsf(dx) < .041f && z > 2.37f) || (fabsf(dx) < .158f && z > 3.31f)) {
                    s.emis += mix(fire, brass, .26f) * (.29f + .12f * h1(i + 62));
                    s.alb = brass * .51f;
                }
                float pad = sq(z - 2.37f) + sq(dx);
                if (pad < .015f)
                    s.emis = flame * (pad > .0025f ? .52f : .058f);
            }
        }
    }
    if (pr.mat == MEMORY && a == 1 && edge > .46f && w > 1.03f && l > 1.13f) {
        // Two fields of memory cells, flanking the readout spine.
        float x = fabsf(u) / (w - .46f), y = v / (l - .46f);
        float cellx = x * 5, celly = (1 + y) * 4;
        float id = h2(pr.seed + floorf(cellx), floorf(celly));
        if (x < .11f) {
            s.alb = ink * .25f;
            if (x > .072f)
                s.emis += silver * (.013f + seed * .065f);
            if (x < .034f && fr(celly) > .26f && id > .52f)
                s.emis += alarm * (id * .78f);
        } else if (x < .88f) {
            if (fr(cellx) < .11f || fr(celly) < .11f)
                s.alb *= .17f;
            else
                s.alb *= .36f + 1.52f * id;
            if (fr(celly) < .22f && id > .77f)
                s.emis += brass * .14f;
        } else if (x > .915f && fr(celly) > .19f) {
            s.alb = brass * .86f;
            s.emis += (seed < .5f ? silver : brass) * (.023f + sq(id) * .28f);
        }
    }
    if (pr.mat == UNDER && a != 1) {
        if (du < .28f && du > .115f) {
            s.emis += fire * (1.16f + 2 * seed);
        } else if (dv < .56f) {
            s.alb = ink * .24f;
            if (fr(u * 2.36f) > .42f)
                s.emis += brass * 1.38f;
        } else if (fabsf(u) < .65f) {
            float q = fr(v * .51f), x = fabsf(u);
            if (x < .43f)
                s.alb *= .08f;
            if (x < .22f && q < .19f)
                s.emis += flame * (seed * 2);
            if (x > .51f)
                s.emis += fire * .8f;
        }
    }
}
