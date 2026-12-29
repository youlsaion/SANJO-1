/* SPDX-License-Identifier: MPL-2.0
 * Host CPU time only. Compare identical frame counts with and without
 * preset changes. Never treat this as a processor budget for the FM-1. */
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include "amb.c"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    (void)st; (void)a; (void)b;
}

enum { SWITCHES = 108 };

static void select_score(int i)
{
    int16_t p[P_NPARAMS];
    uint16_t mask;
    int id = en_slot(i % EN_NPIECES);
    en_piece(id, p, &mask);
    en_score(id);
    for (int j = 0; j < P_NPARAMS; ++j) en_set(j, p[j]);
    if (i >= EN_NPIECES)
        for (int j = P_ECHO; j <= P_SIZE; ++j) en_set(j, PARAMS[j].hi);
    en_pool(mask);
    en_seed(101);
    en_regrow();
}

int main(void)
{
    int32_t lr[512];
    clock_t cost[2] = {0};
    int max_jump = 0, resets = 0;
    en_init();
    select_score(0);
    en_play(1);
    for (int i = 0; i < SWITCHES; ++i) {
        for (int k = 0; k < 260; k++) en_render(lr, 256, 4096);
        for (int change = 0; change < 2; change++) {
            clock_t start = clock();
            if (change) {
                en_bridge();
                select_score(i + 1);
            }
            for (int k = 0; k < 80; k++) {
                int left = lr[510], right = lr[511];
                int switching = carry_air;
                en_render(lr, 256, 4096);
                for (int n = 0; n < 512; ++n)
                    assert(lr[n] > -8388608 && lr[n] < 8388607);
                if (switching) {
                    ++resets;
                    int l = lr[0] - left, r = lr[1] - right;
                    if (l < 0) l = -l;
                    if (r < 0) r = -r;
                    if (l > max_jump) max_jump = l;
                    if (r > max_jump) max_jump = r;
                }
            }
            cost[change] += clock() - start;
            assert(!fade_in && !fade_out && !carry_air && q_r == q_w);
        }
    }
    for (int i = 0; i < 2; i++)
        printf("%s %.3f%% of realtime\n", i ? "switch" : "steady",
               100.0 * cost[i] / CLOCKS_PER_SEC * 44100 / (SWITCHES * 80 * 256));
    printf("largest reset step %.6f FS\n", max_jump / 8388608.0);
    /* Regression threshold for these deterministic switches only. */
    assert(resets == SWITCHES && max_jump < 8388608 / 12);
    return 0;
}
