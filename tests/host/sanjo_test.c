/* SPDX-License-Identifier: MPL-2.0
 * Exercise the DSP's private pitch and phrase state without adding test
 * hooks to the audio interrupt. Compile this translation unit on its own. */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "amb.c"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    (void)st; (void)a; (void)b;
}

static void check_mode(int mode, int root, uint32_t mask)
{
    int32_t out[512];
    en_set(P_ROOT, root);
    en_set(P_MODE, mode);
    en_pool(mask);
    en_set(P_FIFTH, 100);
    en_render(out, 256, 4096);
    for (int k = 0; k < 8; k++) {
        assert(en_chord_root == root && bass.midi_note % 12 == root && !bass.rest);
        assert(bass.target == (float)bass.midi_note);
        for (int v = 0; v < 4; v++)
            assert(mask & (1u << ((en_chord[v] + 12 - root) % 12)));
        int prev = 0;
        for (int i = 0; i < 6; i++) {
            int n = bell_note(0, k);
            int pc = (n + 12 - root) % 12;
            assert(mask & (1u << pc));
            if (mode == MODE_MENARI && mask == 0x4A9 && pc == 10)
                assert(n < prev);
            prev = n;
            if (i == 5)
                assert(!pc);
        }
        drift_left = 1.0f;
        control(32);
        assert(bass.midi_note % 12 == root);
        sixteenth = 0;
        tick();
        assert(deg == (k + 1) % 4);
        /* Start the next independent six-note probe after any tape hits. */
        phrase_pos[0] = 0;
    }
}

static void check_sigimsae(void)
{
    pad_t v = {0};
    apply(P_MODE, MODE_GYEMYEON);
    apply(P_ROOT, 2);
    pool_set(EN_MODE_POOL[MODE_GYEMYEON]);
    apply(P_SIGIMSAE, 100);
    v.rate = 32.0f / (8.0f * EN_SR);
    v.peak = 0.9f;
    v.note = 65.0f;
    uint32_t seed = rng;
    for (int i = 0; i < 120; i++)
        sigimsae(&v);
    assert(sigimsae(&v) == -55.0f);
    v.t = 0.2f;
    float rise = sigimsae(&v);
    assert(rise > -55.0f && rise < 0.0f);
    v.t = 0.45f;
    float lo = 0, hi = 0;
    for (int i = 0; i < 1500; i++) {
        float cents = sigimsae(&v);
        assert(cents >= -35.0f && cents <= 35.0f);
        lo = fminf(lo, cents);
        hi = fmaxf(hi, cents);
    }
    assert(lo < -20.0f && hi > 20.0f);
    v.t = 0.8f;
    assert(sigimsae(&v) == -62.0f);
    assert(rng == seed);
    apply(P_SIGIMSAE, 0);
    for (int i = 0; i < 120; i++)
        sigimsae(&v);
    assert(sigimsae(&v) == 0.0f);
    apply(P_SIGIMSAE, 100);
    v.note = 62;
    assert(sigimsae(&v) == 0.0f);
    v.note = 69;
    assert(sigimsae(&v) == 0.0f);
    v.note = 65;
    v.rate = 32.0f / (0.5f * EN_SR);
    v.t = 0.5f;
    assert(sigimsae(&v) == 0.0f);
}

static void check_sanmun(void)
{
    int32_t out[512];
    int16_t settings[P_NPARAMS];
    uint16_t mask;
    en_piece(0, settings, &mask);
    for (int i = 0; i < P_NPARAMS; i++)
        en_set(i, settings[i]);
    en_pool(mask);
    en_regrow();
    en_render(out, 256, 4096);
    assert(sanmun());
    /* Extreme registers and loss settings. The open string settles at
     * its tuned length, while the accented stroke bends and returns. */
    for (int i = 0; i < 2; ++i) {
        temple_reset();
        apply(P_BTONE, 100 * i);
        apply(P_SIGIMSAE, 100 * i);
        gayageum_pick(i ? 83 : 45, 0.98f);
        silk_t *s = &temple.silk[0];
        float shortest = s->period;
        for (int k = 0; k < 2 * 44100; ++k) {
            float x = silk_sample(s, temple_noise());
            assert(fabsf(x) < 8 && s->lag > 2 && s->lag < 508);
            if (k > 4410 && s->lag < shortest) shortest = s->lag;
        }
        assert(shortest / s->period > (i ? 0.86f : 0.999f));
        if (i) assert(shortest < 0.94f * s->period);
        assert(fabsf(s->lag - s->period) < 0.002f);
    }
    apply(P_SIGIMSAE, settings[P_SIGIMSAE]);
    apply(P_BTONE, settings[P_BTONE]);
    temple_reset();
    temple_tick();
    assert(temple.strike > 0 && !temple.pick && !temple.flute.note);
    for (int k = 1; k < 52; k++)
        temple_tick();
    assert(!temple.pick && !temple.flute.note);
    temple_tick();
    assert(temple.pick == 1 && temple.silk[0].note && temple.gong[1].amp > 0);
    for (int k = 53; k <= 68; k++)
        temple_tick();
    assert(temple.flute.note && temple.pick == 2);
    en_freeze(1);
    drain();
    int wait = temple.voice_wait;
    tick();
    assert(wait == temple.voice_wait);
    en_freeze(0);
    drain();
    for (int root = 0; root < 12; root++) {
        apply(P_ROOT, root);
        apply(P_BOCT, root % 2 ? -2 : 2);
        pool_set(0x43);
        temple_reset();
        for (int k = 0; k < 350; k++) {
            temple_tick();
            int note = temple.flute.note;
            assert(!note || (pool & (1u << ((note + 12 - root) % 12))));
            for (int i = 0; i < 3; i++) {
                silk_t *s = &temple.silk[i];
                assert(!s->note || (s->period < 508 && s->period > 2));
                assert(!s->note || (pool & (1u << ((s->note + 12 - root) % 12))));
            }
            render_chunk(out, 256, 2);
        }
    }
    play_stop();
    assert(!temple.flute.gate);
    quiet();
    assert(!temple.strike && !temple.silk[0].note && !temple.flute.note);
}

int main(void)
{
    int32_t out[512];
    int16_t params[P_NPARAMS];
    uint16_t mask;
    en_piece(0, params, &mask);
    assert(params[P_MODE] == MODE_PYEONGJO && mask == 0x2A5);
    en_init();
    en_play(1);
    for (int mode = MODE_PYEONGJO; mode <= MODE_MENARI; mode++) {
        for (int root = 0; root < 12; root++) {
            check_mode(mode, root, EN_MODE_POOL[mode]);
            check_mode(mode, root, 0x43); /* custom pool with no fifth */
        }
    }
    check_mode(MODE_MENARI, 4, 0x4A9);
    /* G above E, +10 cents. Measure the frequency used by a real bell. */
    float ratio = exp2f(10.0f / 1200.0f);
    assert(fabsf(mtof(tuned(67)) / mtof(67.0f) - ratio) < 0.00001f);
    quiet();
    bell_voice(0, 67, 0.8f, 0);
    assert(fabsf(bell[0].cinc * EN_SR / mtof(67.0f) - ratio) < 0.00001f);
    pad_t probe = {0};
    probe.note = 67.0f;
    motion = 0;
    pad_coefs(&probe, 0);
    float centre = (probe.inc[0] + probe.inc[1]) * 0.5f * EN_SR;
    assert(fabsf(centre / mtof(67.0f) - ratio) < 0.00001f);
    /* Probe a non-tonic glide target, then restore the actual drone. */
    bass_to(7);
    assert(fabsf(mtof(bass.target) / mtof(43.0f) - ratio) < 0.00001f);
    bass_to(4);
    assert(bass.target == 40.0f);
    assert(en_mode_cents(MODE_DORIAN, 3) == 0);
    en_set(P_MODE, MODE_DORIAN);
    en_pool(EN_MODE_POOL[MODE_DORIAN]);
    en_render(out, 256, 4096);
    assert(tuned(67) == 67.0f);
    check_sigimsae();
    check_sanmun();
    puts("sanjo: 3 modes x 12 roots, edited pools, cadences, drone, tuning and sigimsae ok");
    return 0;
}
