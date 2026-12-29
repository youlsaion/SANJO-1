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
        for (unsigned i=0; i<8; ++i) {
            int x = (int)((i*97 + beat*(2+i%2)/2)%310)-35;
            int y = (piece ? 50 : 35) + (int)(i*17%27);
            for (int j=-32; j<=32; ++j) {
                int a = 6-j*j/171;
                int ridge = y+(j+8)*(j+8)/295;
                for (int k=-3;k<=3;k++)
                    if (a>k*k/2) px_blend(x+j,ridge+k,RGB(212,232,233),a-k*k/2);
            }
        }
    } else if (piece == EN_RIVER || piece == EN_MOON) {
        for (unsigned i=0; i<32; ++i) {
            int t = (beat+i*7)%24;
            int x = piece==EN_MOON ? 137+i*31%46 : 62+i*31%100;
            int y = (piece==EN_MOON ? 98 : 96) + (int)(i*13%(piece==EN_MOON ? 38 : 14));
            for (int j=0; j<4+(int)(i%7); ++j)
                px_blend(x+j+t/2,y,piece==EN_MOON ? LAMP : RGB(214,242,246),t<12?t:24-t);
        }
    } else if (piece == EN_BAMBOO) {
        for (int i=0; i<20; ++i) {
            int t=(i*5+beat)%24, sway=(t<12?t:24-t)-6;
            int dir=i%2 ? 1 : -1, x=120-dir*(66+i*37%53), y=39+i*17%78;
            for (int leaf=0;leaf<2;leaf++)
                for (int j=0;j<12;j++) {
                    int dy=j*(6+leaf*7+sway)/14;
                    px_blend(x+dir*j,y+dy,RGB(167,209,133),9);
                    if (j>2 && j<9) px_blend(x+dir*j,y+dy+1,RGB(111,171,90),8);
                }
        }
    } else if (piece == EN_PALACE) {
        for (int i=0; i<3; ++i) {
            int t=(beat+5*i)%18;
            for (int j=-6; j<=6; ++j) {
                int glow=2+(t<9?t:18-t);
                px_blend(81+i*39+j,107,LAMP,glow);
                px_blend(81+i*39+j,109,LAMP,glow/2);
                px_blend(81+i*39+j/2,95,LAMP,glow/2);
            }
        }
    } else if (piece == EN_RAIN) {
        for (unsigned i=0; i<84; ++i) {
            int x=(i*79+238-beat*2%239)%239, y=(i*37+i*i*7+beat*7)%140;
            for (int j=0;j<7 && y+j<140;j++) px_blend(x-j/3,y+j,RGB(193,221,253),6+j/2);
        }
        for (unsigned i=0;i<12;i++) {
            int t=(beat+i*7)%14;
            if (t>6) continue;
            int x=18+i*41%200, y=114+i*11%24;
            for (int j=-t;j<=t;j++) {
                int dy=(t*t-j*j)/16;
                px_blend(x+j,y+dy,RGB(172,214,245),11-t);
                px_blend(x+j,y-dy,RGB(172,214,245),11-t);
            }
        }
    } else if (piece == EN_SNOW) {
        for (unsigned i=0; i<78; ++i) {
            int x=(i*71+beat*(1+i%2))%240, y=(i*37+beat*(i%4+1))%140;
            px_blend(x,y,RGB(235,247,255),13);
            if (i%4==3) {
                px_blend(x+1,y,RGB(235,247,255),8);
                if (y<139) px_blend(x,y+1,RGB(235,247,255),7);
            }
        }
    } else if (piece == EN_SEOUL) {
        for (unsigned i=0; i<15; ++i) {
            int x=30+(i*73+beat*2)%180;
            for (int j=0;j<4;j++) px_blend(x+j,93+i%3,LAMP,12-j*2);
        }
        px_blend(126,30,RGB(255,94,70),beat%16<6 ? 15 : 3);
    }
    if (piece==EN_SEA || piece==EN_SEOUL || piece==EN_PALACE) {
        for (int i=0;i<30;i++) {
            int t=(beat+i*13)%22, y=119+i*7%20;
            int x=piece==EN_PALACE ? 69+i%3*39+i*7%14 : 9+i*37%200;
            for (int j=0;j<4+i%7;j++)
                px_blend(x+t/2+j,y,piece==EN_SEA ? RGB(205,230,241) : LAMP,t<11?t:22-t);
        }
    }
}
