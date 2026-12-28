/* SPDX-License-Identifier: MPL-2.0
 * Piece illustrations, drawn into the shared 240 x 109 viewport. */
#pragma once
#define INK_NIGHT RGB(9,18,38)
#define LAMP RGB(255,202,107)
#define NEON RGB(250,97,128)

static void sky_wash(uint16_t top, uint16_t horizon, int h)
{
    for (int y=0; y<h; ++y)
        cv_rect(0,y,240,1,mix(top,horizon,16*y*y/(h*h)));
}

static void star_field(void)
{
    for (int i=1; i<58; ++i) {
        int x=i*53%237, y=(i*17+i*i)%55;
        if (x>105 || y>44)
            cv_rect(x,y,1,1,i%4 ? K_DIM : LAMP);
    }
}

static void towers(int base, int height, uint16_t wall, uint16_t light)
{
    for (int i=0; i<25; ++i) {
        int x=i*10, h=6+(i*23+i*i)%height;
        cv_rect(x,base-h,9, h,wall);
        for (int y=base-h+2; y<base-1; y+=4)
            for (int j=0; j<3; ++j)
                if ((i*19+y*3+j*7)%11 < 4) cv_rect(x+1+j*3,y,2,1,light);
    }
}

static void seoul_night(unsigned beat)
{
    sky_wash(RGB(12,16,53),RGB(219,100,131),80);
    star_field();
    disc(187,19,9,RGB(255,229,177));
    disc(191,16,8,RGB(49,35,73));
    /* Namsan ridge, observation decks and red antenna beacon. */
    for (int x=0; x<240; ++x) {
        int d=x>128 ? x-128 : 128-x;
        int y=45+d/3+(x*13%5)/2;
        if (y<80) cv_rect(x,y,1,80-y,RGB(50,43,83));
    }
    cv_rect(127,6,2,41,RGB(239,216,197));
    cv_rect(128,7,1,14,NEON);
    cv_rect(126,29,4,17,RGB(145,166,202));
    cv_rect(123,21,10,11,INK_NIGHT);
    cv_rect(121,22,14,6,RGB(57,71,122));
    cv_rect(121,23,14,2,LAMP);
    cv_rect(122,27,12,1,K_BELL);
    cv_rect(124,31,8,2,NEON);
    cv_disc(128,5,1,NEON);
    towers(81,19,RGB(38,39,76),RGB(182,148,171));
    /* Split crown of Lotte World Tower. */
    for (int y=22; y<78; ++y) {
        int w=2+(y-22)/9;
        cv_rect(208-w,y,2*w+1,1,RGB(37,57,94));
        cv_rect(208-w,y,1,1,K_BELL);
        cv_rect(208+w,y,1,1,NEON);
        if (y%4==0) cv_rect(209,y,w-1,1,RGB(199,184,222));
        if (y<38) cv_rect(208,y,1,1,RGB(190,110,156));
    }
    towers(84,12,INK_NIGHT,LAMP);
    /* Han River, lit arches, and headlamps moving on the beat. */
    for (int i=0; i<20; ++i) {
        uint16_t c=i%3==0 ? NEON : i%3==1 ? K_BELL : LAMP;
        for (int j=0; j<9; ++j)
            cv_rect(i*12+(j*7+i)%6,85+j*3,9-j,1,mix(c,INK_NIGHT,6+j));
    }
    for (int x=0; x<240; ++x) {
        int d=x%48-24;
        cv_rect(x,71+d*d/52,1,2,RGB(253,130,91));
        if (!(x%6)) cv_rect(x,72+d*d/52,1,12-d*d/52,RGB(151,89,111));
        if (!(x%48)) cv_rect(x,83,5,9,INK_NIGHT);
    }
    cv_rect(0,82,240,3,INK_NIGHT);
    cv_rect(0,83,240,1,LAMP);
    for (unsigned i=0;i<6;++i) {
        cv_rect((beat*3+i*41)%240,80,4,1,K_TEXT);
        cv_rect(238-(int)((beat*2+i*43)%240),82,3,1,NEON);
    }
}

static void coastal_view(int tide)
{
    sky_wash(tide ? RGB(13,22,64) : RGB(10,46,68),
             tide ? RGB(122,111,179) : RGB(243,189,144),64);
    if (tide) star_field();
    disc(tide ? 125 : 178,tide ? 30 : 53,tide ? 18 : 13,tide ? K_TEXT : LAMP);
    for (int y=64; y<109; ++y)
        cv_rect(0,y,240,1,mix(tide ? RGB(68,108,163) : RGB(45,150,151),K_BG,(y-64)/3));
    for (int i=0; i<94; ++i)
        cv_rect(i*31%240,65+(i*i+7*i)%43,3+i%13,1,i%3 ? K_PAD_T : K_BELL);
    if (tide) {
        /* Blue waves crested with foam. */
        for (int r=0; r<3; ++r)
            for (int x=0; x<240; ++x) {
                int d=(x+42*r)%96-48;
                int y=59+r*16+d*d/145;
                cv_rect(x,y,1,109-y,mix(RGB(42,134,161),INK_NIGHT,4+r*5));
                cv_rect(x,y,1,2,K_DIM);
            }
    } else {
        for (int x=0;x<120;++x) cv_rect(x,62+x/4,1,47-x/4,INK_NIGHT);
        for (int y=0;y<26;++y) cv_rect(73-y/9,57+y,8+2*(y/9),1,K_TEXT);
        cv_rect(70,50,14,8,INK_NIGHT);
        cv_rect(72,51,10,4,LAMP);
        cv_rect(69,56,16,2,NEON);
        cv_rect(74,48,6,3,INK_NIGHT);
        for (int i=0;i<16;++i) cv_rect(139-i/2,61+i,i/2+1,1,K_TEXT);
        cv_rect(126,78,24,3,INK_NIGHT);
    }
}

/* Mist between three stands, with light entering from the right. */
static void bamboo_grove(void)
{
    sky_wash(RGB(35,89,87),RGB(197,222,191),109);
    for (int i=0;i<22;i++) {
        int x=(i*71)%237;
        for (int y=0;y<109;y+=4)
            cv_rect(x+(i%5-2)*y/22,y,2+i%3,y==108?1:4,
                    mix(RGB(47,104,99),RGB(199,222,193),4+y/10));
    }
    disc(153,42,17,RGB(255,233,168));
    for (int i=0;i<9;i++) {
        static const int stem[] = {21,65,102,181,217,3,45,201,236};
        uint16_t dark = i<5 ? RGB(36,91,76) : RGB(9,46,43);
        uint16_t rim = i<5 ? RGB(94,149,104) : RGB(51,101,65);
        int w=i<5?5:10, lean=i%2?1:-1;
        for (int y=0;y<109;y++) {
            int x=stem[i]+lean*y/9;
            int joint=(y+13*i)%39;
            cv_rect(x-(joint==0),y,w+2*(joint==0),1,joint==1?rim:dark);
            cv_rect(x+(x<150?w-2:1),y,1,1,rim);
            if (joint || y<6) continue;
            int side=(i+y)%2?1:-1;
            for (int j=0;j<30;j++) {
                int bx=x+w/2+side*j, by=y-j/2;
                cv_rect(bx,by,2,1,dark);
                if (j<7 || j%7) continue;
                for (int k=0;k<15;k++) {
                    int h=1+k*(14-k)/15;
                    int dy=j%2?k/2:-k;
                    cv_rect(bx+side*k,by+dy-h/2,1,h,dark);
                }
            }
        }
    }
}

#include "collection_views.h"

static void piece_view(int piece, unsigned beat)
{
    if (!piece) { sanjo_hills(); return; }
    if (piece>=EN_RIVER && piece<=EN_MOON) { collection_view(piece,beat); return; }
    if (piece==EN_BAMBOO) { bamboo_grove(); return; }
    if (piece==EN_SEOUL) { seoul_night(beat); return; }
    if (piece==5 || piece==7) { coastal_view(piece==7); return; }
    if (piece==1) { /* Departures: terminal windows and a jet climbing out. */
        sky_wash(RGB(24,32,65),RGB(250,149,95),86);
        disc(174,60,20,LAMP);
        cv_rect(0,86,240,23,INK_NIGHT);
        for (int i=0;i<20;++i) cv_rect(i*13,92,5,2,LAMP);
        for (int i=0;i<48;++i) {
            int y=44-i/3;
            cv_rect(127+i,y,1,i<44?4:2,INK_NIGHT);
            if (i<7) cv_rect(127+i,y-7+i,1,8-i,INK_NIGHT);
            if (i<21) cv_rect(134+i,56-i,4,3,INK_NIGHT);
            if (i<18) cv_rect(136+i,24+i/2,4,3,INK_NIGHT);
        }
        for (int x=17;x<240;x+=87) cv_rect(x,0,4,109,INK_NIGHT);
        cv_rect(0,81,240,4,INK_NIGHT);
    } else if (piece==2) { /* Voices: aurora over a pine forest. */
        sky_wash(INK_NIGHT,RGB(45,106,114),109);
        for (int x=0;x<240;++x) {
            int y=44+(int)(13*fm_sinf(.044f*x)+9*fm_cosf(.071f*x));
            for (int j=0;j<8;++j)
                cv_rect(x,y+3*j,1,3,mix(RGB(25,50,74),K_PAD,j*2+x%3));
        }
        star_field();
        for (int i=0;i<31;++i) {
            int h=12+(i*i+7*i)%30;
            for (int j=0;j<h;++j) cv_rect(8*i-j/3,109-h+j,1+2*(j/3),1,INK_NIGHT);
        }
    } else if (piece==3) { /* Afternoon: warm hills and a tiled wall. */
        sky_wash(RGB(65,37,55),RGB(255,183,89),95);
        disc(166,44,23,RGB(255,218,138));
        for (int x=0; x<240; ++x) {
            int y=67+(int)(11*fm_sinf(.049f*x));
            cv_rect(x,y,1,109-y,RGB(135,68,62));
            cv_rect(x,91,1,18,RGB(193,133,84));
        }
        for (int i=0;i<19;++i) {
            cv_round(i*13,83,14,10,5,INK_NIGHT);
            cv_round(i*13+3,85,8,4,2,RGB(85,61,67));
        }
        cv_rect(0,90,240,3,INK_NIGHT);
        for (int i=0;i<7;++i) cv_rect(9+i*38,93,4,16,RGB(103,54,51));
    } else if (piece==4) { /* Night Bus */
        sky_wash(INK_NIGHT,RGB(41,56,120),84);
        star_field();
        towers(84,32,RGB(19,29,55),RGB(171,168,235));
        cv_rect(0,84,240,25,RGB(38,39,63));
        for (int i=0;i<9;++i) cv_rect(i*31,101,19,2,K_DIM);
        cv_round(100,51,105,36,5,RGB(28,133,157));
        cv_rect(103,55,99,18,INK_NIGHT);
        for (int i=0;i<7;++i) cv_rect(106+i*14,57,11,13,i==5 ? K_DIM : LAMP);
        cv_rect(100,77,105,2,K_TEXT);
        cv_disc(118,87,6,INK_NIGHT);
        cv_disc(186,87,6,INK_NIGHT);
        cv_rect(201,80,5,3,LAMP);
        cv_rect(99,80,4,3,NEON);
    } else { /* Glass: paired facets in stained glass. */
        sky_wash(INK_NIGHT,RGB(69,53,103),109);
        for (int x=0;x<240;++x) {
            int d=x%48-24;
            int y=(x/48*37)%47+8+(d<0?-d:d);
            uint16_t c=x/48%2 ? K_FROST : K_PAD;
            cv_rect(x,y,1,109-y,mix(INK_NIGHT,c,d<0 ? 8 : 4));
            cv_rect(x,y,1,2,c);
            cv_rect(x,85-d,1,109-(85-d),mix(INK_NIGHT,K_FROST,d<0 ? 3 : 7));
        }
    }
}
