/* SPDX-License-Identifier: MPL-2.0
 * Sanmun, 240 x 144. Draw directly into the existing band canvas.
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
    case SCENE_LOW: return voice ? "Ajaeng" : "Drone";
    case SCENE_AIR: return "Yeobaek";
    default: return "Breath";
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

static void sanjo_hills(void)
{
    /* Broken ridgelines, with each successive wash closer to the viewer. */
    static const uint8_t ridge[3][25] = {
        {67,60,65,56,55,60,53,56,49,41,36,45,49,57,52,55,61,53,47,56,50,43,39,33,40},
        {53,56,61,57,64,69,65,68,61,64,58,54,56,62,64,70,68,65,62,65,59,53,58,53,45},
        {59,65,68,71,74,76,77,79,82,83,85,86,87,88,85,83,81,79,76,76,72,69,63,60,56}
    };
    static const uint16_t wash[] = {RGB(90,126,136),RGB(44,83,97),RGB(12,40,55)};
    for (int y=0; y<84; ++y)
        cv_rect(0,y,240,1,mix(RGB(13,32,49),RGB(165,185,172),y*y/405));
    disc(159,37,19,RGB(255,197,113));
    cv_rect(132,41,38,1,RGB(244,199,134));
    cv_rect(153,45,41,1,RGB(219,185,143));
    for (int x=0; x<240; ++x) {
        int k=x/10, q=x%10;
        for (int r=0; r<3; ++r) {
            int y=(ridge[r][k]*(10-q)+ridge[r][k+1]*q)/10;
            y += ((x*17+x*x*3+r*7)%13)/5-1;
            if (y<84) cv_rect(x,y,1,84-y,wash[r]);
            if (r<2) {
                int fog = (r ? 74 : 62) + (x%47)/22;
                if (y<fog) cv_rect(x,fog,1,84-fog,mix(wash[r],RGB(166,192,184),3));
            }
        }
    }
    /* Curved eaves above a lantern-lit pavilion. */
    uint16_t ink=RGB(6,25,36);
    for (int x=-21; x<=21; ++x) {
        int u=x<0?-x:x;
        int y=46+(u<6?0:u<15?u-5:10-(u-15)*(u-15)/8);
        cv_rect(44+x,y,1,u<15?60-y:4,ink);
    }
    cv_rect(36,45,17,2,ink);
    cv_rect(33,59,24,2,ink);
    cv_rect(34,61,21,12,RGB(102,64,43));
    for (int i=0; i<4; ++i) {
        cv_rect(35+5*i,62,3,6,RGB(250,184,92));
        cv_rect(33+5*i,60,2,14,ink);
    }
    cv_rect(54,60,2,14,ink);
    cv_rect(29,70,31,4,ink);
    /* Pines on the near bank. */
    for (int t=0; t<8; ++t) {
        int x=190+t*7, h=9+(t*7)%13, y=76-t*2-h;
        cv_rect(x,y,1,h+2,ink);
        for (int i=0; i<3; ++i) {
            int w=2+i+(t&1);
            cv_round(x-w,y+3*i,2*w+1,4,2,ink);
        }
    }
    for (int y=84; y<109; ++y) {
        int d=y-84;
        cv_rect(0,y,240,1,mix(RGB(64,110,124),K_BG,d*2/3));
        if (d%3!=1) cv_rect(146+(d*7)%17,y,21-d/2,1,mix(K_ACC,K_BG,6+d/3));
        if (d%4==0) cv_rect(36+d%7,y,14,1,mix(K_ACC,K_BG,9+d/4));
    }
}

#include "views.h"

static void draw_landscape(uint32_t s, unsigned beat)
{
    piece_view(proj.piece,beat);
    char chord[16];
    const char *label = temple_mode() || !en_playing || en_frozen ? scene_name(s) : chord_now(chord);
    if (proj.piece && proj.piece != EN_SEOUL)
        cv_round(5,4,37+text_w(&FONT_B,"SANJO-1"),44,4,K_BG);
    sanjo_seal();
    cv_text(35,8,&FONT_B,"SANJO-1",K_TEXT);
    cv_text(35,26,&FONT_S,label,RGB(255,231,181));
    int age=(int)((s>>16)&255u);
    if (temple_mode() && en_playing && !en_frozen && age<48 && (proj.piece==0 || proj.piece==EN_SEOUL)) {
        /* Expanding elliptical ripples below the sun. */
        for (int a=age; a>=0; a-=12) {
            int r=5+a*3/2;
            uint16_t c=mix(K_ACC,RGB(39,72,85),a/3);
            for (int x=-r; x<=r; ++x) {
                int dy=(r*r-x*x)/(10*r);
                cv_rect(159+x,96+dy,1,1,c);
                cv_rect(159+x,96-dy,1,1,c);
            }
        }
    }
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
