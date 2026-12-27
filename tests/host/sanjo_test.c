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
    puts("sanjo: 3 modes x 12 roots, edited pools, cadences, drone, tuning ok");
    return 0;
}
