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
        lcd_sync();
        for (uint32_t i = 0; i < 240 * 120; i++) {
            uint32_t c = title_pixels[y * 240 + i];
            cv_px[i] = swap16((((c & 0xf81fu) * level >> 5) & 0xf81fu) |
                              (((c & 0x07e0u) * level >> 5) & 0x07e0u));
        }
        lcd_blit(0, y, 240, 120, cv_px);
    }
    return 1;
}
