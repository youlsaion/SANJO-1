/* SPDX-License-Identifier: MPL-2.0
 * Sanmun courtyard. Private to sanmun.h. All clocks are local so a
 * change of ambience never consumes a musical or string noise draw. */
#pragma once

/* 128 frames per weather tick. No second noise generator or delay line. */
#define FIELD_TICKS 1723u
volatile uint32_t en_chime_hit;

typedef struct {
    float phase, step, amp, decay, pan, rise;
    float quadrature, rotation;
} courtyard_mode_t;

typedef struct {
    float low, mid, high, foam, ripple, deep, stone, splash;
    float breeze, near, current;
} bank_t;

typedef struct {
    uint32_t random, frames, sea_phase;
    int weather, flutter, drops, rest, echo;
    unsigned slot;
    float eaves, stream, leaves;
    unsigned remaining;
    float blend, from_gain, from_eaves, from_stream, from_leaves;
    float rain, sea, from_rain, from_sea;
    float angle, sway, rebound, spray, canopy, flick;
    int rush, cluster;
    float swell;
    float gain, gust, target, flutter_amp, rustle, pan, drift, flow, clink;
    bank_t bank[2];
    courtyard_mode_t water[4], bronze[5];
} courtyard_t;

static inline float field_rand(courtyard_t *a)
{
    a->random = a->random * 1664525u + 1013904223u;
    return (float)(a->random >> 8) * (1.0f / 16777216.0f);
}

static void eave_strike(courtyard_t *a, float force)
{
    /* Separate serial so a simultaneous low note cannot erase the hit. */
    if (par[P_EAVES] && par[P_BARAM] && en_playing && !en_frozen) {
        ++en_chime_hit;
        /* One bright strike cell even at low Baram. Only the display
         * gets this accent. The remaining tail follows the audio peak. */
        if (ink_peak[3] < .32f) ink_peak[3] = .32f;
    }
    static const float hz[] = { 1046, 1048.3f, 2574, 3911, 5843 };
    static const float weight[] = { 0.88f, 0.62f, 0.65f, 0.52f, 0.31f };
    static const float loss[] = { 0.999974f, 0.999967f, 0.999952f, 0.99991f, 0.99968f };
    /* A glancing blow excites one side of the split fundamental.
     * The return stroke hits the opposite wall of the same bell. */
    float side = a->angle > 0 ? -1.0f : 1.0f;
    a->angle = side * (0.25f + 0.65f * field_rand(a));
    float edge = 0.42f + 0.55f * field_rand(a) + force;
    for (int i = 0; i < 5; ++i) {
        courtyard_mode_t *m = &a->bronze[i];
        /* Fixed-frequency bronze uses a coupled oscillator. No table
         * lookup or trigonometry in the sample loop for these modes. */
        m->rotation = 2 * sine(0.5f * hz[i] / EN_SR);
        if (m->amp + m->rise < 0.00001f) {
            m->phase = 0;
            m->quadrature = 1;
        }
        m->decay = loss[i];
        float colour = i == 0 ? 1 + 0.38f * a->angle :
                       i == 1 ? 1 - 0.47f * a->angle : edge * (0.74f + 0.46f * field_rand(a));
        m->rise += force * weight[i] * colour;
    }
    a->clink = 0.68f * force;
}

/* One tick per 128 frames. The clapper needs a sustained gust and
 * room in the phrase. A rebound can follow before the wind subsides. */
static void courtyard_tick(courtyard_t *a, int quiet)
{
    if (--a->weather <= 0) {
        a->weather = 380 + (int)(field_rand(a) * 980);
        /* Let the first gust develop during the opening gong tail. */
        if (!a->frames) a->weather += 1610;
        a->target = a->frames == 0 ? 0.84f : 0.08f + 0.92f * field_rand(a);
        a->weather -= 100 * take.weather;
        a->target = fm_clampf(a->target + .075f * (float)take.weather, .04f, 1);
        a->drift = field_rand(a) - 0.5f;
    }
    if (--a->flutter <= 0) {
        a->flutter = 9 + (int)(field_rand(a) * 64);
        a->flutter_amp = field_rand(a);
    }
    a->gust += 0.004f * (a->target - a->gust);
    a->rustle += 0.027f * (a->flutter_amp - a->rustle);
    a->pan += 0.002f * (a->drift - a->pan);
    /* Water has its own pace. An eddy raises the broken surface and
     * briefly increases the density of bubbles at the rocks. */
    if (--a->rush <= 0) {
        a->rush = 45 + (int)(field_rand(a) * 310);
        a->swell = fm_clampf(field_rand(a) + .08f * (float)take.weather, 0, 1);
        if (take.active && score == EN_RAIN) {
            static const float water[] = {.10f,.36f,.73f,.44f,.07f};
            a->swell = water[take.section] + .26f * a->swell;
        }
        if (take.active && score == EN_SEA) a->rush += 320 + 90 * take.weather;
    }
    a->flow += 0.014f * (a->swell - a->flow);
    a->spray *= 0.92f;
    a->canopy += 0.0017f * (a->gust - a->canopy);
    if (a->flick > 1e-6f) a->flick *= 0.89f;
    if (field_rand(a) < 0.021f * a->gust) a->flick = field_rand(a);
    a->sway += 0.018f * (a->angle - a->sway);
    if (a->angle > 1e-6f || a->angle < -1e-6f) a->angle *= 0.994f;
    if (--a->drops <= 0) {
        courtyard_mode_t *m = &a->water[a->slot++ & 3u];
        float r = field_rand(a);
        m->phase = m->amp = 0;
        m->step = (255 + 2040 * r * r) / EN_SR;
        m->rise = (0.035f + 0.21f * field_rand(a)) * (1 - 0.55f * r);
        m->decay = 0.99872f - 0.0018f * r - 0.0012f * field_rand(a);
        m->pan = 1.6f * field_rand(a) - 0.8f;
        float gap = field_rand(a);
        a->spray = 0.17f + 0.83f * gap;
        a->drops = 5 + (int)(gap * gap * (57 - 34 * a->flow));
        if (a->rain > 0) {
            /* Stagger close roof taps over a wider sheet of rain. */
            m->step += a->rain * ((640 + 2900 * r) / EN_SR - m->step);
            m->rise *= 1 + .35f*a->rain;
            m->decay += a->rain * (.994f - .004f * r - m->decay);
            int gap_rain = 2 + (int)(gap * gap * (22 - 18 * a->flow));
            a->drops += (int)(a->rain * (gap_rain-a->drops));
        }
        if (a->sea > 0) {
            m->rise *= 1 - .92f*a->sea;
            a->drops += (int)(35*a->sea);
        }
    }
    if (a->rest > 0) a->rest--;
    if (a->echo > 0 && --a->echo == 0 && quiet) {
        eave_strike(a, a->rebound);
        if (--a->cluster > 0 && a->gust > 0.45f) {
            a->echo = 129 + (int)(field_rand(a) * 118);
            a->rebound *= 0.56f;
        }
    }
    if (!a->rest && quiet && a->gust > 0.54f && field_rand(a) < 0.014f) {
        eave_strike(a, 0.16f + 0.23f * a->gust + 0.10f * field_rand(a));
        a->rest = 2950 + (int)(field_rand(a) * 3700);
        if (take.active && par[P_EAVES] && par[P_BARAM]) {
            take.chime_reply = 1;
            a->rest -= 440 * take.weather;
        }
        float bounce = field_rand(a);
        if (bounce < 0.62f || a->gust > 0.74f) {
            a->echo = 98 + (int)(bounce * 158);
            a->cluster = a->gust > 0.72f ? 2 : 1;
            a->rebound = 0.09f + 0.13f * field_rand(a);
        }
    }
}

static inline void courtyard_energy(courtyard_mode_t *m)
{
    float energy = 0.012f * m->rise;
    m->rise = m->rise < 1e-9f ? 0 : m->rise - energy;
    m->amp = m->amp * m->decay + energy;
}

static inline float courtyard_ring(courtyard_mode_t *m)
{
    courtyard_energy(m);
    m->phase += m->step;
    if (m->phase >= 1) m->phase -= 1;
    return m->amp * sine(m->phase);
}

/* Recompute spatial gains and channel faders at the control rate.
 * Identical clocks even when soloing. Silence also removes the send. */
static float approach(float x, int knob)
{
    x += 0.094f * ((float)knob / 70.0f - x);
    return !knob && x < 1e-6f ? 0 : x;
}

static void courtyard_mix(courtyard_t *a)
{
    a->rain = score == EN_RAIN;
    a->sea = score == EN_SEA;
    if (a->remaining) {
        float t = a->blend = smooth01((float)--a->remaining / FIELD_TICKS);
        a->rain += t * (a->from_rain - a->rain);
        a->sea += t * (a->from_sea - a->sea);
        a->eaves = t*a->from_eaves + (1-t)*par[P_EAVES]/70.0f;
        a->stream = t*a->from_stream + (1-t)*par[P_STREAM]/70.0f;
        a->leaves = t*a->from_leaves + (1-t)*par[P_LEAVES]/70.0f;
    } else {
        a->eaves = approach(a->eaves, par[P_EAVES]);
        a->stream = approach(a->stream, par[P_STREAM]);
        a->leaves = approach(a->leaves, par[P_LEAVES]);
    }
    for (int i = 0; i < 2; ++i) {
        bank_t *b = &a->bank[i];
        float side = i ? -1.0f : 1.0f;
        b->breeze = a->leaves * (0.13f + a->canopy * 0.93f) * (1 + side * a->pan);
        b->near = a->leaves * a->gust * (0.09f + 0.65f * a->rustle * a->rustle
                + a->flick * (0.37f + side * a->drift * 0.64f));
        b->current = a->stream * (0.72f + 0.50f * a->flow + side * 0.08f);
        if (a->sea > 0) {
            /* sine() takes nonnegative turns. Wrap the lagging bank
             * before interpolation, also on each 2^19-frame rollover. */
            uint32_t phase_frames = take.active ? a->sea_phase : a->frames;
            float phase = (float)(phase_frames & 0x7ffffu) / 524288 + side * .045f;
            float wave = sine(phase < 0 ? phase + 1.0f : phase);
            b->current *= 1 + a->sea * (.10f + .72f * wave);
        }
        b->current *= 1 + a->rain * (-.56f + .54f * a->flow);
    }
}

static inline float bank_sample(bank_t *b, float leaf, float water, float spray, float rain)
{
    /* Distant canopy under the close, shorter leaf transients. */
    b->low += 0.009f * (leaf - b->low);
    b->mid += 0.060f * (leaf - b->mid);
    b->high += 0.36f * (leaf - b->high);
    float wind = b->breeze * (b->mid - b->low) + b->near * (b->high - b->mid);
    /* A deep current, ripples and turbulent splash on a stone. */
    b->deep += 0.027f * (water - b->deep);
    b->ripple += 0.105f * (water - b->ripple);
    b->foam += 0.47f * (water - b->foam);
    b->stone += 0.128f * b->splash;
    b->splash += 0.128f * (water - b->stone - 0.34f * b->splash);
    float stream = .57f * b->deep + .28f * b->ripple
         + (.085f + .18f * spray) * (b->foam - b->ripple) + .099f * b->splash;
    if (rain > 0)
        stream += rain * (.24f*(b->foam-b->deep) + .075f*(water-b->foam) - stream);
    return wind + b->current * stream;
}

static inline void courtyard_sample(courtyard_t *a, unsigned j, float level, int quiet)
{
    a->gain += 0.00015f * (level - a->gain);
    if (!level && a->gain < 1e-7f && !(a->remaining && en_playing && !en_frozen)) {
        if (a->gain > 0) {
            a->echo = 0;
            a->clink = 0;
            for (int i = 0; i < 5; ++i)
                a->bronze[i].amp = a->bronze[i].rise = 0;
        }
        a->gain = 0;
        return;
    }
    if (!(a->frames & 127u)) {
        courtyard_tick(a, quiet && level > 0);
        courtyard_mix(a);
        if (take.active && a->sea > 0)
            a->sea_phase = (a->sea_phase + (unsigned)(128 + 12 * take.weather)) & 0x7ffffu;
    }
    a->frames++;
    float left = 0, right = 0, bell = 0;
    for (int i = 0; i < 4; ++i) {
        courtyard_mode_t *m = &a->water[i];
        if (m->amp + m->rise < 0.00001f) continue;
        m->step *= 1.000058f;
        float x = courtyard_ring(m);
        left += x * (1 + m->pan);
        right += x * (1 - m->pan);
    }
    for (int i = 0; i < 5; ++i) {
        courtyard_mode_t *m = &a->bronze[i];
        if (m->amp + m->rise < 0.00001f) continue;
        courtyard_energy(m);
        m->phase += m->rotation * m->quadrature;
        m->quadrature -= m->rotation * m->phase;
        bell += m->amp * m->phase;
    }
    float leaf = 2 * field_rand(a) - 1;
    float spray = 2 * field_rand(a) - 1;
    float l = bank_sample(a->bank, leaf, spray, a->spray, a->rain);
    float r = bank_sample(a->bank + 1, 0.45f * leaf + 0.89f * (2 * field_rand(a) - 1),
                          2 * field_rand(a) - 1, a->spray, a->rain);
    bell = a->eaves * (bell + a->clink * leaf);
    if (a->clink > 1e-6f) a->clink *= 0.984f;
    else a->clink = 0;
    l += a->stream * left;
    r += a->stream * right;
    float pos = 0.14f + 0.16f * a->sway;
    mixl[j] += a->gain * (l + (1 - pos) * bell);
    /* The wind chime shares the strike row. Water and leaves stay off the grid. */
    if (!(j&7)) {
        float chime = fm_fabsf(a->gain * bell);
        if (chime > ink_peak[3]) ink_peak[3] = chime;
    }
    mixr[j] += a->gain * (r + (1 + pos) * bell);
    rsend[j] += a->gain * (0.86f * bell + 0.09f * (l + r));
}
