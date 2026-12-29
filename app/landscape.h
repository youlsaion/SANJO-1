/* SPDX-License-Identifier: MPL-2.0
 * Legacy views and the nine full-height landscapes. Draw directly into the existing band canvas.
 * Coordinates are local to the middle band. No retained image buffer. */
#pragma once

static const char *scene_name(uint32_t s)
{
    unsigned voice = s >> 24;
    if (!en_playing) return "Resting";
    if (en_frozen) return "Frozen";
    switch (s & 255u) {
    case SCENE_STRIKE: return voice == 2 ? "Pyeongyeong" : voice ? "Pyeonjong" : "Jing";
    case SCENE_WIND: return voice ? "Piri" : "Daegeum";
    case SCENE_PLUCK: return voice ? "Geomungo" : "Gayageum";
    case SCENE_LOW: return voice == LOW_SAENG ? "Saenghwang" : voice ? "Ajaeng" : "Neoul";
    case SCENE_CHIME: return "Punggyeong";
    case SCENE_AIR: return "Yeobaek";
    default: return "Soom";
    }
}

/* A small two-character seal, san / jo. */
static void sanjo_seal(void)
{
    static const uint8_t rows[] = {0x12,0x12,0x2b,0x46,0x02,0x40,0x7e,
                                   0,0x3e,0x08,0x14,0x22,0x08,0x08,0x7f};
    cv_round(9,8,19,35,2,RGB(184,65,45));
    for (int y=0; y<15; ++y)
        for (int x=0; x<7; ++x)
            if (rows[y] & (64 >> x)) cv_rect(12+2*x,11+2*y,2,2,K_TEXT);
}

#include "artwork.h"
#include "views.h"

#include "performance.h"

static void draw_landscape(uint32_t s, unsigned beat)
{
    piece_view(proj.piece,beat);
    char chord[16];
    const char *label = temple_mode() || !en_playing || en_frozen ? scene_name(s) : chord_now(chord);
    cv_round(5,4,37+text_w(&FONT_B,"SANJO-1"),44,4,K_BG);
    sanjo_seal();
    cv_text(35,8,&FONT_B,"SANJO-1",K_TEXT);
    cv_text(35,26,&FONT_S,label,RGB(255,231,181));
    /* Four independent tape phases, grouped into three sets of four.
     * The marks are positions, not a promise that a note will fire. */
    for (int i=0; i<4; ++i) {
        int p=12*en_loop_pos[i]/EN_LOOP_LEN[i];
        for (int j=0; j<12; ++j) {
            int x=9+j*7+(j/4)*3, y=114+i*7;
            cv_rect(x,y,6,5,j==p ? (en_playing ? K_ACC : K_DIM) : K_LINE);
        }
    }
    int pitch=(int)((s>>8)&255u);
    int active=en_playing && !en_frozen && pitch;
    uint32_t mask=pool_abs();
    int root=proj.par[P_ROOT];
    int count=pool_count(mask);
    if (count<=7) {
        int i=0;
        for (int j=0; j<12; ++j) {
            int pc=(root+j)%12;
            if (!(mask & (1u<<pc))) continue;
            int x=107+(2*i+1)*64/count;
            int hit=active && pc==pitch%12;
            text_c(x,118,&FONT_S,EN_NOTE_NAME[pc],hit ? K_ACC : K_TEXT);
            if (hit || !i) cv_rect(x-5,135,11,2,hit ? K_ACC : K_PAD);
            ++i;
        }
    } else {
        for (int j=0; j<12; ++j) {
            int pc=(root+j)%12;
            text_c(117+21*(j%6),110+15*(j/6),&FONT_XS,EN_NOTE_NAME[pc],
                   active && pc==pitch%12 ? K_ACC : mask & (1u<<pc) ? K_TEXT : K_LINE);
        }
    }
}
