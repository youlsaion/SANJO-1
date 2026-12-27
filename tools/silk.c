/* SPDX-License-Identifier: MPL-2.0
 * Fixed dry articulation study, recorded before echo and reverb. */
#include <stdio.h>
#include <string.h>
#include "amb.c"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    (void)st; (void)a; (void)b;
}

int main(void)
{
    static const int note[] = {60, 53, 57, 62, 65, 60, 50, 55};
    static const int ms[] = {200, 1050, 2600, 3200, 4650, 5450, 6900, 8000};
    en_init();
    en_seed(101);
    apply(P_MODE, MODE_GYEMYEON);
    pool_set(EN_MODE_POOL[MODE_GYEMYEON]);
    apply(P_SIGIMSAE, 65);
    apply(P_BTONE, 55);
    apply(P_BELLS, 50);
    temple_reset();
    int next = 0;
    for (int t = 0; t < 12 * 44100; ) {
        if (next < 8 && t == ms[next] * 441 / 10) {
            gayageum_pick(note[next], next % 2 ? 0.66f : 0.98f);
            next++;
        }
        int end = next < 8 ? ms[next] * 441 / 10 : 12 * 44100;
        int n = end - t < BLK ? end - t : BLK;
        memset(mixl, 0, sizeof mixl);
        memset(mixr, 0, sizeof mixr);
        memset(rsend, 0, sizeof rsend);
        memset(esend, 0, sizeof esend);
        render_temple(n);
        if (fwrite(mixr, sizeof(float), n, stdout) != (size_t)n) return 1;
        t += n;
    }
    return 0;
}
