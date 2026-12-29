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
    if (ui.transition) {
        /* Blend directly from the previous indexed image into the same canvas. */
        unsigned elapsed=plat_ms()-ui.transition_ms;
        if (elapsed < 1280) {
            unsigned t=elapsed/80;
            const landscape_art_t *old=images[en_index(ui.from_piece)];
            const uint8_t *p=old->pixels;
            uint16_t *out=cv_px;
            for (int i=0;i<240*140/4;i++,p+=3) {
                unsigned v=p[0] | (p[1]<<8) | (p[2]<<16);
                for (int j=0;j<4;j++,v>>=6,out++)
                    *out=swap16(mix(old->rgb[v&63],swap16(*out),(int)t));
            }
            if (t<8) return;
        }
    }
    /* Gentle motion in the foreground only. Keep the skyline readable. */
    if (!piece || piece == EN_SEA) {
        /* Drifting, feathered banks of mist. */
        for (unsigned i=0; i<6; ++i) {
            int x = (int)((i*97 + beat/(2+i%2))%292)-26;
            int y = (piece ? 60 : 35) + (int)(i*17%27);
            for (int j=-24; j<=24; ++j) {
                int a = 4-j*j/145;
                int ridge = y+(j+8)*(j+8)/295;
                for (int k=-2;k<=2;k++)
                    if (a>k*k/2) px_blend(x+j,ridge+k,RGB(212,232,233),a-k*k/2);
            }
        }
    } else if (piece == EN_RIVER || piece == EN_MOON) {
        for (unsigned i=0; i<18; ++i) {
            int t = (beat+i*7)%24;
            int x = piece==EN_MOON ? 144+i*31%62 : 62+i*31%100;
            int y = (piece==EN_MOON ? 93 : 98) + (int)(i*13%17);
            for (int j=0; j<3+(int)(i%6); ++j)
                px_blend(x+j+t/3,y,RGB(214,242,246),(t<12?t:24-t)*3/4);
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
            for (int j=-6; j<=6; ++j) {
                int glow=1+(t<9?t:18-t)/2;
                px_blend(81+i*39+j,107,LAMP,glow);
                px_blend(81+i*39+j,109,LAMP,glow/2);
                px_blend(81+i*39+j/2,95,LAMP,glow/2);
            }
        }
    } else if (piece == EN_RAIN) {
        for (unsigned i=0; i<57; ++i) {
            int x=(i*79+238-beat*2%239)%239, y=(i*37+i*i*7+beat*7)%140;
            for (int j=0;j<5;j++) px_blend(x-j/3,y+j,RGB(193,221,253),7);
        }
        for (unsigned i=0;i<9;i++) {
            int t=(beat+i*7)%14;
            if (t>6) continue;
            int x=18+i*41%200, y=114+i*11%24;
            for (int j=-t;j<=t;j++) {
                int dy=(t*t-j*j)/16;
                px_blend(x+j,y+dy,RGB(172,214,245),7-t);
                px_blend(x+j,y-dy,RGB(172,214,245),7-t);
            }
        }
    } else if (piece == EN_SNOW) {
        for (unsigned i=0; i<45; ++i)
            px_blend((i*71+beat)%240,(i*37+beat*(i%3+1))%140,RGB(235,247,255),9);
    } else if (piece == EN_SEOUL) {
        for (unsigned i=0; i<24; ++i) {
            int x=(i*73+beat*2)%234, y=96+i*13%30;
            for (unsigned j=0; j<2+i%4; ++j) px_blend(x+j,y,LAMP,4);
        }
    }
}
