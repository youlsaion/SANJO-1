/* SPDX-License-Identifier: MPL-2.0
 * Private to amb.c. Composition never consumes the noise, bow or field streams.
 * A take lives in RAM only. Zero-initialised state preserves unseeded DSP probes. */
#pragma once

static uint32_t take_seed;
static uint8_t previous_intro[EN_NPIECES];
static uint8_t previous_form[EN_NPIECES], previous_curve[EN_NPIECES];
static struct {
    uint32_t random;
    int active, character, intro, space, strength;
    int variant, stretch;
    int memory[3], heard, reply, long_call;
    uint32_t frames;
    int curve, arc, section;
    int arrangement, previous, last_row;
    int weather, chime_reply;
    float base_hand;
    unsigned phrase;
    float hand;
} take;

static uint32_t take_roll(void)
{
    uint32_t x = take.random;
    x ^= x << 13;
    x ^= x >> 17;
    return take.random = x ^ (x << 5);
}

static int choose(int count)
{
    return (int)((take_roll() >> 8) % (unsigned)count);
}

static void take_begin(void)
{
    /* Weighted character from still (0) to intense (4), in menu order. */
    static const uint8_t voices[EN_NPIECES][6] = {
        {0,1,1,2,2,3}, {1,2,2,3,3,4}, {0,0,0,1,1,2},
        {0,0,1,1,1,2}, {0,1,1,2,2,3}, {0,1,1,2,2,3},
        {1,2,2,3,3,4}, {0,1,1,2,2,3}, {1,2,3,3,4,4}
    };
    int slot = en_index(score);
    take.active = take_seed && par[P_EVOLVE] > 0;
    take.random = take_seed ^ (0x9e3779b9u * (unsigned)(slot + 1));
    if (!take.random) take.random = 1u;
    take.strength = take.active ? par[P_EVOLVE] : 0;
    take.intro = take.space = 0;
    take.hand = 1;
    take.arrangement = 0;
    take.previous = take.last_row = -1;
    take.frames = take.arc = take.section = 0;
    take.weather = take.chime_reply = 0;
    take.variant = take.stretch = 0;
    take.phrase = ~0u;
    take.heard = take.reply = take.long_call = 0;
    if (!take.active) return;
    take_roll();
    take.character = voices[slot][choose(6)];
    int mood = take.character - 2;
    take.space = (-mood * 9 + choose(11) - 5) * take.strength / 65;
    take.hand = 1 + .0017f * (float)(mood * take.strength);
    take.intro = choose(4);
    if (previous_intro[slot] == take.intro + 1)
        take.intro = (take.intro + 1 + choose(3)) % 4;
    if (take.strength < 30 && choose(30) >= take.strength) take.intro = 0;
    take.base_hand = take.hand;
    take.curve = choose(4);
    if (previous_curve[slot] == take.curve + 1)
        take.curve = (take.curve + 1 + choose(3)) % 4;
    take.arrangement = choose(6);
    if (previous_form[slot] == take.arrangement + 1)
        take.arrangement = (take.arrangement + 1 + choose(5)) % 6;
    take.weather = choose(5) - 2;
}

/* Five minutes of running audio. Common endpoints let consecutive forms
 * join without a jump. Update expression only at event boundaries. */
static void take_shape(void)
{
    static const int8_t form[4][6] = {
        {-6,-3, 3, 9, 4,-6}, {-6,7,-4, 6, 8,-6},
        {-6,-8,-5,-9,-4,-6}, {-6,9, 5, 1,-4,-6}
    };
    if (!take.active) return;
    const uint32_t minute = 60u * EN_SR;
    if (take.frames >= minute * 5u) {
        take.frames %= minute * 5u;
        take.curve = (take.curve + 1 + choose(3)) % 4;
        /* Exclude both recent forms, with bounded work in the audio callback. */
        int next = (take.arrangement + 1 + choose(5)) % 6;
        if (next == take.previous) next = (next + 1) % 6;
        if (next == take.arrangement) next = (next + 1) % 6;
        take.previous = take.arrangement;
        take.arrangement = next;
        take.weather = choose(5) - 2;
    }
    unsigned i = take.frames / minute;
    int fraction = (int)((take.frames % minute) / (uint32_t)EN_SR);
    const int8_t *a = form[take.curve];
    take.arc = (a[i] * (60-fraction) + a[i+1] * fraction) * take.strength / 3000;
    take.hand = take.base_hand * (1 + .018f * (float)take.arc);
}

/* Choose a contour once, never independently per note. Keep both ends
 * intact, particularly the falling Menari cadence and Yukja bend. */
static void take_phrase(unsigned phrase)
{
    if (!take.active || take.phrase == phrase) return;
    /* Presets may reset the synth several times before the first audible tick. */
    if (take.phrase == ~0u) {
        int slot = en_index(score);
        previous_intro[slot] = (uint8_t)(take.intro + 1);
        previous_form[slot] = (uint8_t)(take.arrangement + 1);
        previous_curve[slot] = (uint8_t)(take.curve + 1);
    }
    take.phrase = phrase;
    /* Latch changes only between phrases. Offset the four boundaries
     * without consuming the melodic random stream. River keeps the
     * auditioned minute marks. Never cut a roll or a wind note short. */
    int sec = (int)(take.frames / (uint32_t)EN_SR);
    int part = 0;
    for (int j=1;j<=4;++j) {
        int offset = score == EN_RIVER ? 0 : ((take.character*7 + take.curve*11 + j*13) % 21)-10;
        if (sec >= 60*j + offset) part = j;
    }
    if (score != EN_RIVER && (take.curve & 1) && (part == 1 || part == 2)
        && score != EN_RAIN && score != EN_SEOUL) part = 3-part;
    static const uint8_t sections[6][5] = {
        {0,1,2,3,4}, {2,0,3,4,1}, {3,1,4,0,2},
        {1,4,0,2,3}, {0,3,1,4,2}, {2,4,3,1,0}
    };
    take.section = sections[take.arrangement][part];
    int old = take.variant;
    take.variant = choose(100) < take.strength + take.arc ? 1 + choose(3) : 0;
    if (old && take.variant == old) take.variant = 1 + old % 3;
    take.stretch = choose(3) - 1;
}

static int contour_degree(int d, int i, int count)
{
    static const int8_t turns[4][3][3] = {
        {{1,1,0},{-1,0,1},{0,1,-1}},
        {{1,0,-1},{-1,-1,0},{1,0,1}},
        {{1,1,0},{0,1,0},{-1,0,0}},
        {{0,1,-1},{1,0,0},{-1,1,0}}
    };
    int m = par[P_MODE] - MODE_PYEONGJO;
    if (!take.variant || (unsigned)m >= 4 || i <= 0 || i >= count-1) return d;
    if (m >= 2 && i >= count-2) return d;
    int v = d + turns[m][take.variant-1][(i-1)%3];
    return v < 0 || v > 5 ? d : v;
}

static int breath_length(int ticks, int i)
{
    if (ticks < 3 || !take.active) return ticks;
    return ticks + (i & 1 ? -take.stretch : take.stretch);
}

/* Remember degrees rather than absolute pitches. An answer can quote,
 * reflect, or leave the caller's cadence alone. */
static void remember_call(int degree, int ticks)
{
    if (!take.active) return;
    take.memory[2] = take.memory[1];
    take.memory[1] = take.memory[0];
    take.memory[0] = degree;
    if (take.heard < 3) ++take.heard;
    take.long_call = ticks >= 6;
    take.reply = choose(100) < take.strength + take.arc ? 1 + choose(3) : 0;
}

static int answer_degree(int original, int i)
{
    if (!take.reply || i >= take.heard) return original;
    int d = take.memory[i] % 5;
    return take.reply == 1 ? d : take.reply == 2 ? 4-d : original;
}
