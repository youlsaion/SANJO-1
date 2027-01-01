/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "amb.c"

void en_midi_out(uint32_t st, uint32_t a, uint32_t b)
{
    if ((st & 0xf0) == 0x90) assert(a < 128 && b < 128);
}

int main(void)
{
    int16_t p[P_NPARAMS];
    uint16_t mask;
    int32_t lr[512];
    en_init();
    for (int index=0; index<EN_NPIECES; ++index) {
        int id = en_slot(index), last=-1, intros=0, curves=0;
        en_piece(id,p,&mask);
        int last_form=-1, last_curve=-1, forms=0;
        for (unsigned s=1; s<=128; ++s) {
            en_score(id);
            en_seed(s * 217u);
            for (int j=0; j<P_NPARAMS; ++j) en_set(j,p[j]);
            en_set(P_MODE, MODE_PYEONGJO + (int)(s%4));
            en_set(P_ROOT, (int)(s%12));
            en_set(P_EVOLVE, s & 1 ? 100 : 60);
            en_pool(s%3 ? mask : 0x43);
            en_regrow();
            en_play(1);
            drain();
            assert(take.active && take.intro != last);
            assert(take.arrangement != last_form && take.curve != last_curve);
            last_form = take.arrangement;
            last_curve = take.curve;
            forms |= 1 << last_form;
            last = take.intro;
            intros |= 1 << last;
            curves |= 1 << take.curve;
            unsigned sections=0;
            for (int i=0; i<2048; ++i) {
                /* Advance the musical clock through five sections without
                 * rendering 96 hours. Include edits and the cycle boundary. */
                if (i < 1800 && !(i % 360))
                    take.frames = (uint32_t)(30 + 60*(i/360))*44100u;
                if (i == 280) pool_set(0x801u | 4u);
                if (i == 440) temple_next();
                if (i == 1800) take.frames = 300u * 44100u;
                temple_tick();
                assert(take.section >= 0 && take.section < 5);
                sections |= 1u << take.section;
                if (id == EN_RIVER && temple.pos)
                    assert(temple.river_row >= 0 && temple.river_row < 12 &&
                           temple.river_row != temple.river_prev && temple.pos < 8);
                assert(temple.wait >= 0 && temple.wait < 160);
                assert(temple.pos >= 0 && temple.pos <= 13);
                assert(temple.row >= 0 && temple.row < 4);
                assert(temple.response >= 0 && temple.response <= 4);
                assert(isfinite(take.hand) && take.arc >= -18 && take.arc <= 18);
                if (!(i%64)) {
                    en_render(lr,256,4096);
                    for (int k=0;k<512;++k) assert(lr[k] > -8388608 && lr[k] < 8388608);
                }
            }
            assert(temple.phrase && take.frames < 300u * 44100u);
            assert(sections == 31);
            for (int cycle=0; cycle<12; ++cycle) {
                int a = take.arrangement, b = take.previous;
                take.frames = 300u * 44100u;
                take_shape();
                assert(take.arrangement != a && take.arrangement != b);
                unsigned seen = 0;
                for (int i=0; i<5; ++i) {
                    take.frames = (30u + 60u*i) * 44100u;
                    take_phrase(100000u + 5u*cycle + i);
                    seen |= 1u << take.section;
                }
                assert(seen == 31);
            }
        }
        assert(intros == 15 && curves == 15 && forms == 63);
        en_set(P_EVOLVE,0);
        en_regrow();
        drain();
        assert(!take.active && !take.intro && !take.space && take.hand==1);
    }
    puts("9 pieces x 128 seeds x 2048 ticks: modes, pools, phrase edits, intro history and form wrap OK");
    return 0;
}
