/* SPDX-License-Identifier: MPL-2.0
 * An isolated eight-second breath through the real pad bus. */
#include <stdio.h>
#include <stdlib.h>
#include "amb.c"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    (void)st; (void)a; (void)b;
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;
    en_init();
    apply(P_MODE, MODE_GYEMYEON);
    pool_set(EN_MODE_POOL[MODE_GYEMYEON]);
    apply(P_SIGIMSAE, atoi(argv[1]));
    apply(P_MOTION, 0);
    apply(P_ECHO, 0);
    apply(P_REVERB, 0);
    apply(P_PAD, 80);
    pad_gate = pad_gain = 1.0f;
    pad[0].note = pad[0].target = 65.0f; /* F4 above D */
    pad[0].peak = 0.9f;
    pad[0].pan = 0.0f;
    pad[0].rate = 32.0f / (8.0f * EN_SR);
    for (int left = 8 * 44100; left > 0; left -= 32) {
        int32_t frames[64];
        render_chunk(frames, 32, 2.0f);
        if (fwrite(frames, sizeof frames, 1, stdout) != 1)
            return 1;
    }
    return 0;
}
