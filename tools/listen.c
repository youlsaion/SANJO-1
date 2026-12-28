/* SPDX-License-Identifier: MPL-2.0
 * Compile separately against the reference and working DSP. One process
 * per take keeps the generator, tape and reverb initial states identical. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "amb.h"

static int trace, elapsed;
void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    if (trace && (st == 0x90 || st == 0x91 || st == 0x99))
        fprintf(stderr, "%.3f,%u,%u,%u\n", elapsed / 44100., st & 15, a, b);
}

int main(int argc, char **argv)
{
    int16_t params[P_NPARAMS];
    uint16_t pool;
    int32_t frames[512];
    int mode, i, left, previous = -1;
    if (argc < 2 || argc > 4)
        return 2;
    for (mode = 0; mode < EN_NMODES; mode++)
        if (!strcmp(argv[1], EN_MODE_NAME[mode]))
            break;
    if (mode == EN_NMODES)
        return 2;
    en_init();
    int piece = getenv("SANJO_PIECE") ? atoi(getenv("SANJO_PIECE")) : 0;
    if (piece != en_slot(en_index(piece))) return 2;
    en_piece(piece, params, &pool);
    params[P_MODE] = mode;
    if (argc >= 3) {
        for (i = 0; i < P_NPARAMS; i++)
            if (!strcmp(en_param_info(i)->name, "Sigimsae"))
                break;
        if (i == P_NPARAMS)
            return 2;
        params[i] = (int16_t)atoi(argv[2]);
    }
    if (argc == 4) {
        if (!strcmp(argv[3], "rhodes")) {
            params[P_PADTONE] = 0;
        } else {
            int layer = !strcmp(argv[3], "jing") ? P_PULSE : !strcmp(argv[3], "daegeum") ? P_PAD
                      : !strcmp(argv[3], "bass") ? P_BASS
                      : !strcmp(argv[3], "gayageum") ? P_BELLS : -1;
            if (layer < 0) return 2;
            for (i = P_PAD; i <= P_PULSE; i++)
                if (i != layer) params[i] = 0;
        }
    }
#ifdef DRY_SILK
    params[P_REVERB] = params[P_ECHO] = 0;
    if (getenv("SILK_DENSITY")) params[P_DENSITY] = (int16_t)atoi(getenv("SILK_DENSITY"));
#endif
#ifdef SANJO_BREATH
    if (getenv("YEOBAEK")) params[P_YEOBAEK] = (int16_t)atoi(getenv("YEOBAEK"));
    if (getenv("JANGDAN")) params[P_JANGDAN] = (int16_t)atoi(getenv("JANGDAN"));
    if (getenv("BARAM")) params[P_BARAM] = (int16_t)atoi(getenv("BARAM"));
#endif
#ifdef SANJO_NATURE
    if (getenv("SOLO")) {
#ifdef SANJO_MIXER
        int mask = atoi(getenv("SOLO"));
        if (!(mask & 1)) params[P_LEAVES] = 0;
        if (!(mask & 2)) params[P_STREAM] = 0;
        if (!(mask & 4)) params[P_EAVES] = 0;
#else
        extern int nature_mask;
        nature_mask = atoi(getenv("SOLO"));
#endif
        for (i = P_PAD; i <= P_PULSE; i++) params[i] = 0;
    }
#endif
#ifdef SANJO_TIMBRE
    const char *choices = getenv("VOICES");
    if (choices) {
        if (strlen(choices) != 4) return 2;
        for (i = 0; i < 4; ++i) {
            int value = choices[i] - '0';
            if (value < 0 || value > (i == 3 ? 2 : 1)) return 2;
            params[P_WIND + i] = (int16_t)value;
        }
    }
#endif
    en_score(piece);
    en_seed(getenv("SANJO_SEED") ? (uint32_t)strtoul(getenv("SANJO_SEED"), NULL, 10) : 101);
    if (getenv("SANJO_EVOLVE")) params[P_EVOLVE] = (int16_t)atoi(getenv("SANJO_EVOLVE"));
    if (getenv("SANJO_TRACE")) trace = params[P_MIDI] = 1;
    for (i = 0; i < P_NPARAMS; i++)
        en_set(i, params[i]);
    en_pool(EN_MODE_POOL[mode]);
    en_regrow();
    en_play(1);
    int seconds = getenv("SANJO_SECONDS") ? atoi(getenv("SANJO_SECONDS")) : 90;
    if (seconds < 1 || seconds > 3600) return 2;
    for (left = seconds * 44100; left; ) {
        int n = left < 256 ? left : 256;
        elapsed = seconds * 44100 - left;
        en_render(frames, n, 4096);
        if (!trace && previous != en_chord_root) {
            previous = en_chord_root;
            fprintf(stderr, "%s %.2f s root %s\n", argv[1], elapsed / 44100.0, EN_NOTE_NAME[previous]);
        }
        if (fwrite(frames, sizeof(int32_t) * 2, n, stdout) != (size_t)n)
            return 1;
        left -= n;
    }
    return 0;
}
