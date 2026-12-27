/* SPDX-License-Identifier: MPL-2.0
 * Sanmun alternate instruments. Shares the strike bank, reed state,
 * string delays and bass clock. No second ensemble running underneath. */
#pragma once

/* Cast bell and stone slab: measured in multiples of the chosen pitch,
 * artistic profiles rather than transcriptions of museum instruments. */
static void chime_start(int stone, float velocity, float shine)
{
    static const float ratios[2][7] = {
        {1, 1.0031f, 1.526f, 2.051f, 2.78f, 4.19f, 6.54f},
        {1, 1.42f, 2.69f, 3.96f, 5.23f, 6.91f, 8.38f}
    };
    static const float levels[2][7] = {
        {1, .38f, .24f, .54f, .29f, .30f, .15f},
        {1, .065f, .45f, .20f, .29f, .11f, .14f}
    };
    static const float seconds[2][7] = {
        {8, 5, 3, 4, 1.9f, 1.4f, .52f},
        {3.7f, .44f, 1.8f, .92f, .67f, .4f, .16f}
    };
    float hz = mtof(tuned((stone ? 72 : 60) + par[P_ROOT]));
    for (int i = 0; i < 7; ++i) {
        gong_mode_t *g = &temple.gong[i];
        g->phase = 0;
        g->inc = hz * ratios[stone][i] / EN_SR;
        g->amp = velocity * levels[stone][i] * (i > 1 ? shine : 1);
        g->decay = fm_expf(-6.9078f / (EN_SR * seconds[stone][i]));
    }
}

static inline float chime_sample(float hiss)
{
    if (temple.gong_age > 8) return 0;
    int stone = temple.chime == 2;
    temple.hit_lp += (stone ? .63f : .31f) * (hiss - temple.hit_lp);
    temple.strike *= stone ? .992f : .996f;
    temple.bloom += (stone ? .011f : .004f) * (1 - temple.bloom);
    float x = (stone ? 1.30f : .91f) * temple.strike * temple.hit_lp;
    for (int i = 0; i < 7; ++i) {
        gong_mode_t *g = &temple.gong[i];
        if (g->amp < .00001f) continue;
        g->phase += g->inc;
        if (g->phase >= 1) g->phase -= 1;
        x += g->amp * sine(g->phase);
        g->amp *= g->decay;
    }
    return (stone ? .89f : .86f) * temple.bloom * x;
}

/* Piri: pressure closes a double reed asymmetrically. Two bore bands
 * give the moving harmonics a fixed nasal peak and a breathy edge. */
static inline float piri_sample(flute_t *f, float wind)
{
    float p = 1 + f->ph + .0013f * wind + .016f * f->breath;
    float reed = sine(p) + (.16f + .32f * f->amp) * sine(2 * p + .10f);
    float drive = reed * (.94f + 1.65f * f->amp);
    float valve = fm_clampf(drive, -.85f, .64f + .24f * f->flutter);
    f->membrane += .171f * f->membrane_bp;
    f->membrane_bp += .171f * (valve - f->membrane - .40f * f->membrane_bp);
    f->bore += .326f * f->bore_bp;
    f->bore_bp += .326f * (valve - f->bore - .32f * f->bore_bp);
    float x = .60f * valve + .32f * f->membrane_bp + (.08f + .0035f * bright) * f->bore_bp;
    f->warmth += .43f * (x - f->warmth);
    f->dc += .006f * (f->warmth - f->dc);
    f->chiff *= .99955f;
    return 1.29f * f->amp * (f->warmth - f->dc + .09f * wind) + .14f * wind * f->chiff;
}

/* Ajaeng: variable bow speed, rounded slip at the string release,
 * a brief scrape at bow reversal and two low soundboard resonances. */
static inline float ajaeng_sample(float phase, float slope, float back, float pressure, float reversal)
{
    temple.rosin = temple.rosin * 1664525u + 1013904223u;
    float noise = (float)(temple.rosin >> 8) * (2.0f / 16777216.0f) - 1;
    float p = phase >= 1 ? phase - 1 : phase;
    /* The two linear segments meet at the end of the slip. */
    float saw = fm_maxf(1 - slope * p, 1 - back * (1 - p));
    float *b = temple.bow;
    b[0] += .24f * (noise - b[0]);
    b[1] += .044f * (b[0] - b[1]);
    float friction = (b[0] - b[1]) * (.23f + .50f * reversal + .18f * saw);
    float x = saw * pressure + friction;
    b[2] += .16f * (x - b[2]);
    b[3] += .029f * b[4];
    b[4] += .029f * (b[2] - b[3] - .45f * b[4]);
    b[5] += .071f * b[6];
    b[6] += .071f * (b[2] - b[5] - .36f * b[6]);
    return .81f * b[2] + .53f * b[4] + .36f * b[6];
}
