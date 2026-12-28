/* SPDX-License-Identifier: MPL-2.0
 * Sanmun alternate instruments. Shares the strike bank, reed state,
 * string delays and bass clock. No second ensemble running underneath. */
#pragma once

/* Cast bell and stone slab: measured in multiples of the chosen pitch,
 * artistic profiles rather than transcriptions of museum instruments. */
static void chime_start(int stone, float velocity, float shine)
{
    static const float ratios[2][7] = {
        {1, 1.00245f, 1.526f, 2.051f, 2.78f, 4.19f, 6.54f},
        {1, 1.42f, 2.69f, 3.96f, 5.23f, 6.91f, 8.38f}
    };
    static const float levels[2][7] = {
        {1, .38f, .24f, .54f, .29f, .30f, .15f},
        {1, .09f, .49f, .25f, .32f, .15f, .21f}
    };
    static const float seconds[2][7] = {
        {8, 5.9f, 2.55f, 3.55f, 1.4f, 1.15f, .46f},
        {3.7f, .44f, 1.8f, .92f, .67f, .4f, .16f}
    };
    int offset = score == EN_PALACE ? steps[temple.degree % nsteps] : 0;
    float hz = mtof(tuned((stone ? 72 : 60) + par[P_ROOT] + offset));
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
    /* Slab contact leads the pitched ring. The bronze mallet stays soft. */
    temple.mallet += .205f * (temple.hit_lp - temple.mallet);
    float contact = stone ? .81f * (temple.hit_lp - temple.mallet) : .36f * temple.mallet;
    float x = (stone ? 1.44f : .82f) * temple.strike * temple.hit_lp;
    for (int i = 0; i < 7; ++i) {
        gong_mode_t *g = &temple.gong[i];
        if (g->amp < .00001f) continue;
        g->phase += g->inc;
        if (g->phase >= 1) g->phase -= 1;
        x += g->amp * sine(g->phase);
        g->amp *= g->decay;
    }
    return (stone ? .91f : .86f) * (temple.bloom * x + temple.strike * contact);
}

/* Piri: pressure closes a double reed asymmetrically. Two bore bands
 * give the moving harmonics a fixed nasal peak and a breathy edge. */
static inline float piri_sample(flute_t *f, float wind)
{
    /* The two reed blades close against a small pressure-dependent
     * gap. Short memory in the lip makes opening and closing unequal. */
    float p = 1 + f->ph + .0011f * wind + .023f * f->breath;
    float reed = sine(p) + (.24f + .26f * f->amp) * sine(2 * p + .085f);
    float gap = .72f + .17f * f->flutter - .24f * f->amp;
    float drive = reed * (.91f + 1.46f * f->bite) + .12f * f->membrane_bp;
    float valve = fm_clampf(drive, -.93f, gap);
    f->lip += (valve > f->lip ? .43f : .68f) * (valve - f->lip);
    float rush = wind * (.053f + .14f * f->tongue) * (1 - .61f * f->lip);
    float source = f->lip + rush;
    f->membrane += f->reed_f * f->membrane_bp;
    f->membrane_bp += f->reed_f * (source - f->membrane - .44f * f->membrane_bp);
    f->bore += f->bore_f * f->bore_bp;
    f->bore_bp += f->bore_f * (source - f->bore - .36f * f->bore_bp);
    float x = .55f * source + .35f * f->membrane_bp
            + (.12f + .0038f * bright + .18f * f->tongue) * f->bore_bp;
    f->warmth += .51f * (x - f->warmth);
    f->dc += .006f * (f->warmth - f->dc);
    f->tongue = f->tongue > 1e-6f ? f->tongue * .99949f : 0;
    f->chiff *= .99955f;
    return 1.36f * f->amp * (f->warmth - f->dc) + .22f * wind * f->chiff;
}

/* One finite left-hand gesture, cued by a gap in the conversation.
 * No musical RNG consumption. The bow continues between gestures. */
static void ajaeng_cue(int tail)
{
    float room = (float)temple.wait * step_len / EN_SR;
    temple.gesture_length = 0;
    if (!par[P_BOW] || room < 2.8f || (tail && !(temple.phrase & 1u))) return;
    float delay = tail ? 0.94f : fm_minf(room * .4f, 2.45f + .29f * temple.row);
    temple.gesture_time = -delay;
    temple.gesture_length = fm_minf(room - delay - .55f, tail ? 1.09f : 1.54f + .12f * temple.row);
    temple.gesture_weight = (tail ? 1.18f : 1) * (par[P_MODE] == MODE_PYEONGJO ? .81f : 1);
}

static float ajaeng_bend(float dt)
{
    float target = 0;
    float t = temple.gesture_time;
    if (!en_playing || en_frozen || !par[P_BOW] || temple.flute.gate > 0 ||
        temple.stage == SAN_REPLY || temple.wait <= 1)
        temple.gesture_length = 0;
    if (temple.gesture_length > 0 && t < temple.gesture_length) {
        temple.gesture_time += dt;
        if (t > 0 && par[P_SIGIMSAE]) {
            float u = t / temple.gesture_length;
            float env = smooth01(u * 3.4f) * smooth01((1 - u) * 2.55f);
            /* Press gradually, quicken, release completely to the open pitch. */
            float phase = t * (2.24f + .91f * u + .23f * sine(temple.drift));
            float wave = sine(phase) - .14f * sine(2 * phase);
            target = (.104f + .265f * wave) * (float)par[P_SIGIMSAE] * env * temple.gesture_weight;
        }
    }
    temple.bend_cents += fm_minf(1, dt * 62) * (target - temple.bend_cents);
    if (!target && temple.bend_cents < .001f && temple.bend_cents > -.001f) temple.bend_cents = 0;
    return temple.bend_cents;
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
    float friction = (b[0] - b[1]) * (.20f + .185f * reversal + .15f * saw);
    float x = saw * pressure + friction;
    b[2] += .16f * (x - b[2]);
    b[3] += .029f * b[4];
    b[4] += .029f * (b[2] - b[3] - .45f * b[4]);
    b[5] += .071f * b[6];
    b[6] += .071f * (b[2] - b[5] - .36f * b[6]);
    return .81f * b[2] + .53f * b[4] + .36f * b[6];
}
