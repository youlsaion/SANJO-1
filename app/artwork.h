/* SPDX-License-Identifier: MPL-2.0
 * Four 6-bit palette indices per three bytes. Draw directly in the LCD
 * canvas, with no second frame buffer in the audio pool. */
#pragma once
typedef struct {
    uint16_t rgb[64];
    uint8_t pixels[140*180];
} landscape_art_t;

static const landscape_art_t sanmun_art = {
#include "art/Sanmun.inc"
};
static const landscape_art_t river_art = {
#include "art/River.inc"
};
static const landscape_art_t snow_art = {
#include "art/Snow.inc"
};
static const landscape_art_t sea_art = {
#include "art/Sea.inc"
};
static const landscape_art_t palace_art = {
#include "art/Palace.inc"
};
static const landscape_art_t rain_art = {
#include "art/Rain.inc"
};
static const landscape_art_t moon_art = {
#include "art/Moon.inc"
};
static const landscape_art_t bamboo_art = {
#include "art/Bamboo.inc"
};
static const landscape_art_t seoul_art = {
#include "art/Seoul.inc"
};

static void paint_art(const landscape_art_t *art)
{
    uint16_t lut[64];
    for (int i=0; i<64; ++i) lut[i]=swap16(art->rgb[i]);
    for (int y=0; y<140; ++y) {
        const uint8_t *p=art->pixels + y*180;
        uint16_t *out=cv_px + y*240;
        for (int j=0; j<60; ++j, p+=3) {
            unsigned v=p[0] | (p[1]<<8) | (p[2]<<16);
            *out++=lut[v&63];
            *out++=lut[(v>>6)&63];
            *out++=lut[(v>>12)&63];
            *out++=lut[v>>18];
        }
    }
}
