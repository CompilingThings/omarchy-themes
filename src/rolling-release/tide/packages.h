// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once
namespace tide {
// A stencil cut into the single largest consignment.
static bool manifest(float x, float y) {
    // PKG, hand-drawn in a square industrial hand.
    x = (x + .641f) * 13.2f;
    y = (y + .25f) * 13.2f;
    if (x < 0 || y < 0 || y >= 7 || x >= 17)
        return false;
    if (x < 5)
        return x < 1 || ((y < 1 || fabsf(y - 3.35f) < .51f) && x < 4.32f) || (x > 4 && y > .56f && y < 3.33f);
    if (x < 6)
        return false;
    if (x < 11)
        return x < 7 || fabsf((x - 6) * .84f + y - 4.1f) < .73f ||
               (y > 2.19f && fabsf(y - 1.13f * (x - 7.f) - 2.92f) < .74f);
    if (x < 12)
        return false;
    return (x < 13 && y > .5f && y < 6.48f) || ((y < 1 || y > 6) && x > 12.56f && x < 16.43f) ||
           (x > 16 && ((y > .53f && y < 1.83f) || (y > 3.07f && y < 6.48f))) ||
           (x > 14.31f && y > 3.07f && y < 4.08f);
}
// Orthographic projection, local face coordinates in [-1,1]. Leave the
// compartment translucent so strands behind the cargo show through the glass.
struct Package {
    P p;
    float size, opacity, power;
    V3 dye;
    int seed;
    void face(V3 normal, V3 u, V3 v, int axis) const {
        P mid = p + normal * (size * .5f);
        u *= size * .5f;
        v *= size * .5f;
        float rx = fabsf(u.x) + fabsf(v.x), ry = fabsf(u.y) + fabsf(v.y);
        float det = u.x * v.y - u.y * v.x;
        if (fabsf(det) < 1e-5f)
            return;
        int l = std::max(0, int((mid.x - rx) * scale)), r = std::min(plate.w - 1, int((mid.x + rx) * scale));
        int a = std::max(0, int((mid.y - ry) * scale)), b = std::min(plate.h - 1, int((mid.y + ry) * scale));
        float light = sat(.31f + .71f * dot(normal, v3(.52f, -.86f, .1f)));
        float reflect = powf(sat(dot(normal, v3(.23f, -.71f, -.665f))), 12);
        V3 paint = dye * (.026f + .27f * light * light) + ice * (.16f * reflect);
        V3 frame = mix(dye, ice, .16f + .39f * light) * (.47f + 1.26f * light);
        V3 base = ink * (1.2f + .6f * light) + sea * (.009f + .044f * light);
        // Average the coverage of fine straps and stencilled letters before
        // compositing each pane of glass onto the luminous current.
        int samples = size < 3 ? 2 : 3;
        float weight = 1.f / (samples * samples);
        for (int j = a; j <= b; j++)
            for (int i = l; i <= r; i++) {
                V3 &dst = plate.p[j * plate.w + i];
                V3 colour{};
                float cover = 0;
                for (int sy = 0; sy < samples; ++sy) {
                    for (int sx = 0; sx < samples; ++sx) {
                        float x = (i + (sx + .5f) / samples) / scale - mid.x;
                        float y = (j + (sy + .5f) / samples) / scale - mid.y;
                        float s = (x * v.y - y * v.x) / det, t = (u.x * y - u.y * x) / det;
                        float f = fabsf(s), g = fabsf(t), edge = 1 - fmaxf(f, g);
                        if (edge < 0)
                            continue;
                        float luster = gauss((t + .4f * s + .53f) * 5);
                        float fade = .55f + .71f * edge + .4f * luster;
                        V3 col = base + paint * fade;
                        float alpha = size >= 13 ? .86f : .67f;
                        float shade = 1;
                        bool lit = edge < fmaxf(.052f, .62f / size);
                        if (size > 4) {
                            if (edge < .14f)
                                col = base * .31f;
                            if (edge < .078f)
                                alpha = .93f;
                            if (edge > .15f && edge < .176f)
                                col = paint * 1.7f;
                            if (f > .75f && g > .75f) {
                                col = base * 1.7f;
                                lit = fabsf(s) > .932f || g > .932f;
                            }
                            if (size > 7) {
                                // Recessed bands around each crate and a small manifest seal.
                                float band = axis == 0 ? g : f;
                                if (band < .152f)
                                    col = base * .4f + paint * .42f;
                                if (fabsf(band - .141f) < .013f)
                                    col = frame * .36f;
                                if (axis == 1 && g < .035f)
                                    col = base * .21f;
                                if (f > .824f && g > .824f && f < .916f && g < .916f)
                                    lit = true;
                                if (axis != 1 && g < .105f && f < .108f)
                                    col = frame * (f > .069f || g > .067f ? 1 : .32f);
                                if (axis != 1 && s > .32f && s < .723f && t > .23f && t < .62f) {
                                    col = base * .33f;
                                    if (s > .363f && s < .664f && t > .28f && t < .56f)
                                        col = frame *
                                              (t < .375f ? .95f : (fr((s + .07f) * 19) < .52f ? .62f : .11f));
                                }
                                if (t < -.59f && t > -.688f && s < -.324f && s > -.734f &&
                                    fr(s * 7.4f) > .37f)
                                    lit = true;
                                if ((seed % 3) == 0 && g < .73f && f > .2f && f < .704f && s < 0 &&
                                    fr(7 * t + 1.5f * s) > .63f)
                                    col *= .58f;
                            }
                        }
                        if (size > 12) {
                            float bevel = fminf(.11f, 1.33f / size);
                            lit = edge < bevel;
                            shade = (.57f + .48f * sm(.83f, -.78f, t));
                            // Refracted interior, brushed rails and paired retaining clips.
                            col += dye * (.035f * (.49f + gauss((s + t) * 2.35f)) +
                                          .084f * gauss((s + .59f * t + .58f) * 9));
                            col += ice * (.049f * gauss((s + .59f * t + .66f) * 32));
                            float rib = fabsf((axis == 0 ? g : f) - .763f);
                            if (rib < .036f && edge > .106f)
                                col = base + (rib > .022f ? paint : frame * .11f);
                            if (edge > .072f && edge < .1f)
                                col = frame * (edge < .087f ? .31f : .093f);
                            if (f > .644f && g > .64f && edge > bevel) {
                                float r = hypotf(f - .82f, g - .82f);
                                col = base + .18f * frame * sm(.14f, .19f, r);
                                if (r < .037f)
                                    col = frame * (.69f - .44f * sm(.815f, .855f, t));
                                if (fabsf(f - g) < .024f && r > .069f && g < .81f)
                                    col = paint;
                            }
                            if (g > .822f && g < .883f && f < .53f && fr(21 * s) > .51f)
                                col = frame * .26f;
                            if (axis == 2 && seed == 51 && size > 50 && g < .473f && f < .71f) {
                                col = ink * .63f + dye * (.031f + .041f * gauss(s));
                                if (f > .688f || g > .451f)
                                    col = amber * .31f;
                                if (manifest(s, t))
                                    col = amber * 3.55f;
                                alpha = .98f;
                            }
                            if (axis == 1 && f < .23f && g < .683f && size > 21) {
                                col = base * .34f + paint * (.54f + .41f * gauss(t * 3));
                                if (f > .19f || g > .644f)
                                    col = amber * .96f;
                                else if (fr((t + .6f * s) * 7) > .68f && g > .14f)
                                    col = frame * .29f;
                                else if (g < .112f && f < .063f)
                                    col = amber * 1.82f;
                            }
                        }
                        if (lit)
                            col = frame * 1.49f * shade * (.68f + .32f * gauss((s - t) * 2) + .63f * luster);
                        if (size > 12)
                            col *= .69f + .72f * gauss((f - .97f) * 27) + .62f * gauss((t + .93f) * 19);
                        cover += alpha;
                        colour += col;
                    }
                }
                dst = dst * (1 - opacity * cover * weight) + colour * (power * opacity * weight);
            }
    }
    void draw(float roll, float yaw, float pitch) const {
        P x = pt(cosf(roll), sinf(roll)), y = pt(-sinf(roll), cosf(roll)), z = v3(0, 0, 1);
        P u = x * cosf(yaw) + z * sinf(yaw), v = y * cosf(pitch) + cross(u, y) * sinf(pitch), w = cross(u, v);
        face(u.z > 0 ? -u : u, w, v, 0);
        face(v.z > 0 ? -v : v, u, w, 1);
        face(w.z > 0 ? -w : w, u, v, 2);
    }
};
static void cargo(P p, float side, float angle, V3 col, float opacity, float power, Rng &r) {
    Package pkg{p, side, opacity, power, col, int(r.f() * 369)};
    float yaw = .18f + .91f * r.f(), pitch = .14f + .55f * r.f();
    pkg.draw(angle, yaw, pitch);
}
} // namespace tide
