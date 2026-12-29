/* SPDX-License-Identifier: MPL-2.0
 * Indexed scenery shares the same LCD band with the performance overlay. */
#pragma once
#define LAMP RGB(255,202,107)

static void piece_view(int piece, unsigned beat)
{
    static const landscape_art_t *const images[EN_NPIECES] = {
        &sanmun_art, &river_art, &snow_art, &sea_art, &palace_art,
        &rain_art, &moon_art, &bamboo_art, &seoul_art
    };
    paint_art(images[en_index(piece)]);
    /* Gentle motion in the foreground only. Keep the skyline readable. */
    if (!piece || piece == EN_SEA) {
        /* Drifting, feathered banks of mist. */
        for (unsigned i=0; i<6; ++i) {
            int x = (int)((i*97 + beat/(1+i%2))%292)-26;
            int y = (piece ? 60 : 35) + (int)(i*17%27);
            for (int j=-24; j<=24; ++j) {
                int a = 3-j*j/200;
                px_blend(x+j,y,RGB(212,232,233),a);
                px_blend(x+j,y+1,RGB(212,232,233),1);
            }
        }
    } else if (piece == EN_RIVER || piece == EN_MOON) {
        for (unsigned i=0; i<18; ++i) {
            int t = (beat+i*7)%24;
            int x = piece==EN_MOON ? 149+i*31%62 : 74+i*31%82;
            int y = (piece==EN_MOON ? 92 : 100) + (int)(i*13%17);
            for (int j=0; j<4; ++j)
                px_blend(x+j+t/4,y,RGB(214,242,246),(t<12?t:24-t)/2);
        }
    } else if (piece == EN_BAMBOO) {
        for (unsigned i=0; i<13; ++i) {
            int t=(i*5+beat)%16;
            for (int j=0; j<6; ++j)
                px_blend(12+i*37%210+j,40+i*17%65+j/2+j*(t<8?t:16-t)/15,RGB(160,198,134),6);
        }
    } else if (piece == EN_PALACE) {
        for (int i=0; i<3; ++i) {
            int t=(beat+5*i)%18;
            for (int j=-6; j<=6; ++j)
                px_blend(85+i*35+j,107,LAMP,1+(t<9?t:18-t)/3);
        }
    } else if (piece == EN_RAIN) {
        for (unsigned i=0; i<57; ++i) {
            int x=(i*79+238-beat*3%239)%239, y=(i*37+i*i*7+beat*13)%140;
            for (int j=0;j<5;j++) px_blend(x-j/3,y+j,RGB(193,221,253),5);
        }
    } else if (piece == EN_SNOW) {
        for (unsigned i=0; i<45; ++i)
            px_blend((i*71+beat)%240,(i*37+beat*(i%3+1))%140,RGB(235,247,255),9);
    } else if (piece == EN_SEOUL) {
        for (unsigned i=0; i<24; ++i) {
            int x=(i*73+beat*3)%234, y=105+i*13%35;
            for (unsigned j=0; j<2+i%4; ++j) px_blend(x+j,y,LAMP,4);
        }
    }
}
