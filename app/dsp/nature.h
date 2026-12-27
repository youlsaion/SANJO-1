/* SPDX-License-Identifier: MPL-2.0
 * Sanmun courtyard. Private to sanmun.h. All clocks are local so a
 * change of ambience never consumes a musical or string noise draw. */
#pragma once

typedef struct {
    float phase, step, amp, decay, pan, rise;
} courtyard_mode_t;

typedef struct {
    float low, mid, high, foam, ripple;
} bank_t;

typedef struct {
    uint32_t random, frames;
    int weather, flutter, drops, rest, echo;
    unsigned slot;
    float gain, gust, target, flutter_amp, rustle, pan, drift, flow, clink;
    bank_t bank[2];
    courtyard_mode_t water[4], bronze[5];
} courtyard_t;

#ifdef SANJO_NATURE
int nature_mask = 7; /* Offline solo bus only. */
#else
enum { nature_mask = 7 };
#endif

static inline float field_rand(courtyard_t *a)
{
    a->random = a->random * 1664525u + 1013904223u;
    return (float)(a->random >> 8) * (1.0f / 16777216.0f);
}

static void eave_strike(courtyard_t *a, float force)
{
    static const float hz[] = { 1046, 1047.6f, 2538, 3981, 6097 };
    static const float weight[] = { 1, 0.46f, 0.68f, 0.44f, 0.34f };
    static const float loss[] = { 0.999969f, 0.999957f, 0.99994f, 0.99988f, 0.99962f };
    float edge = 0.5f + field_rand(a);
    for (int i = 0; i < 5; ++i) {
        courtyard_mode_t *m = &a->bronze[i];
        m->step = hz[i] / EN_SR;
        m->decay = loss[i];
        m->rise += force * weight[i] * (i < 2 ? 1 : edge);
    }
    a->clink = force;
}

/* One tick per 128 frames. The clapper needs a sustained gust and
 * room in the phrase. A rebound can follow before the wind subsides. */
static void courtyard_tick(courtyard_t *a, int quiet)
{
    if (--a->weather <= 0) {
        a->weather = 380 + (int)(field_rand(a) * 980);
        a->target = a->frames == 0 ? 0.84f : 0.08f + 0.92f * field_rand(a);
        a->drift = field_rand(a) - 0.5f;
    }
    if (--a->flutter <= 0) {
        a->flutter = 9 + (int)(field_rand(a) * 64);
        a->flutter_amp = field_rand(a);
    }
    a->gust += 0.004f * (a->target - a->gust);
    a->rustle += 0.027f * (a->flutter_amp - a->rustle);
    a->pan += 0.002f * (a->drift - a->pan);
    a->flow += 0.008f * (a->flutter_amp - a->flow);
    if (--a->drops <= 0) {
        courtyard_mode_t *m = &a->water[a->slot++ & 3u];
        float r = field_rand(a);
        m->phase = m->amp = 0;
        m->step = (285 + 1460 * r * r) / EN_SR;
        m->rise = (0.054f + 0.25f * field_rand(a)) * (1 - 0.55f * r);
        m->decay = 0.9985f - 0.0016f * field_rand(a);
        m->pan = 1.6f * field_rand(a) - 0.8f;
        float gap = field_rand(a);
        a->drops = 5 + (int)(gap * gap * 40);
    }
    if (a->rest > 0) a->rest--;
    if (a->echo > 0 && --a->echo == 0 && quiet)
        eave_strike(a, 0.11f + 0.12f * field_rand(a));
    if (!a->rest && quiet && a->gust > 0.54f && field_rand(a) < 0.014f) {
        eave_strike(a, 0.26f + 0.24f * a->gust);
        a->rest = 2950 + (int)(field_rand(a) * 3700);
        float bounce = field_rand(a);
        if (bounce < 0.55f || a->gust > 0.79f)
            a->echo = 105 + (int)(bounce * 230);
    }
}

static inline float courtyard_ring(courtyard_mode_t *m)
{
    float energy = 0.012f * m->rise;
    m->rise = m->rise < 1e-9f ? 0 : m->rise - energy;
    m->amp = m->amp * m->decay + energy;
    m->phase += m->step;
    if (m->phase >= 1) m->phase -= 1;
    return m->amp * sine(m->phase);
}

static inline float bank_sample(bank_t *b, float leaf, float stream, float gust, float rustle)
{
    b->low += 0.013f * (leaf - b->low);
    b->mid += 0.071f * (leaf - b->mid);
    b->high += (0.19f + 0.29f * gust) * (leaf - b->high);
    b->foam += 0.36f * (stream - b->foam);
    b->ripple += 0.091f * (stream - b->ripple);
    float wind = 1.12f * (b->mid - b->low) + rustle * (b->high - b->mid);
    return ((nature_mask & 1) ? gust * wind : 0)
         + ((nature_mask & 2) ? 0.17f * b->foam + 0.44f * b->ripple : 0);
}

static inline void courtyard_sample(courtyard_t *a, unsigned j, float level, int quiet)
{
    a->gain += 0.00015f * (level - a->gain);
    if (!level && a->gain < 1e-7f) {
        if (a->gain > 0) {
            a->echo = 0;
            a->clink = 0;
            for (int i = 0; i < 5; ++i)
                a->bronze[i].amp = a->bronze[i].rise = 0;
        }
        a->gain = 0;
        return;
    }
    if (!(a->frames & 127u)) courtyard_tick(a, quiet && level > 0);
    a->frames++;
    float left = 0, right = 0, bell = 0;
    for (int i = 0; i < 4; ++i) {
        courtyard_mode_t *m = &a->water[i];
        if (m->amp + m->rise < 0.00001f) continue;
        m->step *= 1.000085f;
        float x = courtyard_ring(m);
        left += x * (1 + m->pan);
        right += x * (1 - m->pan);
    }
    for (int i = 0; i < 5; ++i) {
        courtyard_mode_t *m = &a->bronze[i];
        if (m->amp + m->rise > 0.00001f) bell += courtyard_ring(m);
    }
    float leaf = 2 * field_rand(a) - 1;
    float spray = 2 * field_rand(a) - 1;
    float breeze = 0.12f + a->gust * a->gust;
    float flutter = 0.06f + 0.89f * a->rustle * a->rustle;
    float flow = 0.72f + 0.46f * a->flow;
    float l = bank_sample(a->bank, leaf, spray * flow, breeze * (1 + a->pan), flutter);
    float r = bank_sample(a->bank + 1, 0.6f * leaf + 0.8f * (2 * field_rand(a) - 1),
                          (2 * field_rand(a) - 1) * flow, breeze * (1 - a->pan), flutter);
    bell += a->clink * leaf;
    if (a->clink > 1e-6f) a->clink *= 0.984f;
    else a->clink = 0;
    if (!(nature_mask & 4)) bell = 0;
    if (!(nature_mask & 2)) left = right = 0;
    mixl[j] += a->gain * (l + left + 0.81f * bell);
    mixr[j] += a->gain * (r + right + 1.14f * bell);
    rsend[j] += a->gain * (0.86f * bell + 0.09f * (l + r + left + right));
}
