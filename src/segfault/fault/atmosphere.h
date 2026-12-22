// SPDX-FileCopyrightText: 2026 CompilingThings
// SPDX-License-Identifier: MIT
#pragma once

// A sheet of ionised vapour fills the fault. Sample the silhouette of the
// opening where a ray enters and the boiling light as it disappears.
static V3 air(V3 o, V3 d, float t, float &tr) {
    if (t >= T_FAR)
        return {};
    V3 p = o + d * t;
    float u = d.x / d.z;
    float hot = sq(sm(.31f, .012f, fabsf(u - .095f)));
    float horizon = sq(1 - expf(-t * .00180f));
    float scatter = expf(-sq((u - .51f) * 4.1f));
    V3 haze = mix(silver * (.058f + .189f * scatter), fire * .27f, hot);
    tr = 1 - horizon;
    V3 L = haze * horizon;
    if (p.y < 20 && t < 1970) {
        float depth = -p.y;
        V3 lip = o + d * fminf(t, 55.f / (-d.y));
        float r = gap(lip);
        float g = gap(p);
        float fade = 1 - sm(530, 1970, t);
        float envelope = sm(-16, 12, r) * sm(-20, 12, depth);
        float n = fbm2((lip.x + lip.z * .18f) * .095f, lip.z * .039f, 5);
        float f = fbm2(lip.x * .11f + n * 3, lip.z * .063f + n * 4, 5);
        float wind = fbm2(lip.x * .27f + f * 2.3f, lip.z * .051f - f * 2, 4);
        float core = sq(sm(-5, 41, r + 14 * f - 6));
        float blaze = .32f * n + .95f * f + .68f * wind;
        float height = depth + 26 * (blaze - .83f);
        float a = sm(-10, 16, g);
        float mist = expf(.061f * fminf(height, 74)) * .019f;
        float power = mist * envelope * fade * (.17f + .21f * core + .02f * a) * (.35f + blaze);
        float glare = sm(26, 78, height + 16 * core + 6 * a);
        V3 tint = mix(mix(alarm, fire, .26f), mix(brass, fire, .37f), glare);
        L += tint * power * (1 - horizon);
        L += fire * (envelope * fade * (.15f * sm(.76f, 1.51f, blaze)) * (1 - horizon));
        float firelight = sm(92, 260, t) * sm(-42, 8, r) * sm(-14, 19, depth + 12);
        L += fire * (.26f * firelight * fade * sm(.56f, 1.49f, blaze));
        float ash = sm(.88f, 1.31f, blaze) * envelope * fade * sm(180, 55, depth);
        L = mix(L, mix(fire, brass, glare) * (.12f + .58f * glare), ash * .41f);
        // Columns of gold through cooler eddies above the far field.
        V3 q = o + d * fminf(t, 94.f / (-d.y));
        float k = gap(q);
        float g1 = nightCloud(q.x * .07f + n, q.z * .031f + wind, 5);
        float g2 = nightCloud(q.x * .13f + g1 * 3.62f, q.z * .036f + f + g1 * 3, 6);
        float crack = nightCloud(q.x * .25f + g2 * 1.7f, q.z * .22f + g1 * 3, 5);
        float fold = g2 * .92f + g1 * .58f + crack * .27f;
        float spine = sm(17, 46, k + 13 * fold + 9 * blaze - 8) * sm(15, 74, depth);
        float flux = .52f + sm(-.16f, .32f, fold) + .41f * sm(.038f, 0, fabsf(fold));
        L += BRIGHT_GREEN * (spine * fade * flux * .95f);
        float plume = sm(-20, 9, k) * sm(-12, 34, depth) * sm(-.1f, .33f, fold);
        L += mix(alarm, fire, .49f) * (.41f * plume * fade);
        tr *= 1 - .44f * plume * fade;
        tr *= expf(-power * 2.45f);
    }
    return L;
}
