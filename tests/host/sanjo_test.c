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

static void check_breath(void)
{
    apply(P_MODE, MODE_GYEMYEON);
    apply(P_PADTONE, 2);
    apply(P_ROOT, 2);
    pool_set(EN_MODE_POOL[MODE_GYEMYEON]);
    for (int style = 0; style < 4; ++style) {
        unsigned prev = 100;
        for (int y = 0; y <= 100; y += 50) {
            rng = 101;
            temple_reset();
            apply(P_YEOBAEK, y);
            apply(P_JANGDAN, style);
            arcm = 0;
            for (int tick_no = 0; tick_no < 1440; ++tick_no) {
                unsigned picks = temple.pick;
                temple_tick();
                if (picks != temple.pick) assert(!temple.flute.note);
            }
            printf("300s at 72 BPM style %d Y%d cycles %u replies %u\n",
                   style, y, temple.phrase, temple.answer);
            assert(temple.answer > 0 && temple.answer < prev);
            prev = temple.answer;
        }
    }
    apply(P_BARAM, 0);
    temple_reset();
    mixl[0] = mixr[0] = 0;
    courtyard_sample(&temple.yard, 0, 0, 1);
    assert(!temple.yard.frames);
    apply(P_EAVES, 100);
    apply(P_STREAM, 100);
    apply(P_LEAVES, 100);
    uint32_t music_seed = temple.seed;
    float first = 0;
    for (int pass = 0; pass < 2; ++pass) {
        temple_reset();
        int struck = 0;
        for (int i = 0; i < 30 * EN_SR; ++i) {
            mixl[0] = mixr[0] = rsend[0] = 0;
            courtyard_sample(&temple.yard, 0, 0.5f, 1);
            assert(mixl[0] > -2 && mixl[0] < 2 && mixr[0] > -2 && mixr[0] < 2);
            if (temple.yard.clink > 0) struck = 1;
        }
        assert(struck && temple.seed == music_seed && mixl[0] != mixr[0]);
        if (pass) assert(first == mixl[0]);
        first = mixl[0];
    }
    for (int i = 0; i < 3 * EN_SR; ++i) {
        mixl[0] = mixr[0] = rsend[0] = 0;
        courtyard_sample(&temple.yard, 0, 0, 1);
    }
    assert(!rsend[0]);
    apply(P_EAVES, 0);
    apply(P_STREAM, 0);
    apply(P_LEAVES, 0);
    for (int i = 0; i < EN_SR; ++i) {
        mixl[0] = mixr[0] = rsend[0] = 0;
        courtyard_sample(&temple.yard, 0, 0.5f, 1);
    }
    assert(!rsend[0] && !mixl[0] && !mixr[0]);
    apply(P_EAVES, 70);
    apply(P_STREAM, 70);
    apply(P_LEAVES, 70);
    temple_reset();
    assert(!mixl[0] && !mixr[0]);
    en_clock(EN_CLK_START);
    en_clock(EN_CLK_TICK);
    drain();
    assert(en_ext && en_playing && temple.strike > 0);
    int held = temple.wait;
    en_clock(EN_CLK_STOP);
    drain();
    assert(!en_playing && temple.wait == held && temple.strike > 0);
    en_clock(EN_CLK_CONTINUE);
    for (int i = 0; i < 6; ++i) en_clock(EN_CLK_TICK);
    drain();
    assert(en_playing && temple.wait == held - 1);
    play_stop();
}

static void check_space(void)
{
    const int first[3] = {277, 557, 853};
    for (int v = 0; v < 3; ++v) {
        temple_reset();
        for (int i = 0; i <= 2048; ++i) {
            mixl[0] = mixr[0] = rsend[0] = esend[0] = 0;
            sanmun_space(0, i == 0 && v == 0, i == 0 && v == 1, i == 0 && v == 2, 1);
            assert(isfinite(mixl[0]) && isfinite(mixr[0]));
            if (i > 120 && i < first[v])
                assert(fabsf(mixl[0]) + fabsf(mixr[0]) < 1e-8f);
            if (i == first[v]) assert(fabsf(mixl[0]) + fabsf(mixr[0]) > 0.001f);
        }
    }
    temple_reset();
    for (int i = 0; i < 1100; i++) {
        mixl[0] = mixr[0] = rsend[0] = esend[0] = 0;
        sanmun_space(0, 0, 0, 0, 1);
        assert(!mixl[0] && !mixr[0] && !rsend[0] && !esend[0]);
    }
}

static void check_gestures(void)
{
    silk_t s = {0};
    s.depth = s.hand = 1;
    s.gesture = SILK_CHU;
    assert(silk_cents(&s, 0) < -130 && silk_cents(&s, 0.25f) == 0);
    s.gesture = SILK_TOE;
    assert(silk_cents(&s, 0) == 0 && silk_cents(&s, 0.55f) < -160);
    s.gesture = SILK_BREAK;
    assert(silk_cents(&s, 0.06f) > 180 && silk_cents(&s, 0.17f) < -20);
    assert(silk_cents(&s, 0.3f) == 0);
    assert(silk_gesture(MODE_PYEONGJO, 5, 1) == SILK_CHU);
    assert(silk_gesture(MODE_GYEMYEON, 10, 1) == SILK_BREAK);
    assert(silk_gesture(MODE_MENARI, 10, 1) == SILK_TOE);
    for (int mode = MODE_PYEONGJO; mode < EN_NMODES; ++mode) {
        apply(P_MODE, mode);
        apply(P_SIGIMSAE, 100);
        apply(P_TUNE, -50);
        for (int root = 0; root < 12; ++root) {
            apply(P_ROOT, root);
            for (int n = 45; n <= 83; ++n) {
                temple_reset();
                gayageum_pick(n, 0.98f);
                silk_t *v = temple.silk;
                for (int k = 0; k < 130; ++k) {
                    float lag = silk_delay(v, 0.01f * k);
                    assert(lag > 3 && lag < 508);
                }
                v->hand = 0;
                assert(silk_cents(v, 0.1f) == 0 && silk_cents(v, 0.6f) == 0);
            }
        }
    }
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
    apply(P_MODE, MODE_GYEMYEON);
    apply(P_ROOT, 2);
    /* Extreme registers and loss settings. The open string settles at
     * its tuned length, while the accented stroke bends and returns. */
    for (int i = 0; i < 2; ++i) {
        temple_reset();
        apply(P_BTONE, 100 * i);
        apply(P_SIGIMSAE, 100 * i);
        gayageum_pick(i ? 81 : 45, 0.98f);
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
    apply(P_MODE, settings[P_MODE]);
    apply(P_SIGIMSAE, settings[P_SIGIMSAE]);
    apply(P_BTONE, settings[P_BTONE]);
    arcm = 0;
    temple_reset();
    temple_tick();
    assert(temple.strike > 0 && !temple.pick && !temple.flute.note);
    for (int k = 1; k < 52; k++)
        temple_tick();
    assert(!temple.pick && !temple.flute.note);
    temple_tick();
    assert(!temple.pick && temple.flute.note && temple.gong[1].amp > 0);
    for (int k = 53; k < 130 && temple.stage != SAN_TAIL; k++) {
        temple_tick();
        if (temple.repeats) {
            assert(temple.pick == 2 && temple.repeats == 1);
            int gap = temple.roll_gap;
            assert(gap > 2205 && gap < 4851);
            for (int j = 0; j < gap; ++j) silk_roll();
            assert(temple.pick == 2);
            silk_roll();
            assert(temple.pick == 3 && !temple.repeats);
        }
    }
    assert(!temple.flute.note && temple.pick == 5 && !temple.response);
    assert(temple.silk[0].note == 52 || temple.silk[1].note == 52 || temple.silk[2].note == 52);
    for (int pass = 0; pass < 3; pass++) {
        temple_reset();
        apply(P_DENSITY, 85);
        silk_answer(62);
        silk_answer(62);
        assert(temple.repeats == 2);
        if (pass == 1) en_frozen = 1;
        if (pass == 2) apply(P_ROOT, 4);
        for (int k = 0; k < 10000; ++k)
            if (temple.repeats) silk_roll();
        assert(!temple.repeats && temple.pick == (pass ? 2u : 4u));
        en_frozen = 0;
        apply(P_ROOT, 2);
    }
    apply(P_DENSITY, settings[P_DENSITY]);
    en_freeze(1);
    drain();
    int wait = temple.wait;
    tick();
    assert(wait == temple.wait);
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

static void check_instruments(void)
{
    int32_t out[512];
    apply(P_PADTONE, 2);
    apply(P_MODE, MODE_YUKJA);
    apply(P_SIGIMSAE, 100);
    apply(P_ROOT, 0);
    apply(P_TUNE, -50);
    pool_set(EN_MODE_POOL[MODE_YUKJA]);
    assert(silk_gesture(MODE_YUKJA, 0, 1) == SILK_YO);
    assert(silk_gesture(MODE_YUKJA, 5, 1) == SILK_OPEN);
    assert(silk_gesture(MODE_YUKJA, 8, 1) == SILK_YUKJA);
    for (int i = 0; i < 36; ++i) {
        apply(P_WIND, i & 1);
        apply(P_PLUCK, (i >> 1) & 1);
        apply(P_BOW, (i >> 2) % 3);
        apply(P_CHIME, i / 12);
        temple_reset();
        play_start(1);
        temple.low_hold = 8;
        apply(P_BASS, 100);
        jing_strike(1);
        daegeum_note(68, 6);
        silk_pluck(36, .95f, 0);
        assert(temple.chime == i / 12 && temple.flute.piri == (i & 1));
        assert(temple.silk[0].stick == (unsigned)((i >> 1) & 1));
        for (int k = 0; k < 100; ++k) {
            render_chunk(out, 256, 4096);
            assert(temple.silk[0].lag > 0 && temple.silk[0].lag < 1020);
            assert(temple.bowed == ((i >> 2) % 3));
            for (int j = 0; j < 256; ++j)
                assert(isfinite(mixl[j]) && isfinite(mixr[j]));
        }
        play_stop();
    }
    quiet();
}

static void check_dialogue(void)
{
    apply(P_MODE, MODE_PYEONGJO);
    pool_set(EN_MODE_POOL[MODE_PYEONGJO]);
    apply(P_ROOT, 2);
    apply(P_JANGDAN, 2);
    apply(P_YEOBAEK, 55);
    apply(P_DENSITY, 40);
    arcm = 0;
    temple_reset();
    int joined = 0, resumed = 0, silence = 0, led = 0;
    for (int k = 0; k < 330; k++) {
        unsigned pick = temple.pick;
        int degree = temple.degree, pos = temple.pos, gate = temple.flute.note;
        temple_tick();
        if (temple.pick != pick && !pick) {
            assert(!gate && pos == 3 && temple.degree == degree);
            joined++;
        }
        if (!gate && temple.flute.note && !temple.phrase && pos == 3) {
            assert(joined && temple.degree == 1 && degree == 1);
            resumed++;
        }
        if (temple.clearing) {
            assert(!temple.flute.note && pick == temple.pick && !temple.repeats);
            silence++;
        }
        if (temple.phrase == 1 && temple.pick != pick && !pos) {
            assert(!temple.clearing && temple.form == SILK_FIRST);
            led++;
            break;
        }
    }
    assert(joined == 1 && resumed == 1 && silence >= 30 && led == 1);
    temple_reset();
    assert(!temple.clearing && !temple.response);
}

static void check_bow_phrasing(void)
{
    temple_reset();
    apply(P_MODE, MODE_PYEONGJO);
    apply(P_BOW, 1);
    apply(P_SIGIMSAE, 65);
    play_start(1);
    temple.stage = SAN_BREATH;
    temple.wait = 64;
    ajaeng_cue(0);
    assert(temple.gesture_length > 1);
    float peak = 0;
    for (int k = 0; k < 6000; ++k) {
        float bend = fabsf(ajaeng_bend(.001f));
        if (k < 2100 || k > 4500) assert(bend == 0);
        peak = fm_maxf(peak, bend);
    }
    assert(peak > 10 && peak < 24);
    apply(P_SIGIMSAE, 0);
    ajaeng_cue(0);
    for (int k = 0; k < 6000; ++k) assert(ajaeng_bend(.001f) == 0);
    apply(P_SIGIMSAE, 100);
    ajaeng_cue(0);
    temple.gesture_time = .64f;
    assert(ajaeng_bend(.004f) != 0);
    en_frozen = 1;
    for (int k = 0; k < 100; ++k) ajaeng_bend(.004f);
    assert(!temple.gesture_length && !temple.bend_cents);
    en_frozen = 0;
    temple.wait = 1;
    ajaeng_cue(0);
    assert(!temple.gesture_length);
    temple.wait = 64;
    temple.phrase = 1;
    ajaeng_cue(1);
    assert(temple.gesture_length > 0);
    temple.flute.gate = 1;
    ajaeng_bend(.001f);
    assert(!temple.gesture_length);
    play_stop();
    quiet();
}

static void check_bamboo(void)
{
    int16_t settings[P_NPARAMS];
    uint16_t mask;
    en_init();
    en_piece(EN_BAMBOO, settings, &mask);
    assert(settings[P_MODE] == MODE_MENARI && settings[P_LEAVES] > 0);
    assert(!settings[P_PULSE] && !settings[P_BELLS] && !settings[P_BASS]);
    en_score(EN_BAMBOO);
    for (int i = 0; i < P_NPARAMS; i++) en_set(i, settings[i]);
    en_pool(mask);
    en_regrow();
    drain();
    temple_tick();
    assert(temple.clearing && !temple.flute.note);
    int prev = 0, gaps = 0;
    for (int i = 0; i < 900; i++) {
        if (temple.wait) { temple_tick(); continue; }
        temple_tick();
        int note = temple.flute.note;
        if (note) {
            assert(note != prev && note >= 64 && note <= 76);
            assert(mask & (1u << ((note - 64) % 12)));
        } else {
            assert(temple.clearing && temple.wait >= 4);
            if (!temple.row) assert(prev == 64);
            gaps++;
        }
        assert(!temple.pick_frames && temple.gong_age >= 30);
        prev = note;
    }
    assert(gaps > 8);
    en_score(0);
    en_regrow();
    drain();
    temple_tick();
    assert(temple.gong_age == 0);
}

static void check_weather_bridge(void)
{
    en_init();
    en_play(1);
    drain();
    en_frozen = 0;
    par[P_EAVES] = 65;
    par[P_BARAM] = 20;
    courtyard_t *a = &temple.yard;
    for (int i=0;i<3;++i) {
        unsigned before=en_chime_hit;
        ink_clear();
        eave_strike(a,.3f);
        assert(en_chime_hit==before+(i==0));
        ink_advance(2205);
        assert((en_ink[0] >> 24) == (i == 0 ? 16u : 0u));
        par[P_EAVES] = i ? 65 : 0;
        if (i) par[P_BARAM]=0;
    }
    score=EN_PALACE;
    courtyard_mix(a);
    field_bridge();
    score=EN_RAIN;
    for (unsigned i=0;i<FIELD_TICKS/2;i++) courtyard_mix(a);
    assert(a->rain>.49f && a->rain<.51f);
    float halfway=a->rain;
    field_bridge();
    score=EN_MOON;
    courtyard_mix(a);
    assert(fabsf(a->rain-halfway)<.0001f);
    for (unsigned i=1;i<FIELD_TICKS;i++) courtyard_mix(a);
    assert(!a->rain && !a->blend && !a->remaining);
}

static void check_bridge(void)
{
    int32_t lr[512];
    int16_t p[P_NPARAMS];
    uint16_t mask;
    en_init();
    for (int pass = 0; pass < 2; ++pass) {
        int id = pass ? 0 : EN_SEOUL;
        en_piece(id, p, &mask);
        if (pass) en_bridge();
        en_score(id);
        for (int k = 0; k < P_NPARAMS; k++) en_set(k, p[k]);
        en_pool(mask);
        en_regrow();
        en_play(1);
        unsigned frames = temple.yard.frames;
        en_render(lr, 256, 4096);
        if (pass) assert(score == EN_SEOUL && fade_out);
        for (int j = 0; j < 100; ++j) en_render(lr, 256, 4096);
        assert(score == id && !fade_out && !fade_in && !carry_air);
        assert(temple.yard.frames >= frames + 25000);
    }
    en_set(P_EVOLVE, 0);
    en_bridge();
    en_regrow();
    for (int j = 0; j < 80; ++j) en_render(lr, 256, 4096);
    assert(!colour && !carry_air && q_r == q_w);
}

static void check_low_parts(void)
{
    for (int i = 0; i < EN_NPIECES; i++) {
        int piece = en_slot(i);
        int16_t params[P_NPARAMS];
        uint16_t mask;
        en_init();
        en_piece(piece, params, &mask);
        static const int levels[] = {45,16,0,71,23,31,0,0,36};
        assert(params[P_BOW] == (piece == EN_SEA ? LOW_SAENG : LOW_NEOUL));
        assert(params[P_BASS] == levels[i]);
        if (piece && piece != EN_SEA && piece != EN_PALACE && piece != EN_SEOUL) continue;
        if (piece != EN_SEA) params[P_BOW] = LOW_AJAENG;
        en_score(piece);
        for (int p = 0; p < P_NPARAMS; p++) en_set(p, params[p]);
        en_pool(mask);
        en_regrow();
        drain();
        int active = 0, onsets = 0, previous = 0;
        for (int t = 0; t < 1024; t++) {
            temple_tick();
            int gate = low_open();
            active += gate;
            onsets += gate && !previous;
            previous = gate;
        }
        assert(active > 0 && active < 850 && onsets >= 3);
        int32_t audio[512];
        play_start(1);
        apply(P_BASS, 100);
        apply(P_ECHO, 100);
        apply(P_REVERB, 100);
        temple.clearing = temple.low_delay = 0;
        temple.low_hold = 8;
        for (int k = 0; k < 640; k++) {
            if (k < 120 && k % 4 == 0) {
                apply(P_BOW, (k / 4) % 3);
                jing_strike(1);
            }
            if (k == 120) apply(P_BOW, params[P_BOW]);
            if (k == 260) {
                assert(en_bass_level > .7f);
                temple.low_hold = 0;
            }
            render_chunk(audio, 256, 2.0f);
            for (int j = 0; j < 256; j++) {
                assert(isfinite(mixl[j]) && isfinite(mixr[j]));
                assert(audio[2*j] > -8388608 && audio[2*j] < 8388608);
                assert(audio[2*j+1] > -8388608 && audio[2*j+1] < 8388608);
            }
        }
        assert(en_bass_level < .01f);
        apply(P_BOW, LOW_NEOUL);
        temple.clearing = temple.low_hold = 0;
        assert(low_open());
    }
}

static void check_collection(void)
{
    int16_t params[P_NPARAMS];
    uint16_t mask;
    for (int piece = EN_RIVER; piece <= EN_MOON; piece++) {
        en_init();
        en_piece(piece, params, &mask);
        if (piece == EN_SEA) params[P_BOW] = LOW_AJAENG;
        en_score(piece);
        for (int p = 0; p < P_NPARAMS; p++) en_set(p, params[p]);
        en_pool(mask);
        en_regrow();
        drain();
        int winds = 0, strikes = 0, roll = 0, bowed = 0, gaps = 0;
        for (int t = 0; t < 1024; t++) {
            temple_tick();
            if (temple.flute.note) {
                assert(mask & (1u << ((temple.flute.note - params[P_ROOT]) % 12)));
                winds |= 1 << temple.flute.piri;
            }
            strikes |= 1 << temple.chime;
            roll |= temple.repeats > 0;
            bowed |= temple.gesture_length > 0;
            gaps |= temple.clearing;
            if (t == 512) temple_next();
        }
        assert(temple.phrase >= 2);
        if (piece == EN_MOON) assert(roll && temple.pick > 12);
        if (piece == EN_RAIN) assert(temple.pick && temple.last_stick);
        if (piece == EN_PALACE) assert((strikes & 6) == 6);
        if (piece == EN_SEA) assert(bowed && gaps);
        if (piece == EN_SNOW) assert(temple.pick && temple.pick < 18);
        if (piece == EN_RIVER) assert(winds == 3);
    }
}

/* Sea updates the banks every 128 frames. Exercise a whole period
 * and the wrap, including the lagging bank at the start. */
static void check_sea_phase(void)
{
    en_init();
    en_score(EN_SEA);
    en_set(P_STREAM, 70);
    drain();
    courtyard_t yard = {0};
    yard.stream = 1.0f;
    for (unsigned n = 0; n <= 524288u; n += 128u) {
        yard.frames = n;
        courtyard_mix(&yard);
        for (int i = 0; i < 2; ++i) {
            float side = i ? -1.0f : 1.0f;
            float phase = (float)n / 524288.0f + side * .045f;
            float expected = (.72f + side * .08f) * (1.10f + .72f * sinf(FM_TWO_PI * phase));
            assert(fabsf(yard.bank[i].current - expected) < .00001f);
        }
    }
}

static void check_jeonggan(void)
{
    int32_t out[512];
    int16_t p[P_NPARAMS];
    uint16_t mask;
    en_init();
    en_piece(0,p,&mask);
    p[P_PAD]=p[P_BELLS]=p[P_BASS]=p[P_EAVES]=0;
    for (int i=0; i<P_NPARAMS; ++i) en_set(i,p[i]);
    en_pool(mask);
    en_regrow();
    en_play(1);
    for (int i=0; i<200; ++i) en_render(out,256,4096);
    assert(en_ink_head==23);
    unsigned hits=0;
    for (unsigned i=0; i<en_ink_head; ++i) {
        assert(!(en_ink[i]&0xffffffu));
        if (en_ink[i]>>24) ++hits;
    }
    assert(hits);
    en_play(0);
    en_render(out,256,4096);
    assert(!en_ink_head);
    for (int i=0;i<EN_INK_RING;i++) assert(!en_ink[i]);
    for (int row=0;row<EN_INK_ROWS;row++) {
        ink_peak[row]=.01f;
        ink_advance(2205);
        ink_peak[row]=.15f;
        ink_advance(2205);
        assert(en_ink[2*row] && en_ink[2*row]<en_ink[2*row+1]);
        assert(!(en_ink[2*row+1]&~(255u<<(8*row))));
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
    for (int mode = MODE_PYEONGJO; mode < EN_NMODES; mode++) {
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
    check_gestures();
    check_breath();
    check_space();
    check_instruments();
    check_dialogue();
    check_bow_phrasing();
    check_bamboo();
    check_collection();
    check_sea_phase();
    check_low_parts();
    check_weather_bridge();
    check_bridge();
    assert(invalid_audio(NAN) && invalid_audio(INFINITY) && invalid_audio(-INFINITY));
    assert(!invalid_audio(-1.0f) && !invalid_audio(0.0f));
    int32_t stereo[2];
    stereo_out(stereo, 9, -9);
    assert(stereo[0] > 0 && stereo[0] < 7304000 && stereo[0] == -stereo[1]);
    stereo_out(stereo, NAN, 1);
    assert(!stereo[0] && !stereo[1]);
    for (int i=0;i<11025;i++) stereo_out(stereo,.1f,.2f);
    assert(!stereo[0] && !stereo[1]);
    for (int i=0;i<882;i++) stereo_out(stereo,.1f,.2f);
    assert(stereo[0]>0 && stereo[1]>stereo[0] && !fault_hold);
    en_init();
    en_play(1);
    en_sleep(120);
    drain();
    assert(sleep_frames == 317520000u);
    sleep_frames = SLEEP_FADE/2 + 2;
    en_render(stereo,1,4096);
    assert(sleep_amp > .49f && sleep_amp < .51f);
    sleep_frames = 1;
    en_render(stereo,1,4096);
    assert(en_asleep && !en_playing && !stereo[0] && !stereo[1]);
    en_play(1);
    en_render(stereo,1,4096);
    assert(!en_asleep && en_playing && sleep_amp > 0 && sleep_amp < .01f);
    check_jeonggan();
    puts("sanjo: 36 ensembles, 4 modes x 12 roots, edited pools, cadences, low voices, tuning, sigimsae and jeonggan ok");
    return 0;
}
