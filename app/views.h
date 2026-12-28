/* SPDX-License-Identifier: MPL-2.0
 * Piece illustrations, drawn into the shared 240 x 140 viewport. */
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
    disc(193,24,9,RGB(255,229,177));
    disc(197,21,8,RGB(49,35,73));
    /* Namsan ridge, observation decks and red antenna beacon. */
    for (int x=0; x<240; ++x) {
        int d=x>128 ? x-128 : 128-x;
        int y=65+d/4+(x*13%5)/2;
        if (y<80) cv_rect(x,y,1,80-y,RGB(50,43,83));
    }
    cv_rect(127,26,2,41,RGB(239,216,197));
    cv_rect(128,27,1,14,NEON);
    cv_rect(126,49,4,17,RGB(145,166,202));
    cv_rect(123,41,10,11,INK_NIGHT);
    cv_rect(121,42,14,6,RGB(57,71,122));
    cv_rect(121,43,14,2,LAMP);
    cv_rect(122,47,12,1,K_BELL);
    cv_rect(124,51,8,2,NEON);
    cv_disc(128,25,1,NEON);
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
    for (int y=84;y<140;y++) cv_rect(0,y,240,1,mix(RGB(44,49,94),INK_NIGHT,(y-84)/4));
    for (int i=0; i<20; ++i) {
        uint16_t c=i%3==0 ? NEON : i%3==1 ? K_BELL : LAMP;
        for (int j=0; j<18; ++j)
            cv_rect(i*12+(j*7+i)%6,85+j*3,11-j/2,1,mix(c,INK_NIGHT,5+j/2));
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

/* Mist between three stands, with light entering from the right. */
static void bamboo_grove(void)
{
    sky_wash(RGB(35,89,87),RGB(197,222,191),140);
    for (int i=0;i<22;i++) {
        int x=(i*71)%237;
        for (int y=0;y<140;y+=4)
            cv_rect(x+(i%5-2)*y/22,y,2+i%3,4,
                    mix(RGB(47,104,99),RGB(199,222,193),4+y/13));
    }
    disc(153,52,19,RGB(255,233,168));
    for (int i=0;i<9;i++) {
        static const int stem[] = {21,65,102,181,217,3,45,201,236};
        uint16_t dark = i<5 ? RGB(36,91,76) : RGB(9,46,43);
        uint16_t rim = i<5 ? RGB(94,149,104) : RGB(51,101,65);
        int w=i<5?5:10, lean=i%2?1:-1;
        for (int y=0;y<140;y++) {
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
    /* Mossy stones part around the lit path. */
    for (int x=0;x<240;x++) {
        int d=x>133?x-133:133-x;
        cv_rect(x,141-d/7,1,1+d/7,RGB(13,56,48));
    }
    for (int i=0;i<32;i++) {
        int x=i*73%240, d=x>133?x-133:133-x;
        int y=143-d/7-i%7, r=4+i%9;
        for (int j=-r;j<=r;j++) {
            int top=y-r+j*j/r;
            cv_rect(x+j,top,1,2,RGB(79,124,76));
            if (top<138) cv_rect(x+j,top+2,1,138-top,RGB(13,56,48));
        }
    }
    for (int i=0;i<7;i++) cv_rect(122+i*17%23,118+i*3,8+i*2,1,RGB(219,229,177));
}

/* Rain uses the extra foreground
 * for broken reflections of the windows, tail light and headlight. */
static void night_bus(unsigned beat)
{
    sky_wash(INK_NIGHT,RGB(41,56,120),84);
    towers(84,32,RGB(19,29,55),RGB(171,168,235));
    cv_rect(0,84,240,56,RGB(38,39,63));
    for (int i=0;i<9;++i) cv_rect(i*31,101,19,2,K_DIM);
    cv_round(100,51,105,36,5,RGB(28,133,157));
    cv_rect(103,55,99,18,INK_NIGHT);
    for (int i=0;i<7;++i) cv_rect(106+i*14,57,11,13,i==5 ? K_DIM : LAMP);
    cv_rect(100,77,105,2,K_TEXT);
    cv_disc(118,87,6,INK_NIGHT);
    cv_disc(186,87,6,INK_NIGHT);
    cv_rect(201,80,5,3,LAMP);
    cv_rect(99,80,4,3,NEON);
    for (int y=94;y<140;y++) {
        int d=y-94;
        unsigned shift=(d*17u+beat*3u)%7;
        uint16_t road=mix(RGB(38,39,63),INK_NIGHT,d/3);
        if (y>103) cv_rect(0,y,240,1,road);
        if (d%4==1 || y==101 || y==102) continue;
        for (int i=0;i<7;i++)
            cv_rect(104+14*i+shift,y,7+(d+i)%5,1,mix(i==5?K_DIM:LAMP,road,10+d/8));
        cv_rect(93+shift,y,9+d%6,1,mix(NEON,road,5+d/5));
        cv_rect(199+shift,y,9+d%7,1,mix(LAMP,road,4+d/5));
        for (int i=0;i<5;i++)
            cv_rect(2+i*19+shift,y,3+(d+i)%7,1,mix(K_FROST,road,11+d/10));
    }
    for (unsigned i=0;i<115;i++) {
        int x=(i*79+238-beat*3%239)%239;
        int y=(i*37+i*i*7+beat*13)%140;
        int h=2+i%3;
        for (int j=0;j<2*h;j++)
            px_blend(x-j/h,y+j,RGB(193,221,253),i%3?5:9);
    }
    for (unsigned i=0;i<13;i++) {
        int x=6+i*71%228,y=107+i*19%30,w=2+(beat+i)%5;
        cv_rect(x-w,y,2*w,1,K_LINE);
        cv_rect(x-w/2,y+1,w,1,RGB(108,140,175));
    }
}

#include "collection_views.h"
#include "mountain_gate.h"

static void piece_view(int piece, unsigned beat)
{
    if (!piece) { mountain_gate(beat); return; }
    if (piece>=EN_RIVER && piece<=EN_MOON) { collection_view(piece,beat); return; }
    if (piece==EN_BAMBOO) { bamboo_grove(); return; }
    if (piece==EN_SEOUL) { seoul_night(beat); return; }
}
