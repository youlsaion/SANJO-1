/* SPDX-License-Identifier: MPL-2.0 */
/* Full-resolution RGB565 in flash. Only the regular UI canvas is used for DMA. */
static const uint16_t title_pixels[] = {
#include "title_pixels.inc"
};
_Static_assert(sizeof title_pixels == 240u * 240u * 2u, "FM-1 title dimensions");
static uint8_t title_pending;
#include "splash_side_b.h"

enum { LOGO_MS = 750, TITLE_MS = 3000 };

static uint16_t title_dim(uint32_t c, uint32_t level)
{
    return swap16((((c & 0xf81fu) * level >> 5) & 0xf81fu) |
                  (((c & 0x07e0u) * level >> 5) & 0x07e0u));
}

/* ROCK-1's 240 x 84 mark, centred across two existing DMA bands. */
static void boot_logo(uint32_t level)
{
    uint16_t palette[16];
    for (int i = 0; i < 16; ++i)
        palette[i] = title_dim(side_b_colors[i], level);
    for (int y = 0; y < 240; y += 120) {
        lcd_sync();
        for (int row = 0; row < 120; ++row) {
            int line = y + row - 78;
            uint16_t *dst = cv_px + row * 240;
            if (line < 0 || line >= 84) {
                for (int x = 0; x < 240; ++x) dst[x] = palette[0];
            } else {
                for (int x = 0; x < 120; ++x) {
                    uint8_t pair = side_b_logo[line][x];
                    dst[2*x] = palette[pair >> 4];
                    dst[2*x+1] = palette[pair & 15];
                }
            }
        }
        lcd_blit(0, y, 240, 120, cv_px);
    }
}

void app_splash(void)
{
    title_pending = 1;
    lcd_fill(0, 0, 240, 240, 0);
}

static void title_skip(void)
{
    if (ui.title_active || ui.cover) {
        ui.cover = 0;
        ui.title_active = 0;
        memset(ui.sig, 0, sizeof ui.sig);
        ui.frame = 0; /* force the landscape on the very next paint */
    }
}

static uint16_t mix(uint16_t a, uint16_t b, int t);

/* I-ON SIDE-B mark, 0..16 coverage from the supplied logo. Composite only
 * into the manual cover's lower DMA band, leaving the shared art intact. */
static void cover_logo(void)
{
    enum { W = 96, H = 31, RIGHT = 9, BOTTOM = 8 };
    static const uint8_t ink[H][W] = {
#include "cover_logo.inc"
    };
    /* Feather a shadow across the bright window reflection behind the mark. */
    enum { PAD = 7 };
    for (int y = -PAD; y < H + PAD; ++y) {
        int offset = (120 - BOTTOM - H + y) * 240 + 240 - RIGHT - W;
        int dy = y < 0 ? -y : y >= H ? y - H + 1 : 0;
        for (int x = -PAD; x < W + PAD; ++x) {
            int dx = x < 0 ? -x : x >= W ? x - W + 1 : 0;
            int shade = 12 * (PAD - dx) * (PAD - dy) / (PAD * PAD);
            uint16_t bg = mix(swap16(cv_px[offset + x]), K_BG, shade);
            int alpha = dx || dy ? 0 : ink[y][x];
            cv_px[offset + x] = swap16(mix(bg, RGB(239, 211, 157), alpha));
        }
    }
}

static int title_draw(void)
{
    if (!ui.title_active && !ui.cover)
        return 0;
    uint32_t t = plat_ms() - ui.title_start;
    if (!ui.cover && (t >= TITLE_MS || ui.msg_until)) {
        title_skip();
        return 0;
    }
    int logo = !ui.cover && t < LOGO_MS;
    uint32_t level = 32;
    if (logo) {
        if (t < 100) level = t * 32 / 100;
        else if (t > 600) level = (LOGO_MS - t) * 32 / 150;
    } else if (!ui.cover) {
        if (t < LOGO_MS + 400) level = (t - LOGO_MS) * 32 / 400;
        else if (t > TITLE_MS - 500) level = (TITLE_MS - t) * 32 / 500;
    }
    if (level == ui.title_level && logo == ui.title_logo)
        return 1;
    ui.title_logo = (uint8_t)logo;
    ui.title_level = (uint8_t)level;
    if (logo) {
        boot_logo(level);
        return 1;
    }
    for (uint32_t y = 0; y < 240; y += 120) {
        if (ui.cover) cv_begin(240,120,K_BG);
        else lcd_sync();
        for (uint32_t i = 0; i < 240 * 120; i++) {
            uint32_t c = title_pixels[y * 240 + i];
            cv_px[i] = title_dim(c, level);
        }
        if (ui.cover) {
            if (y == 120) {
                cover_logo();
                cv_text(10,97,&FONT_XS,EN_VERSION,K_BG);
                cv_text(9,96,&FONT_XS,EN_VERSION,RGB(239,211,157));
            }
            screen_blit(0, y);
        } else lcd_blit(0, y, 240, 120, cv_px);
    }
    return 1;
}
