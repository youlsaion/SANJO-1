/* SPDX-License-Identifier: MPL-2.0
 * SANJO-1: Sanmun. Private to amb.c. Clocked in sixteenths, with
 * sample-rate resonators and a 32-frame pitch/pressure control rate. */
#pragma once
#include "nature.h"

typedef struct {
    float phase, inc, amp, decay;
} gong_mode_t;
typedef struct {
    float line[1024], period, lag, last, loss, attack, strength, dc;
    float finger, bridge, prev, lag_step;
    float dispersion, damping, contact, rate;
    unsigned w, age, gesture, stick;
    float knock, fret, bamboo[2], board[2], wood_f, pick_speed, contact_at;
    float depth, hand, output, carry;
    int note;
} silk_t;
typedef struct {
    float ph, pitch, target, amp, pressure, vib, slow, air_bp, air_lp;
    float inc, cutoff, gate, duration, age, bow, depth, chiff, flutter;
    float breath, membrane, membrane_bp, membrane_f, warmth, slur;
    float bore, bore_bp, dc, lip, bite, bore_f, reed_f, tongue;
    int note, piri, role;
} flute_t;

enum { SAN_JING, SAN_BREATH, SAN_REPLY, SAN_TAIL, SAN_CLEARING };
enum { WIND_SPLIT, SILK_FIRST, WIND_FULL };

static struct {
    gong_mode_t gong[14];
    float strike, bloom, metal, gong_age, hit_lp, mallet, flex, halo;
    silk_t silk[3];
    float body[10];
    flute_t flute;
    int stage, wait, rhythm, pos, row, response, answer_wait;
    int river_row, river_prev, river_answer, solo, turn;
    int form, hinge, degree, clearing;
    int last_pick, last_stick;
    uint32_t pick_frames;
    uint32_t low_key, last_event;
    float air_level;
    int air_quiet;
    unsigned phrase, pick, answer;
    int motif, count, roll_at, repeats, roll_left, roll_note, roll_gap;
    uint32_t roll_pool;
    int roll_root, roll_mode, roll_oct;
    float gong_air, reed_air, silk_air, gong_low, reed_low, silk_low, room;
    unsigned room_pos, room_valid;
    uint32_t seed, rosin;
    float bow[7], stroke, drift;
    float gesture_time, gesture_length, gesture_weight, bend_cents;
    int chime, bowed;
    int low_delay, low_hold;
    float pipe_phase, reed_noise, reed_edge;
    float previous_low, offset;
    float plate_side; /* retain the wet return filter and courtyard together */
    courtyard_t yard;
} temple;

#include "timbre.h"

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

/* Single-word handoff. Even a repeat of the same string has its own edge. */
volatile uint32_t en_attack, en_key_notes;
static void lcd_attack(unsigned scene, unsigned voice)
{
    en_attack = ((en_attack + 65536u) & 0xffff0000u) | (voice << 8) | scene;
}

/* Start from the actual mix, even on a second skip during a transition. */
static void field_bridge(void)
{
    courtyard_t *a = &temple.yard;
    a->from_gain = a->gain;
    a->from_eaves = a->eaves;
    a->from_stream = a->stream;
    a->from_leaves = a->leaves;
    a->from_rain = a->rain;
    a->from_sea = a->sea;
    a->blend = 1;
    a->remaining = FIELD_TICKS;
}

static void temple_reset(void)
{
    en_key_notes = 0;
    lcd_attack(SCENE_GAP, 0);
    temple_release();
    for (int i = 0; i < 3; i++)
        if (temple.silk[i].note)
            midi(0x81, temple.silk[i].note, 0);
    unsigned char *p = (unsigned char *)&temple;
    unsigned bytes = carry_air ? (unsigned)((unsigned char *)&temple.plate_side - p) : sizeof temple;
    for (unsigned i = 0; i < bytes; i++)
        p[i] = 0;
    temple.seed = 0x52a57u;
    temple.rosin = 0x9317u;
    temple.flute.role = -1;
    if (!carry_air) {
        temple.yard.random = 0xb33f103u;
        temple.yard.rest = 1250;
    }
    temple.gong_age = 30.0f;
    temple.stage = SAN_JING;
    temple.river_row = temple.river_prev = -1;
    take_begin();
    if (take.active) {
        temple.seed = take_roll();
        temple.rosin = take_roll();
        uint32_t field_seed = take_roll();
        if (!carry_air) temple.yard.random = field_seed;
        if (score == EN_SEA) {
            unsigned wave = take_roll() & 0x7ffffu;
            if (!carry_air) temple.yard.sea_phase = wave;
        }
        temple.wait = take.intro == 3 ? 4 + choose(10) : choose(4);
        if (score == EN_BAMBOO || score == EN_SEOUL || !score)
            temple.row = take.intro;
        if (score == EN_SNOW && take.intro == 1) temple.pos = 1;
        if (score == EN_RAIN || score == EN_SEA) temple.pos = take.intro % 3;
        if (score == EN_PALACE) temple.pos = take.intro;
    }
}

/* Two near-unisons in the lower modes beat independently. The short,
 * dense upper modes recede before the slower low-frequency bloom. */
static void jing_strike(float velocity)
{
    static const float ratio[] = {0.5f, 1, 1, 1.498f, 1.512f, 2.043f, 2.986f,
                                  3.052f, 4.78f, 6.12f, 8.05f, 11.76f, 16.52f, 23.17f};
    static const float strength[] = {0.54f, 0.84f, 0.42f, 0.38f, 0.22f, 0.18f, 0.31f,
                                     0.17f, 0.14f, 0.12f, 0.25f, 0.28f, 0.21f, 0.17f};
    static const float life[] = {14, 18, 14, 12, 9, 7, 10, 5, 3, 4, 7, 6, 1.55f, 0.79f};
    float base = mtof((float)(48 + par[P_ROOT]));
    if (base > 190.0f)
        base *= 0.5f;
    /* Lower the centre by a fourth, preserving a fifth over the tonic drone.
     * Keep the lowest partial above 47 Hz across transpositions. */
    base *= base > 126.0f ? 0.75f : 1.0f;
    float shine = 0.5f + 0.01f * (float)par[P_HATS];
    shine *= 1 + .08f * colour;
    temple.chime = par[P_CHIME];
    if (score == EN_PALACE && temple.chime && (temple.pos & 1) &&
        (!take.active || (take.section != 0 && take.section != 4))) temple.chime = 3 - temple.chime;
    if (temple.chime) chime_start(temple.chime == 2, velocity, shine);
    else for (int i = 0; i < 14; i++) {
        gong_mode_t *g = &temple.gong[i];
        g->phase = (float)i * 0.331f;
        g->phase -= (int)g->phase;
        g->inc = (base * ratio[i] + (i == 2 ? 0.48f + 0.13f * velocity : 0.0f)) / EN_SR;
        g->amp = strength[i] * velocity * (i >= 6 ? shine : 1.0f);
        g->decay = fm_expf(-6.9078f / (EN_SR * life[i] * (1 - .045f * colour)));
    }
    if (par[P_PULSE]) lcd_attack(SCENE_STRIKE, temple.chime);
    temple.strike = velocity;
    temple.flex = velocity;
    temple.halo = temple.mallet = temple.hit_lp = 0;
    temple.bloom = temple.metal = temple.gong_age = 0;
    en_drum_glow[0] = 1;
    midi(0x99, 52, 94);
    midi(0x89, 52, 0);
}

static inline float jing_sample(float hiss)
{
    if (temple.chime) return chime_sample(hiss);
    if (temple.gong_age > 18.0f)
        return 0;
    float sum = 0;
    temple.bloom += 0.00029f * (1.0f - temple.bloom);
    temple.metal += 0.0032f * (1.0f - temple.metal);
    temple.halo += 0.00011f * (1.0f - temple.halo);
    temple.hit_lp += 0.30f * (hiss - temple.hit_lp);
    temple.mallet += 0.078f * (temple.hit_lp - temple.mallet);
    temple.strike *= 0.99865f;
    temple.flex *= 0.99983f;
    /* A flexing plate couples energy into the brighter modes as it opens. */
    float coupling = sine(temple.gong[1].phase) * (1.0f - temple.halo) * 0.105f;
    for (int i = 0; i < 14; i++) {
        gong_mode_t *g = &temple.gong[i];
        if (g->amp < 0.00001f)
            continue;
        float env = i < 5 ? temple.bloom : temple.metal;
        if (i >= 8 && i <= 11) env *= 0.48f + 0.75f * temple.halo;
        float fm = i < 5 ? 0.0f : coupling + 0.05f * temple.strike * temple.hit_lp;
        sum += env * g->amp * sine(g->phase + 1.0f + fm);
        g->phase += g->inc * (1.0f + (i < 5 ? 0.027f : 0.009f) * temple.flex);
        if (g->phase >= 1) g->phase -= 1;
        g->amp *= g->decay;
    }
    return sum + temple.metal * temple.strike * (0.52f * temple.hit_lp + 1.1f * temple.mallet);
}

/* Creative playing profiles, indexed by pitch relative to the tonic.
 * Latch the gesture on attack. A mode change must not bend ringing notes. */
enum { SILK_OPEN, SILK_YO, SILK_JEON, SILK_CHU, SILK_TOE, SILK_BREAK, SILK_YUKJA };

static unsigned silk_gesture(int mode, int pc, int strong)
{
    if (mode == MODE_PYEONGJO) {
        if (pc == 5 || (strong && pc == 2)) return SILK_CHU;
        if (pc == 9) return SILK_TOE;
        if (strong && pc == 7) return SILK_YO;
    } else if (mode == MODE_GYEMYEON) {
        if (pc == 10) return SILK_BREAK;
        if (pc == 3) return strong ? SILK_YO : SILK_JEON;
        if (pc == 5) return strong ? SILK_CHU : SILK_TOE;
        if (pc == 7) return SILK_YO;
    } else if (mode == MODE_YUKJA) {
        if (pc == 0) return SILK_YO;
        if (pc == 8) return SILK_YUKJA;
    } else if (mode == MODE_MENARI) {
        if (pc == 10 || pc == 5 || pc == 3) return SILK_TOE;
        if (pc == 7) return strong ? SILK_CHU : SILK_JEON;
    }
    return SILK_OPEN;
}

/* Signed cents. A pre-pressed string can relax below the nominal note.
 * Let the falling tail die there, without a return glide. */
static float silk_cents(const silk_t *s, float t)
{
    float shape;
    switch (s->gesture) {
    case SILK_CHU:
        shape = -140 * (1 - smooth01((t - 0.018f) * 4.6f));
        break;
    case SILK_TOE:
        shape = -165 * smooth01((t - 0.16f) * 2.65f);
        break;
    case SILK_YUKJA:
        shape = -100 * smooth01((t - 0.042f) * 6.4f);
        return shape * fm_minf(1, s->hand * 1.6f);
    case SILK_BREAK:
        shape = 192 * (1 - smooth01((t - 0.072f) * 15))
              - 26 * smooth01((t - 0.138f) * 28) * (1 - smooth01((t - 0.175f) * 10));
        break;
    case SILK_JEON:
        shape = 172 * smooth01((t - 0.024f) * 18) * (1 - smooth01((t - 0.085f) * 8));
        break;
    case SILK_YO:
        if (t >= 1.28f) return 0;
        shape = smooth01((t - 0.048f) * 6.2f) * (1 - smooth01((t - 0.66f) * 1.64f))
              * (111 + 74 * sine(s->rate * t + 0.94f * t * t + 0.88f));
        break;
    default: return 0;
    }
    return shape * s->depth * s->hand;
}

static float silk_delay(const silk_t *s, float t)
{
    float cents = silk_cents(s, t);
    float ratio = cents == 0 ? 1 : fm_exp2f(-cents / 1200.0f);
    return (s->period + 1.35f) * ratio - 1.35f;
}

static void silk_pluck(int note, float velocity, int flick)
{
    /* One sounding voice per string. Reuse the same string for a flick,
     * otherwise prefer an idle voice, then the oldest ringing string. */
    silk_t *s = temple.silk;
    for (int i = 0; i < 3; i++) {
        silk_t *v = &temple.silk[i];
        if (v->note == note) { s = v; break; }
        if (s->note && (!v->note || v->age > s->age)) s = v;
    }
    temple.pick++;
    temple.last_pick = note;
    temple.last_stick = par[P_PLUCK];
    if (par[P_BELLS]) lcd_attack(SCENE_PLUCK, temple.last_stick);
    temple.pick_frames = EN_SR;
    s->carry = s->note ? s->output : 0;
    if (s->note)
        midi(0x81, s->note, 0);
    s->note = note;
    /* One sample for averaging, 0.35 for the first-order allpass. */
    float period = EN_SR / mtof(tuned(note));
    s->period = period - 1.35f;

    s->age = s->w = 0;
    s->strength = velocity;
    s->stick = par[P_PLUCK];
    s->knock = s->fret = s->bamboo[0] = s->bamboo[1] = 0;
    s->last = s->dc = s->dispersion = s->contact = 0;
    s->attack = 0.16f + 0.24f * btone;
    s->finger = s->bridge = s->prev = s->lag_step = 0;
    float low = fm_minf(1.0f, s->period / 300.0f);
    s->loss = fm_expf(-6.9f * s->period / (EN_SR * (1.45f + low + 0.68f * btone)));
    s->damping = 0.58f + 0.34f * btone;
    float r = frand();
    int mode = par[P_MODE];
    s->gesture = silk_gesture(mode, (note + 12 - par[P_ROOT]) % 12, velocity > 0.8f);
    if (flick) s->gesture = SILK_OPEN;
    float pos = (velocity <= 0.8f && r < 0.45f ? 0.055f : 0.092f) + 0.055f * r;
    if (!s->stick) pos += .007f * colour;
    if (flick) pos = 0.049f + 0.024f * r;
    if (s->stick) {
        /* Suldae hits nearer the bridge. A heavier string damps highs
         * sooner and the short downward stroke briefly rattles the fret. */
        pos = (flick ? .043f : .076f) + .054f * r;
        s->board[0] = s->board[1] = 0;
        s->wood_f = .176f + .13f * r;
        s->contact_at = 95 + 160 * r;
        s->pick_speed = flick ? .9975f : .9983f;
        s->attack = .45f + .14f * btone;
        s->damping = .30f + .22f * btone;
        s->loss = fm_expf(-6.9f * s->period / (EN_SR * (1.65f + .85f * btone)));
    }
    s->depth = (mode == MODE_PYEONGJO ? 0.52f : 1.0f) * (0.88f + 0.12f * r)
             * (0.65f + 0.35f * velocity);
    s->hand = fm_minf(1, take.hand * .01f * (float)par[P_SIGIMSAE]);
    s->rate = 2.6f + 1.35f * r;
    s->lag = silk_delay(s, 0);
    /* A displaced string plus a narrow travelling release pulse. Keep
     * the noise draw count independent of stroke and pressure. */
    int len = (int)(period - 0.5f) + 4;
    int fill = (int)s->lag + 4;
    float rub = 0;
    for (int k = 1; k <= len || k <= fill; k++) {
        float noise = k <= len ? temple_noise() : 0;
        if (k > fill) continue;
        float t = (float)k / s->lag;
        float tri = t < pos ? t / pos : (1.0f - t) / (1.0f - pos);
        float pulse = t < pos ? t / pos : (t < 2 * pos ? 2 - t / pos : 0);
        rub += 0.42f * (noise - rub);
        s->line[(1024 - k) & 1023] = s->stick
            ? 1.04f * (tri - .5f) + .94f * (pulse - pos) + .29f * rub
            : 1.03f * (tri - 0.5f)
            + (0.68f + 0.38f * btone) * (pulse - pos) + 0.13f * rub;
    }
    en_loop_glow[temple.pick % 4] = 1;
    midi(0x91, note, (uint32_t)(100.0f * velocity));
}

static void gayageum_pick(int note, float velocity)
{
    silk_pluck(note, velocity, 0);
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
        s->hand += 0.055f * (fm_minf(1, take.hand * .01f * (float)par[P_SIGIMSAE]) - s->hand);
        float goal = silk_delay(s, t) - s->period * 0.038f * s->attack;
        s->lag_step = (goal - s->lag) / 32.0f;
    }
    s->lag += s->lag_step;
    unsigned d = (unsigned)s->lag, r = s->w - d;
    float a = s->line[r & 1023], b = s->line[(r - 1) & 1023];
    float x = a + (b - a) * (s->lag - (float)d);
    /* Symmetric three-tap loss with unity DC gain, then a dispersive allpass for the upper modes. */
    float y = s->last + (1 - s->damping) * (0.5f * (x + s->contact) - s->last);
    s->contact = s->last;
    float ap = 0.48f * y + s->dispersion;
    s->dispersion = y - 0.48f * ap;
    s->line[s->w++ & 1023] = s->loss * ap;
    s->last = x;
    s->finger += 0.42f * (hiss - s->finger);
    s->bridge += 0.16f * (x - s->prev - s->bridge);
    s->prev = x;
    s->attack *= s->stick ? s->pick_speed : 0.9972f;
    s->age++;
    s->dc += 0.005f * (x - s->dc);
    /* The pluck already peaks near the reed on the FM-1. Bring up
     * the ringing string over 45 ms, leaving the first click intact. */
    float sustain = 1 + 0.31f * fm_minf(1, (float)s->age * (1.0f / 1985));
    float out;
    if (s->stick) {
        s->knock += .14f * (s->finger - s->knock);
        float buzz = fm_maxf(0, x - .48f + .31f * s->attack);
        s->fret += .25f * (buzz - s->fret);
        /* A brief resonant knock followed by a lighter fret contact. */
        float knock = 0;
        if (s->age < 3700) {
            /* The tip clears the string a few ms before striking the
             * board. Let low and high wood modes ring after contact. */
            float gap = ((float)s->age - s->contact_at) * .065f;
            float hit = s->finger - s->knock + 1.6f * fm_maxf(0, 1 - gap * gap);
            s->bamboo[0] += s->wood_f * s->bamboo[1];
            s->bamboo[1] += s->wood_f * (hit - s->bamboo[0] - .15f * s->bamboo[1]);
            /* A short impact, then a second, lower resonance driven by the string. */
            float tap = s->age < 156 ? 1 - (float)s->age / 156 : 0;
            s->board[0] += .066f * s->board[1];
            s->board[1] += .066f * (s->knock + .26f * tap - s->board[0] - .17f * s->board[1]);
            knock = s->attack * (1.56f * s->bamboo[1] + 2.10f * s->board[1] + .25f * (hiss - s->finger));
        }
        float release = 1.06f - .43f * s->attack;
        out = s->strength * (release * (1.38f * (x - s->dc) + .57f * s->bridge)
            + 1.38f * (buzz - s->fret) + knock);
    } else {
        out = sustain * s->strength * (x - s->dc + 1.25f * s->bridge + 0.68f * s->finger * s->attack);
    }
    if (s->age < 48) out = s->carry + (out - s->carry) * ((float)s->age / 48);
    s->output = out;
    return out;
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
    f->piri = par[P_WIND] ^ (score == EN_RIVER && temple.river_answer);
    f->role = par[P_MODE] == MODE_YUKJA ? (note + 12 - par[P_ROOT]) % 12 : -1;
    f->target = tuned(note);
    if (f->amp < 0.02f)
        f->pitch = f->target;
    f->duration = (float)length * step_len / EN_SR;
    f->age = 0;
    f->slur = f->amp > 0.08f ? 1.0f : 0.0f;
    f->chiff = f->amp < 0.08f ? 1.0f : 0.22f;
    f->gate = 0.79f + 0.21f * frand();
    f->tongue = f->piri ? f->chiff * f->gate : 0;
    if (par[P_PAD]) lcd_attack(SCENE_WIND, f->piri);
    f->note = note;
    midi(0x90, note, (uint32_t)(100.0f * f->gate));
}

static void flute_control(flute_t *f, float dt)
{
    float t = f->age, left = f->duration - t;
    float depth = fm_minf(1, take.hand * (float)par[P_SIGIMSAE] * .01f);
    f->depth += (depth - f->depth) * fm_minf(1.0f, dt * 32);
    f->pitch += (f->target - f->pitch) * fm_minf(1.0f, dt * (36.0f + 18.0f * f->gate));
    f->slow += dt * 0.53f;
    if (f->slow >= 100.0f) f->slow -= 100.0f;
    f->vib += dt * (4.05f + f->depth * (0.52f * sine(f->slow) + 0.34f * sine(2.47f * f->slow)));
    if (f->vib >= 1) f->vib -= 1;
    float yo = smooth01((t - 0.33f) * 1.7f) * (sine(f->vib) - 0.16f * sine(2 * f->vib))
               * (0.82f + 0.18f * sine(f->slow));
    float rise = 1.0f - smooth01(t * 4.8f);
    float fall = smooth01(1.0f - left * 3.4f) * smooth01(f->duration - 0.5f);
    float bend = yo * (par[P_MODE] == MODE_PYEONGJO ? 0.25f : 0.42f)
               - (0.78f - 0.54f * f->slur) * rise - (par[P_MODE] == MODE_MENARI ? 0.96f : 0.54f) * fall;
    if (f->role == 0) bend = .84f * yo - .38f * rise;
    if (f->role == 5) bend = .075f * yo;
    if (f->role == 8) bend = -.10f * rise;
    float turn = f->role == 8 ? smooth01((t - .045f) * 4.8f) * fm_minf(1, f->depth * 1.6f) : 0;
    f->inc = mtof(f->pitch + bend * f->depth - turn) / EN_SR;
    f->cutoff = fm_clampf(26.0f * f->inc, 0.14f, 0.53f);
    f->membrane_f = fm_clampf(0.145f + 9.8f * f->inc, 0.17f, 0.42f);
    float arc = smooth01(t * 2.3f) * smooth01(left * 2.4f);
    f->pressure = f->gate * (0.66f + 0.35f * arc - 0.21f * rise + 0.075f * yo + 0.06f * sine(f->slow));
    f->flutter = 1.0f - 0.30f * motion * (1.0f - sine(3.11f * f->slow));
    f->bow = 1.0f / (EN_SR * (0.028f + 0.00085f * swell));
    if (f->piri) {
        /* A separated onset takes pressure before the reed opens. */
        float opening = smooth01(t * 26);
        float tongued = (1 - f->slur) * (1 - opening);
        f->pressure *= 1 - .53f * tongued;
        f->bow *= 1.92f + .57f * opening;
        f->bite = .52f + .62f * f->pressure + .17f * tongued;
        f->reed_f = fm_clampf(.101f + 6.8f * f->inc + .019f * f->pressure, .13f, .225f);
        f->bore_f = fm_clampf(.256f + 6.6f * f->inc + .020f * yo, .26f, .42f);
    }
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
    f->breath += 0.006f * (hiss - f->breath);
    if (f->piri) return piri_sample(f, wind);
    float p = f->ph + 1.0f + wind * 0.0026f + 0.042f * f->breath;
    float fundamental = sine(p);
    float body = fundamental + (0.16f + 0.17f * f->amp) * sine(2 * p + 0.15f)
                 + (0.11f + 0.28f * f->amp) * sine(3 * p + 0.06f);
    /* The air jet opens a membrane only under pressure. Its resonance
     * tracks the bore partially, so it catches different harmonics per note. */
    float cheong = smooth01((f->amp + 0.20f * f->breath - 0.44f) * 2.3f);
    float jet = fm_maxf(0.0f, body + 0.21f * wind - 0.47f);
    f->membrane += f->membrane_f * f->membrane_bp;
    f->membrane_bp += f->membrane_f * (jet - f->membrane - 0.24f * f->membrane_bp);
    float buzz = f->membrane_bp * cheong * f->flutter * (0.20f + 0.008f * bright) * (1 + .09f * colour);
    f->chiff *= 0.99979f;
    f->warmth += 0.35f * (body + buzz - f->warmth);
    return f->amp * (f->warmth + (0.18f - 0.088f * f->amp) * wind)
           + 0.116f * f->chiff * wind;
}

/* Separate countdowns keep the boundary gong independent of the soloist.
 * The scale may be edited down to three notes during a phrase. */
static int temple_note(int degree, int base)
{
    int note = base + steps[degree % nsteps] + 12 * (degree / nsteps);
    while (note > 90) note -= 12;
    return note;
}

static void temple_next(void)
{
    temple_release();
    temple.form = WIND_FULL;
    temple.solo = 0;
    temple.clearing = 0;
    temple.gesture_length = 0;
    temple.pos = 0;
    temple.row = (temple.row + 1) % 4;
    temple.response = temple.repeats = temple.wait = 0;
    temple.low_delay = temple.low_hold = 0;
    temple.rhythm = par[P_JANGDAN];
    temple.stage = SAN_BREATH;
}

/* A short question, a light repeated stroke, then a longer landing.
 * Degrees are resolved at performance time, including edited pools. */
static void silk_answer(int base)
{
    static const uint8_t line[EN_NMODES - MODE_PYEONGJO][3][5] = {
        {{2,3,2,1,0}, {1,2,3,2,0}, {3,2,1,2,0}},
        {{4,3,2,1,0}, {2,1,2,1,0}, {3,4,3,1,0}},
        {{4,3,2,1,0}, {3,2,1,2,0}, {2,3,2,1,0}},
        {{0,1,3,2,1}, {4,3,2,1,0}, {1,3,2,1,0}}
    };
    int density = par[P_DENSITY] + take.arc;
    int mode = par[P_MODE];
    int i = temple.response;
    temple.repeats = 0;
    if (!i) {
        int variant = temple.answer ? (temple.motif + 1 + irand(2)) % 3 : take.intro % 3;
        temple.motif = variant;
        temple.count = density < 20 ? 2 : density < 60 ? 4 : 5;
        if (take.long_call && take.reply && temple.count > 2) temple.count -= 2;
        temple.roll_at = density < 20 || (temple.answer && irand(100) >= density + 30)
                       ? -1 : (variant == 1 ? 0 : 1);
        temple.answer++;
    }
    int last = i == temple.count - 1;
    int index = last ? 4 : i;
    int degree = line[mode - MODE_PYEONGJO][temple.motif][index];
    degree = contour_degree(degree, i, temple.count);
    /* Answer the caller in a different register. Store scale degrees so
     * a pool or root edit during the breath cannot leave a stale note. */
    if (!i && temple.pos) degree = temple.degree % nsteps;
    if (!last) degree = answer_degree(degree, i);
    /* Leave a mid-sentence answer open, saving the tonic for the wind. */
    if (last && temple.form == WIND_SPLIT && temple.pos)
        degree = mode == MODE_YUKJA ? 2 : 1;
    temple.degree = degree;
    int n = temple_note(degree % nsteps, base - 12 + 12 * par[P_BOCT]);
    while (n < 45) n += 12;
    while (n > 83) n -= 12;
    if (par[P_PLUCK] && n >= 48) n -= 12;
    float vel = !i ? 0.96f : last ? 0.71f : (i == temple.roll_at ? 0.62f : 0.76f);
    vel += 0.04f * frand();
    /* Triple subdivisions are suggestions, not a second clock. */
    if (temple.rhythm && i && !last)
        vel *= temple.rhythm == 3 && i == 2 ? 1.09f : 0.93f;
    if (i == temple.roll_at) silk_pluck(n, vel, 1);
    else gayageum_pick(n, vel);
    if (i == temple.roll_at) {
        temple.roll_note = n;
        temple.roll_mode = mode;
        temple.roll_pool = pool;
        temple.roll_root = par[P_ROOT];
        temple.roll_oct = par[P_BOCT];
        temple.repeats = density >= 70 ? 2 : 1;
        /* 55..105 ms, below the shortest internal sixteenth. */
        float gap = fm_minf(0.099f * EN_SR, step_len * 0.42f);
        temple.roll_gap = temple.roll_left = (int)(gap + EN_SR * (0.003f + 0.003f * frand()));
    }
    if (last) {
        temple.response = 0;
        temple.answer_wait = 0;
    } else {
        temple.response++;
        static const uint8_t spacing[4][4] = {
            {0,0,0,0}, {6,3,3,6}, {3,2,1,3}, {3,1,2,3}
        };
        int gap = temple.rhythm ? spacing[temple.rhythm][i]
                  : (!i ? 3 + irand(2) : i == temple.count - 2 ? 3 : 2);
        temple.answer_wait = breath_length(gap, i) - 1 + (int)(swing * 3);
    }
}

/* Count audio frames rather than rounding short strokes to the grid.
 * A stopped or changed performance must never fire a stale repeat. */
static inline void silk_roll(void)
{
    if (!en_playing || en_frozen || temple.roll_pool != pool ||
        temple.roll_mode != par[P_MODE] || temple.roll_root != par[P_ROOT] ||
        temple.roll_oct != par[P_BOCT]) {
        temple.repeats = 0;
        return;
    }
    if (temple.roll_left-- > 0) return;
    temple.repeats--;
    silk_pluck(temple.roll_note, temple.repeats ? 0.49f : 0.87f, temple.repeats != 0);
    temple.roll_left = temple.roll_gap * 4 / 5 - 1;
}

/* One scheduler for all three voices. All waits count sixteenths,
 * including when driven by MIDI. Resting never clears the plate or tails. */
/* Bamboo: air, an unaccompanied call, a higher crest, a low answer.
 * Count sixteenths, so tempo changes and external clock also stretch rests. */
static void bamboo_tick(int base, int space)
{
    static const uint8_t contour[4][6] = {
        {0,2,3,2,0,0}, {2,3,4,5,3,2}, {3,4,3,2,1,0}, {2,1,0,0,0,0}
    };
    static const uint8_t span[4][6] = {
        {10,4,6,11,0,0}, {6,3,4,9,3,6}, {8,3,5,5,2,10}, {6,2,14,0,0,0}
    };
    static const int count[] = {4,6,6,3};
    if (temple.stage == SAN_JING) {
        temple.clearing = 1;
        if (par[P_PULSE]) jing_strike(.52f);
        temple.wait = 3 + space / 9;
        temple.stage = SAN_BREATH;
        return;
    }
    if (take.active && !temple.pos) {
        /* Short calls on the exposed ridge, long lines in the lee. */
        static const int rows[][2] = {{0,3},{1,2},{3,0},{2,1},{3,2}};
        int side = choose(2);
        if (temple.phrase && rows[take.section][side] == temple.turn) side ^= 1;
        temple.turn = temple.row = rows[take.section][side];
    }
    int row = temple.row, i = temple.pos;
    if (i >= count[row] || (take.active && i >= 2 && temple.yard.gust > .71f &&
                            par[P_BARAM] && par[P_LEAVES])) {
        temple_release();
        temple.clearing = 1;
        temple.pos = 0;
        temple.phrase++;
        if (tour_request == TOUR_ARM) tour_request = TOUR_FORCE;
        temple.row = (row + 1) % 4;
        if (row == 0 && frand() < evolve * .5f) temple.row = 2;
        if (par[P_BELLS] && row == 2) gayageum_pick(temple_note(2, base), .53f);
        if (par[P_PULSE] && row == 3) jing_strike(.48f);
        temple.wait = 4 + space / 5 + irand(6) + (row == 3 ? space / 4 : 0);
        if (take.active) {
            static const int hush[] = {5,0,16,2,23};
            temple.wait += hush[take.section];
            if (par[P_BARAM] && par[P_LEAVES] && temple.yard.gust > .56f) temple.wait += 14;
        }
        return;
    }
    temple.clearing = 0;
    int degree = contour[row][i];
    /* Vary the entire contour so a short passing note never doubles
     * the landing pitch. Keep the descent to the low final intact. */
    if (!i) temple.motif = frand() < evolve;
    if (temple.motif && row == 0 && i >= 2) degree++;
    if (temple.motif && row == 1 && i >= 1 && i <= 3)
        degree = i == 2 ? 5 : 4;
    int length = span[row][i];
    if (take.active && take.section == 4 && length >= 6) length += 6;
    if (length > 4) {
        int pulse = par[P_JANGDAN];
        length += pulse ? 3 - 2 * pulse : irand(5) - 2;
    }
    degree = contour_degree(degree, i, count[row]);
    length = breath_length(length, i);
    daegeum_note(temple_note(degree, base), length);
    temple.flute.gate *= (i + 1 == count[row]) ? .70f : row == 1 ? .98f : .86f;
    temple.wait = length - 1;
    temple.pos++;
}

#include "collection.h"

static void temple_event(void)
{
    static const uint8_t path[4][6] = {{2,3,2,1,0,0}, {3,5,4,3,2,0},
                                       {1,2,3,2,1,0}, {3,4,5,7,5,3}};
    /* Jinyang: 24 slow units, Gutgeori: 12, Semachi: 9.
     * Scaled for an ambient phrase, not a transcription of percussion. */
    static const uint8_t spans[4][6] = {{10,3,5,4,9,6}, {12,6,6,12,6,6},
                                        {6,4,2,6,2,4}, {6,2,4,2,2,2}};
    static const float accent[4][6] = {{1,.89f,.96f,.84f,.92f,.79f},
        {1,.76f,.83f,.98f,.78f,.72f}, {1,.85f,.7f,.96f,.74f,.87f}, {1,.7f,.91f,.72f,.94f,.7f}};
    if (temple.wait > 0) {
        temple.wait--;
        return;
    }
    take_shape();
    take_phrase(temple.phrase);
    if (take.chime_reply && (temple.stage == SAN_CLEARING || temple.stage == SAN_JING)) {
        take.chime_reply = 0;
        if (par[P_BELLS] && temple.phrase && !score && choose(3) == 0) {
            gayageum_pick(temple_note(2, 48 + par[P_ROOT]), .49f);
            temple.wait = 5;
            return;
        }
    }
    int base = 60 + par[P_ROOT];
    if (base > 67) base -= 12;
    int space = (int)fm_clampf((float)(par[P_YEOBAEK] + take.space - take.arc) - 14 * arcm, 0, 100);
    if (score >= EN_RIVER && score <= EN_MOON) {
        collection_tick(base, space);
        return;
    }
    if (score == EN_BAMBOO) {
        if (take.active && par[P_BARAM] && par[P_LEAVES] && temple.yard.gust > .65f)
            space += 20;
        bamboo_tick(base, space);
        return;
    }
    int part = take.section;
    int city = score == EN_SEOUL;
    int alley = city && (part == 1 || part == 3);
    if (take.active && temple.phrase) {
        static const int pauses[2][5] = {{7,10,3,-9,32},{-5,30,-9,24,9}};
        space = (int)fm_clampf((float)(space + pauses[city][part]), 0, 100);
    }
    switch (temple.stage) {
    case SAN_JING:
        temple.clearing = 0;
        temple.rhythm = par[P_JANGDAN];
        /* A paragraph opens with a gong. Inside it a softer string call
         * can lead straight out of the previous resonance. */
        if (!temple.phrase) temple.form = WIND_SPLIT;
        else if (temple.phrase & 1u) temple.form = SILK_FIRST;
        else temple.form = irand(2) ? WIND_FULL : WIND_SPLIT;
        temple.hinge = temple.phrase && irand(2) ? 2 : 3;
        temple.solo = 0;
        /* Short overlapping answers in Seoul, a full breath in Sanmun. */
        if (score == EN_SEOUL) {
            temple.hinge = 2;
            if (!(temple.phrase & 1u)) temple.form = WIND_SPLIT;
        }
        if (take.active && temple.phrase) {
            /* 1 = wind alone, 2 = strings alone. Keep the opening and
             * the middle ensemble intact, and leave space after solos. */
            if (city) {
                if (alley) temple.solo = part == 1 ? 2 : 1;
                else if (part == 4 && choose(2)) temple.solo = 2;
            } else {
                if (part == 1) temple.solo = 1;
                if (part == 2) temple.solo = 2;
                if (part == 4) temple.solo = choose(2)+1;
            }
            if ((temple.solo == 1 && !par[P_PAD]) || (temple.solo == 2 && !par[P_BELLS]))
                temple.solo = 0;
            if (temple.solo) {
                temple.pos = 0;
                temple.form = WIND_FULL;
                temple.stage = temple.solo == 1 ? SAN_BREATH : SAN_REPLY;
                temple.wait = 2 + space / 6;
                break;
            }
        }
        if (!temple.phrase && take.intro == 1 && par[P_BELLS]) temple.form = SILK_FIRST;
        if (!temple.phrase && take.intro == 2 && par[P_PAD]) {
            temple.form = WIND_FULL;
            temple.stage = SAN_BREATH;
            break;
        }
        temple.stage = temple.form == SILK_FIRST ? SAN_REPLY : SAN_BREATH;
        temple.pos = 0;
        if (temple.form == SILK_FIRST && space < 75) {
            temple.wait = 2 + space / 14;
        } else {
            jing_strike(temple.phrase ? 0.76f + 0.22f * frand() : 1.0f);
            temple.wait = score == EN_SEOUL ? 4 + space / 3 : 11 + (space * 4) / 5;
            ajaeng_cue(0);
        }
        break;
    case SAN_BREATH: {
        int i = temple.pos, style = temple.rhythm;
        int pause = temple.form == WIND_SPLIT && i == temple.hinge;
        if (pause || i == 6 || (!style && !temple.row && i == 5 && par[P_MODE] < MODE_MENARI)) {
            temple_release();
            if (temple.solo == 1) temple.stage = SAN_TAIL;
            else if (pause || temple.form == WIND_FULL) {
                temple.stage = SAN_REPLY;
                temple.wait = 1 + space / 12 + irand(3);
            } else temple.stage = SAN_TAIL;
            break;
        }
        int d = path[temple.row][i];
        /* Use the low mi as the relative origin. Sol is a passing
         * tone on the descent. A reduced custom pool still wraps safely. */
        static const uint8_t menari[2][6] = {{2,3,4,2,1,0},{0,2,3,2,1,0}};
        static const uint8_t yukja[2][6] = {{0,1,3,2,1,0},{1,4,3,2,1,1}};
        if (par[P_MODE] == MODE_MENARI) d = menari[temple.row & 1][i];
        if (par[P_MODE] == MODE_YUKJA) d = yukja[temple.row & 1][i];
        int echo = (temple.form == SILK_FIRST && !i) ||
                   (temple.form == WIND_SPLIT && i == -temple.hinge);
        if (temple.form == WIND_SPLIT && !temple.row && style &&
            par[P_MODE] < MODE_MENARI && i == 4) d = 2;
        d = contour_degree(d, i, 6);
        if (echo) d = temple.degree % nsteps;
        temple.degree = d;
        int length = spans[style][i] + (style ? 0 : irand(3) - 1);
        if (par[P_MODE] == MODE_MENARI && i == 4) length = 2;
        if (temple.solo == 1 && (i == 0 || i == 5)) length += city ? 4 : 7;
        length = breath_length(length, i);
        remember_call(d, length);
        daegeum_note(temple_note(d, base), length);
        temple.flute.gate *= accent[style][i] * (echo ? .84f : 1);
        temple.wait = length - 1;
        temple.pos++;
        break;
    }
    case SAN_REPLY:
        /* Always play the first exchange. Later rests omit a whole reply,
         * never interrupt a roll or a cadence. */
        if (!temple.solo && temple.form == WIND_FULL && !temple.response &&
            ((space > 55 && irand(100) < space - 55) ||
             (temple.phrase && take.reply == 3 && space > 35))) {
            temple.stage = SAN_TAIL;
        } else {
            silk_answer(base + (temple.solo == 2 && (temple.phrase & 1u) ? 12 : 0));
            if (temple.response) temple.wait = temple.answer_wait;
            else if (temple.form != WIND_FULL) {
                /* Resume on the next pulse of the contour, after the
                 * pluck has decayed. Never retrigger the same hinge. */
                if (temple.form == WIND_SPLIT) temple.hinge = -temple.hinge;
                temple.stage = SAN_BREATH;
                temple.wait = 2 + space / 10 + irand(3);
            }
            else temple.stage = SAN_TAIL;
        }
        break;
    case SAN_TAIL:
        temple.phrase++;
        if (tour_request == TOUR_ARM) tour_request = TOUR_FORCE;
        int prior = temple.row;
        temple.row = frand() < evolve ? irand(4) : (int)((temple.phrase + (unsigned)deg) % 4);
        if (take.active && take.previous >= 0) {
            for (int j=0; j<2 && (temple.row==prior || temple.row==take.last_row); ++j)
                temple.row = (temple.row + 1) % 4;
        }
        take.last_row = prior;
        temple.stage = space >= 30 && ((temple.phrase & 1u) || space >= 75)
                     ? SAN_CLEARING : SAN_JING;
        temple.wait = 6 + space / 4 + irand(5);
        if (take.active && (alley || (!city && part == 4))) temple.wait += 12 + choose(15);
        if (take.active && city && part == 2) temple.wait /= 2;
        ajaeng_cue(1);
        break;
    case SAN_CLEARING:
        /* Fade only the sustained low voice. Room, nature and all
         * existing resonators keep running through the silence. */
        temple.wait = 12 + space / 3 + irand(6);
        temple.clearing = 1;
        temple.stage = SAN_JING;
        break;
    }
}

/* Time the low part in sixteenths without consuming any take RNG. */
static void temple_tick(void)
{
    int waiting = temple.wait > 0, pos = temple.pos, stage = temple.stage;
    temple_event();
    if (waiting) {
        if (temple.low_delay) temple.low_delay--;
        else if (temple.low_hold) temple.low_hold--;
        return;
    }
    temple.low_hold = temple.low_delay = 0;
    if (temple.clearing || temple.wait < 4) return;
    int span = temple.wait + 1;
    if (score == EN_SEA) {
        /* An empty wave between two pairs of bows. */
        if (pos == 2) return;
        temple.low_delay = 1;
    } else if (score == EN_PALACE) {
        if (pos == 1 || pos == 3 || pos == 4) return;
        temple.low_delay = 2;
    } else {
        if ((!score || score == EN_SEOUL) && stage != SAN_JING && stage != SAN_TAIL) return;
        if (span < 8) return;
        temple.low_delay = 2 + span / 12;
    }
    int cap = (int)((score == EN_SEA ? 6.8f : 4.9f) * EN_SR / step_len);
    int length = span - temple.low_delay - 1 - span / 5;
    temple.low_hold = length < cap ? length : cap;
}

static int low_open(void)
{
    return !temple.clearing && (par[P_BOW] == LOW_NEOUL ||
           (!temple.low_delay && temple.low_hold > 0));
}

/* Three short, feed-forward paths before the shared 30 ms plate.
 * Keep delay memory outside temple_reset's audio-thread clear. Only read
 * samples written after reset. No synthetic side signal or feedback. */
static float room_line[3][1024];

static inline float room_tap(unsigned voice, unsigned lag)
{
    return temple.room_valid >= lag ? room_line[voice][(temple.room_pos - lag) & 1023u] : 0;
}

static inline void sanmun_space(unsigned j, float gong, float reed, float pluck, float wet)
{
    /* Dampen the reflections independently. Keep very low frequencies
     * out of the late field so the drone and the jing can coexist. */
    temple.gong_air += 0.22f * (gong - temple.gong_air);
    temple.reed_air += 0.43f * (reed - temple.reed_air);
    temple.silk_air += 0.32f * (pluck - temple.silk_air);
    temple.gong_low += 0.016f * (temple.gong_air - temple.gong_low);
    temple.reed_low += 0.026f * (temple.reed_air - temple.reed_low);
    temple.silk_low += 0.034f * (temple.silk_air - temple.silk_low);
    float g = temple.gong_air - 0.66f * temple.gong_low;
    float r = temple.reed_air - 0.83f * temple.reed_low;
    float p = temple.silk_air - 0.87f * temple.silk_low;
    unsigned w = temple.room_pos;
    room_line[0][w] = g;
    room_line[1][w] = r;
    room_line[2][w] = p;
    /* A distant, broad jing, breath on the left, fingers on the right.
     * A longer direct-to-reflection gap leaves the double pluck clear. */
    float gl = room_tap(0, 277), gr = room_tap(0, 439);
    float rl = room_tap(1, 743), rr = room_tap(1, 557);
    float pl = room_tap(2, 853), pr = room_tap(2, 997);
    temple.room_pos = (w + 1) & 1023u;
    if (temple.room_valid < 1024) temple.room_valid++;
    temple.room += 0.002f * (wet - temple.room);
    float depth = temple.room;
    float far = 0.34f * temple.gong_air - 0.49f * gong;
    mixl[j] += 0.84f * gong + 0.74f * reed + 0.58f * pluck
             + depth * (far + 0.23f * gl + 0.12f * rl + 0.090f * pl + 0.050f * reed + 0.060f * pluck);
    mixr[j] += 0.76f * gong + 0.62f * reed + 0.82f * pluck
             + depth * (far + 0.19f * gr + 0.17f * rr + 0.056f * pr - 0.096f * reed + 0.095f * pluck);
    rsend[j] += 1.03f * g + 0.16f * (gl + gr) + 0.79f * r + 0.10f * (rl + rr) + 0.38f * p;
    esend[j] += 0.13f * g + 0.32f * r + 0.19f * p;
}

static void render_temple(uint32_t n)
{
    flute_t *f = &temple.flute;
    float wet = 0.01f * (float)par[P_REVERB] * rev_in_gain;
    int quiet = temple.stage != SAN_REPLY && f->gate <= 0;
    float air = en_playing && !en_frozen ? 0.005f * (float)par[P_BARAM] : 0;
    if (!par[P_EAVES] && !par[P_STREAM] && !par[P_LEAVES]) air = 0;
    if (!quiet) air *= score == EN_BAMBOO ? 0.30f : 0.44f;
    if (take.arc > 0) air *= 1 - .012f * (float)take.arc;
    temple.gong_age += (float)n / EN_SR;
    for (uint32_t j = 0; j < n; j++) {
        if (!(j & 31u))
            flute_control(f, (float)(n - j < 32 ? n - j : 32) / EN_SR);
        if (temple.repeats) silk_roll();
        float hiss = temple_noise();
        float gong = jing_sample(hiss) * pulse_vol * 2.38f;
        float reed = flute_sample(f, hiss) * pad_vol * 0.68f;
        float x = 0;
        for (int i = 0; i < 3; i++)
            x += silk_sample(&temple.silk[i], hiss);
        /* Anjok transfer ahead of the shared soundboard. The narrow
         * upper bands carry the finger release, even on the bass strings. */
        temple.body[8] += 0.026f * (x - temple.body[8]);
        float force = x - 0.84f * temple.body[8];
        float body = 0.34f * wood(force, temple.body, 0.027f)
                   + 0.32f * wood(force, temple.body + 2, 0.049f)
                   + 0.22f * wood(force, temple.body + 4, 0.094f)
                   + 0.11f * wood(force, temple.body + 6, 0.183f);
        temple.body[9] += 0.41f * (force - temple.body[9]);
        float pluck = 1.65f * bell_vol * (0.62f * temple.body[9] + body);
        if (!(j&7)) {
            float *v = ink_part[j/8];
            v[0] = .74f * reed;
            v[1] = .82f * pluck;
            v[2] = 0;
            v[3] = .84f * gong;
        }
        sanmun_space(j, gong, reed, pluck, wet);
    }
    temple.air_level = air;
    temple.air_quiet = quiet;
    en_pad_level = f->amp;
    /* Atomic snapshot for the panel. Keep the wind gate and all three
     * string attacks independent, including overlapping rolls. */
    uint32_t notes = par[P_PAD] && f->gate ? (uint32_t)f->note : 0;
    if (par[P_BELLS])
        for (unsigned i = 0; i < 3; ++i) {
            const silk_t *s = &temple.silk[i];
            if (s->age < 4410u) /* 100 ms before the panel release */
                notes |= (uint32_t)s->note << (8u * (i + 1u));
        }
    en_key_notes = notes;
    /* Only light the low part at an actual entrance or pitch/timbre
     * change. A simultaneous foreground attack takes priority. */
    uint32_t key = en_playing && !en_frozen && low_open() && par[P_BASS] && !bass.rest
                 ? 1u + (uint32_t)bass.midi_note + 256u * par[P_BOW] : 0;
    if (key && key != temple.low_key &&
        (temple.last_event == en_attack || !(en_attack & 255u)))
        lcd_attack(SCENE_LOW, par[P_BOW]);
    temple.low_key = key;
    temple.last_event = en_attack;
    /* Read-only feedback for the LCD. No UI reads of live voice structs. */
    uint32_t age = (uint32_t)fm_minf(48, temple.gong_age * 10);
    uint32_t scene = SCENE_GAP;
    if (temple.clearing) scene = SCENE_AIR;
    else if (f->gate && par[P_PAD])
        scene = SCENE_WIND | ((uint32_t)f->note << 8) | ((uint32_t)f->piri << 24);
    else if (temple.pick_frames && par[P_BELLS])
        scene = SCENE_PLUCK | ((uint32_t)temple.last_pick << 8) | ((uint32_t)temple.last_stick << 24);
    else if (age < 48 && par[P_PULSE])
        scene = SCENE_STRIKE | ((uint32_t)temple.chime << 24);
    else if (key) scene = SCENE_LOW | ((uint32_t)par[P_BOW] << 24);
    temple.pick_frames = temple.pick_frames > n ? temple.pick_frames - n : 0;
    en_scene = scene | ((par[P_PULSE] ? age : 48u) << 16);
}
