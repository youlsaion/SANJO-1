/* SPDX-License-Identifier: MPL-2.0 */
/* Full-resolution RGB565 in flash. Only the regular UI canvas is used for DMA. */
static const uint16_t title_pixels[] = {
#include "title_pixels.inc"
};
_Static_assert(sizeof title_pixels == 240u * 240u * 2u, "FM-1 title dimensions");
static uint8_t title_pending;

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
    if (!ui.cover && (t >= 3000 || ui.msg_until)) {
        title_skip();
        return 0;
    }
    uint32_t level = ui.cover ? 32 : (t < 500 ? t : t > 2500 ? 3000 - t : 500) * 32 / 500;
    if (level == ui.title_level)
        return 1;
    ui.title_level = (uint8_t)level;
    for (uint32_t y = 0; y < 240; y += 120) {
        if (ui.cover) cv_begin(240,120,K_BG);
        else lcd_sync();
        for (uint32_t i = 0; i < 240 * 120; i++) {
            uint32_t c = title_pixels[y * 240 + i];
            cv_px[i] = swap16((((c & 0xf81fu) * level >> 5) & 0xf81fu) |
                              (((c & 0x07e0u) * level >> 5) & 0x07e0u));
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
