/* SPDX-License-Identifier: MPL-2.0
 * SANJO-1: Sanmun. Private to amb.c. Clocked in sixteenths, with
 * sample-rate resonators and a 32-frame pitch/pressure control rate. */
#pragma once

typedef struct {
    float phase, inc, amp, decay;
} gong_mode_t;
typedef struct {
    float line[512], period, lag, last, loss, attack, strength, dc;
    unsigned w, age;
    int note;
} silk_t;
typedef struct {
    float ph, pitch, target, amp, pressure, vib, slow, air_bp, air_lp;
    float inc, cutoff, gate, duration, age, bow, depth, chiff, flutter;
    int note;
} flute_t;

static struct {
    gong_mode_t gong[14];
    float strike, bloom, metal, gong_age, hit_lp;
    silk_t silk[3];
    float body[4];
    flute_t flute;
    int gong_wait, voice_wait, answer_wait, pos, row, response;
    unsigned phrase, pick;
    uint32_t seed;
} temple;

static inline float temple_noise(void)
{
    temple.seed = temple.seed * 1664525u + 1013904223u;
    return (float)(temple.seed >> 8) * (2.0f / 16777216.0f) - 1.0f;
}

static void temple_release(void)
{
    flute_t *f = &temple.flute;
    if (f->note)
        midi(0x80, f->note, 0);
    f->gate = 0;
    f->note = 0;
}

static void temple_reset(void)
{
    temple_release();
    for (int i = 0; i < 3; i++)
        if (temple.silk[i].note)
            midi(0x81, temple.silk[i].note, 0);
    unsigned char *p = (unsigned char *)&temple;
    for (unsigned i = 0; i < sizeof temple; i++)
        p[i] = 0;
    temple.seed = 0x52a57u;
    temple.gong_age = 30.0f;
    temple.answer_wait = 52;
    temple.voice_wait = 68;
}

/* Two near-unisons in the lower modes beat independently. The short,
 * dense upper modes recede before the slower low-frequency bloom. */
static void jing_strike(float velocity)
{
    static const float ratio[] = {0.675f, 1, 1, 1.498f, 1.506f, 2.04f, 2.74f,
                                  3.17f, 4.24f, 5.38f, 6.79f, 8.61f, 11.3f, 15.07f};
    static const float strength[] = {0.19f, 0.78f, 0.49f, 0.36f, 0.24f, 0.31f, 0.23f,
                                     0.19f, 0.16f, 0.13f, 0.10f, 0.09f, 0.07f, 0.055f};
    static const float life[] = {6, 16, 13, 10, 8, 8, 5, 4, 3, 2, 1.6f, 1, 0.6f, 0.32f};
    float base = mtof((float)(48 + par[P_ROOT]));
    if (base > 190.0f)
        base *= 0.5f;
    float shine = 0.5f + 0.01f * (float)par[P_HATS];
    for (int i = 0; i < 14; i++) {
        gong_mode_t *g = &temple.gong[i];
        g->phase = (float)i * 0.331f;
        g->phase -= (int)g->phase;
        g->inc = (base * ratio[i] + (i == 2 ? 0.57f : 0.0f)) / EN_SR;
        g->amp = strength[i] * velocity * (i >= 6 ? shine : 1.0f);
        g->decay = fm_expf(-6.9078f / (EN_SR * life[i]));
    }
    temple.strike = velocity;
    temple.bloom = temple.metal = temple.gong_age = 0;
    en_drum_glow[0] = 1;
    midi(0x99, 52, 94);
    midi(0x89, 52, 0);
}

static inline float jing_sample(float hiss)
{
    if (temple.gong_age > 18.0f)
        return 0;
    float sum = 0;
    temple.bloom += 0.00019f * (1.0f - temple.bloom);
    temple.metal += 0.006f * (1.0f - temple.metal);
    temple.hit_lp += 0.38f * (hiss - temple.hit_lp);
    temple.strike *= 0.99912f;
    for (int i = 0; i < 14; i++) {
        gong_mode_t *g = &temple.gong[i];
        if (g->amp < 0.00001f)
            continue;
        float env = i < 5 ? temple.bloom : temple.metal;
        sum += env * g->amp * sine(g->phase + 1.0f + 0.08f * temple.strike * hiss);
        g->phase += g->inc * (1.0f + 0.043f * (1.0f - temple.bloom));
        if (g->phase >= 1) g->phase -= 1;
        g->amp *= g->decay;
    }
    return sum + 0.7f * temple.hit_lp * temple.strike;
}

/* Plucked string with fractional delay, a lossy bridge and pitch pressure.
 * Initialize just one travelling period instead of a full noise buffer. */
static void gayageum_pick(int note, float velocity)
{
    silk_t *s = &temple.silk[temple.pick++ % 3];
    if (s->note)
        midi(0x81, s->note, 0);
    s->note = note;
    s->period = EN_SR / mtof(tuned(note)) - 0.5f;
    s->lag = s->period;
    s->age = s->w = 0;
    s->strength = velocity;
    s->last = s->dc = 0;
    s->attack = 0.14f + 0.29f * btone;
    s->loss = fm_expf(-5.8f * s->period / (EN_SR * (3.0f + btone)));
    int len = (int)s->period + 4;
    float pos = 0.13f + 0.10f * frand();
    for (int k = 1; k <= len; k++) {
        float t = (float)k / s->period;
        float tri = t < pos ? t / pos : (1.0f - t) / (1.0f - pos);
        s->line[(512 - k) & 511] = (tri - 0.5f) * 1.7f + 0.16f * temple_noise();
    }
    en_loop_glow[temple.pick % 4] = 1;
    midi(0x91, note, (uint32_t)(100.0f * velocity));
}

static inline float silk_sample(silk_t *s, float hiss)
{
    if (!s->note) return 0;
    if (s->age >= 5u * 44100u) {
        midi(0x81, s->note, 0);
        s->note = 0;
        return 0;
    }
    if (!(s->age & 31u)) {
        float t = (float)s->age / EN_SR;
        float press = smooth01((t - 0.08f) * 5) * (1 - smooth01((t - 0.38f) * 2));
        float bend = 0.01f * (float)par[P_SIGIMSAE] * press * (0.021f + 0.009f * sine(4.3f * t));
        s->lag = s->period * (1.0f - bend - 0.02f * s->attack);
    }
    unsigned d = (unsigned)s->lag, r = s->w - d;
    float a = s->line[r & 511], b = s->line[(r - 1) & 511];
    float x = a + (b - a) * (s->lag - (float)d);
    s->line[s->w++ & 511] = s->loss * (0.5f * (x + s->last));
    s->last = x;
    s->attack *= 0.9968f;
    s->age++;
    s->dc += 0.005f * (x - s->dc);
    return s->strength * (x - s->dc + hiss * s->attack);
}

static inline float wood(float x, float *z, float f)
{
    z[0] += f * z[1];
    z[1] += f * (x - z[0] - 0.30f * z[1]);
    return z[1];
}

static void daegeum_note(int note, int length)
{
    flute_t *f = &temple.flute;
    if (f->note)
        midi(0x80, f->note, 0);
    f->target = tuned(note);
    if (f->amp < 0.02f)
        f->pitch = f->target;
    f->duration = (float)length * step_len / EN_SR;
    f->age = 0;
    f->chiff = f->amp < 0.08f ? 1.0f : 0.22f;
    f->gate = 0.79f + 0.21f * frand();
    f->note = note;
    midi(0x90, note, (uint32_t)(100.0f * f->gate));
}

static void flute_control(flute_t *f, float dt)
{
    float t = f->age, left = f->duration - t;
    float depth = (float)par[P_SIGIMSAE] * 0.01f;
    f->depth += (depth - f->depth) * fm_minf(1.0f, dt * 32);
    f->pitch += (f->target - f->pitch) * fm_minf(1.0f, dt * 39);
    f->slow += dt * 0.53f;
    if (f->slow >= 100.0f) f->slow -= 100.0f;
    f->vib += dt * (4.05f + f->depth * (0.52f * sine(f->slow) + 0.34f * sine(2.47f * f->slow)));
    if (f->vib >= 1) f->vib -= 1;
    float yo = smooth01((t - 0.48f) * 2.0f) * sine(f->vib) * (0.84f + 0.16f * sine(f->slow));
    float rise = 1.0f - smooth01(t * 4.8f);
    float fall = smooth01(1.0f - left * 3.4f) * smooth01(f->duration - 0.5f);
    float bend = yo * (par[P_MODE] == MODE_PYEONGJO ? 0.25f : 0.42f)
               - 0.65f * rise - (par[P_MODE] == MODE_MENARI ? 0.96f : 0.54f) * fall;
    f->inc = mtof(f->pitch + bend * f->depth) / EN_SR;
    f->cutoff = fm_clampf(22.0f * f->inc, 0.095f, 0.58f);
    float arc = smooth01(t * 2.3f) * smooth01(left * 2.4f);
    f->pressure = f->gate * (0.72f + 0.29f * arc - 0.16f * rise + 0.065f * yo + 0.06f * sine(f->slow));
    f->flutter = 1.0f - 0.30f * motion * (1.0f - sine(3.11f * f->slow));
    f->bow = 1.0f / (EN_SR * (0.028f + 0.00085f * swell));
    f->age += dt;
}

static inline float flute_sample(flute_t *f, float hiss)
{
    f->amp += (f->pressure - f->amp) * (f->pressure > f->amp ? f->bow : 0.00017f);
    f->air_lp += f->cutoff * f->air_bp;
    f->air_bp += f->cutoff * (hiss - f->air_lp - 0.48f * f->air_bp);
    f->ph += f->inc;
    if (f->ph >= 1) f->ph -= 1;
    float wind = f->air_bp;
    float p = f->ph + 1.0f + wind * 0.006f;
    float body = sine(p) + 0.31f * sine(2 * p + 0.18f) + 0.14f * sine(3 * p + 0.09f);
    float cheong = smooth01((f->amp - 0.34f) * 1.9f) * (0.3f + 0.013f * bright);
    float buzz = sine(5 * p + 1.0f + 0.14f * sine(2 * p) + 0.095f * wind);
    f->chiff *= 0.99976f;
    return f->amp * (body + cheong * f->flutter * (0.19f * buzz + 0.11f * sine(4 * p))
                     + 0.14f * wind) + 0.074f * f->chiff * wind;
}

/* Separate countdowns keep the boundary gong independent of the soloist.
 * The scale may be edited down to three notes during a phrase. */
static int temple_note(int degree, int base)
{
    return base + steps[degree % nsteps] + 12 * (degree / nsteps);
}

static void temple_next(void)
{
    temple_release();
    temple.pos = 0;
    temple.row = (temple.row + 1) % 4;
    temple.voice_wait = 0;
}

static void temple_tick(void)
{
    static const uint8_t path[4][6] = {{2,3,2,1,0,0}, {3,5,4,3,2,0},
                                       {1,2,3,2,1,0}, {3,4,5,7,5,3}};
    static const uint8_t lengths[4][6] = {{13,3,5,4,14,0}, {7,11,3,5,6,12},
                                          {5,3,10,4,3,12}, {7,3,9,5,6,12}};
    int base = 60 + par[P_ROOT];
    if (base > 67) base -= 12;
    if (temple.gong_wait-- <= 0) {
        jing_strike(temple.phrase ? 0.76f + 0.22f * frand() : 1.0f);
        temple.gong_wait = 71 + (35 - par[P_HITS]) / 2 + (temple.phrase ? irand(17) : 0);
    }
    if (temple.answer_wait-- <= 0) {
        int degree = temple.response ? irand(3) : 2 + irand(3);
        int n = temple_note(degree, base - 12 + 12 * par[P_BOCT]);
        while (n < 45) n += 12;
        while (n > 83) n -= 12;
        gayageum_pick(n, temple.response ? 0.66f : 0.98f);
        temple.response++;
        if (temple.response < 2 + (par[P_DENSITY] >= 60))
            temple.answer_wait = 2 + irand(4) + (int)(4.0f * swing);
        else {
            temple.response = 0;
            temple.answer_wait = 29 + (100 - par[P_DENSITY]) / 3 + irand(18);
        }
    }
    if (temple.voice_wait-- <= 0) {
        if (temple.pos == 6 || !lengths[temple.row][temple.pos]) {
            temple_release();
            temple.pos = 0;
            temple.voice_wait = 8 + irand(14);
            temple.phrase++;
            temple.row = frand() < evolve ? irand(4) : (int)((temple.phrase + (unsigned)deg) % 4);
        } else {
            int d = path[temple.row][temple.pos];
            if (par[P_MODE] == MODE_MENARI && temple.row == 3 && temple.pos == 1)
                d = 3;
            int length = lengths[temple.row][temple.pos++];
            daegeum_note(temple_note(d, base), length);
            temple.voice_wait = length - 1;
        }
    }
}

static void render_temple(uint32_t n)
{
    flute_t *f = &temple.flute;
    temple.gong_age += (float)n / EN_SR;
    for (uint32_t j = 0; j < n; j++) {
        if (!(j & 31u))
            flute_control(f, (float)(n - j < 32 ? n - j : 32) / EN_SR);
        float hiss = temple_noise();
        float gong = jing_sample(hiss) * pulse_vol * 2.25f;
        float reed = flute_sample(f, hiss) * pad_vol * 0.76f;
        float x = 0;
        for (int i = 0; i < 3; i++)
            x += silk_sample(&temple.silk[i], hiss);
        float pluck = bell_vol * (1.03f * x + 0.43f * wood(x, temple.body, 0.026f)
                                              + 0.25f * wood(x, temple.body + 2, 0.056f));
        mixl[j] += 0.71f * gong + 0.74f * reed + 0.52f * pluck;
        mixr[j] += 0.77f * gong + 0.62f * reed + 0.86f * pluck;
        rsend[j] += 0.80f * gong + 0.61f * reed + 0.72f * pluck;
        esend[j] += 0.26f * gong + 0.45f * reed + 0.62f * pluck;
    }
    en_pad_level = f->amp;
}
