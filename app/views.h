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
    if (piece == EN_RAIN) {
        for (unsigned i=0; i<57; ++i) {
            int x=(i*79+238-beat*3%239)%239, y=(i*37+i*i*7+beat*13)%140;
            for (int j=0;j<5;j++) px_blend(x-j/3,y+j,RGB(193,221,253),5);
        }
    } else if (piece == EN_SNOW) {
        for (unsigned i=0; i<45; ++i)
            px_blend((i*71+beat)%240,(i*37+beat*(i%3+1))%140,RGB(235,247,255),9);
    } else if (piece == EN_SEA || piece == EN_SEOUL) {
        for (unsigned i=0; i<24; ++i) {
            int x=(i*73+beat*3)%234, y=105+i*13%35;
            for (unsigned j=0; j<2+i%4; ++j) px_blend(x+j,y,LAMP,4);
        }
    }
}
