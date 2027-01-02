/* SPDX-License-Identifier: MPL-2.0 */
static void speaker_screen(void)
{
    static const char *const status[] = {
        "OFF", "SCANNING...", "FOUND", "NO NEW DEVICES", "CONNECTING...",
        "PAIRING...", "SETTING UP...", "STREAMING", "REFUSED", "NO SAVED DEVICE",
        "LINK FAILED", "READY"
    };
    int st = plat_bta_state(), saved = speaker_saved(), total = speaker_count(saved);
    int busy = speaker_busy(st);
    if (speaker.row >= total || busy) speaker.row = 0;
    int row = speaker.row;
    char name[17] = {0}, index[10], count[10];
    if (total) {
        if (row < saved) plat_bta_known(row, name);
        else plat_bta_found(row - saved, name);
        name[16] = 0;
        for (int i = 0; name[i]; i++)
            if ((unsigned char)name[i] < 32 || (unsigned char)name[i] > 126) name[i] = '?';
    }
    const char *state = speaker.armed ? "EDIT TO FORGET?" :
        st == PLAT_BTA_REFUSED && plat_bta_timed_out() ? "TIMED OUT" : status[st];
    const char *label = !total ? "SPEAKER" : row < saved ? "SAVED" : "NEARBY";
    const char *title = total ? (name[0] ? name : "Unnamed") :
        st == PLAT_BTA_OFF ? "K1 > ENABLE" : "Pairing mode on speaker";
    uint32_t h = hash(hash(st, total), row | (saved << 8) | (ui.dimmed << 12));
    for (const char *p = title; *p; ++p) h = hash(h, (uint8_t)*p);
    for (const char *p = state; *p; ++p) h = hash(h, (uint8_t)*p);
    sp.started = 0;
    if (ann_on() && (ann_where() || speaker.spoken != h)) {
        speaker.spoken = h;
        sp_n = 0;
        sp_cat("Bluetooth audio. "); sp_cat(state); sp_cat(". ");
        sp_cat(label); sp_cat(" "); sp_cat(title);
        ann_say(sp_buf, 0, ANN_NOW);
    }
    if (speaker.drawn == h) return;
    speaker.drawn = h;
    cv_begin(240, HDR_H, K_BG);
    cv_text(10, 6, &FONT_B, "BT AUDIO", K_TEXT);
    cv_text(230-text_w(&FONT_XS,state), 7, &FONT_XS, state, st == PLAT_BTA_STREAMING ? K_PAD : K_ACC);
    screen_blit(0, 0);
    cv_begin(240, MAIN_H, K_BG);
    cv_round(8, 2, 224, 84, 6, K_PANEL);
    text_c(120, 10, &FONT_XS, label, K_ACC);
    text_c(120, 32, text_w(&FONT_M, title) > 210 ? &FONT_S : &FONT_M, title, K_TEXT);
    if (total) {
        itoa_u(row + 1, index);
        itoa_u(total, count);
        cv_text(111-text_w(&FONT_XS,index), 62, &FONT_XS, index, K_TEXT);
        text_c(120, 62, &FONT_XS, "/", K_DIM);
        cv_text(129, 62, &FONT_XS, count, K_DIM);
    }
    text_c(120, 95, &FONT_S, speaker.armed ? "K4 left to cancel" :
           st == PLAT_BTA_STREAMING ? "Speaker active / FM-1 muted" :
           busy ? "K3 left to cancel" : "Lower MASTER before switching", K_PAD);
    text_c(120, 119, &FONT_XS, "HOME   /   RETURN", K_DIM);
    screen_blit(0, MAIN_Y);
    cv_begin(240, KNB_H, K_BG);
    const char *top[] = {st == PLAT_BTA_OFF ? "ON >" : "SCAN >", "NEXT >", "LINK >", "FORGET >"};
    const char *bottom[] = {"< OFF", "< PREV", "< STOP", "< CANCEL"};
    cv_rect(8, 0, 224, 1, K_LINE);
    for (int i = 0; i < 4; i++) {
        char k[] = "K1";
        k[1] += i;
        int x = 30 + i * 60;
        text_c(x, 6, &FONT_XS, k, K_ACC);
        int active = (i == 0 && !busy && st != PLAT_BTA_SCANNING) ||
                     (i == 1 && total > 1 && !busy) || (i == 2 && total && !busy) ||
                     (i == 3 && row < saved && total && !busy && st != PLAT_BTA_SCANNING);
        text_c(x, 24, &FONT_XS, top[i], active ? K_TEXT : K_LINE);
        int back = (i == 0 && st != PLAT_BTA_OFF) || (i == 1 && total > 1 && !busy) ||
                   (i == 2 && (busy || st == PLAT_BTA_SCANNING)) || (i == 3 && speaker.armed);
        text_c(x, 42, &FONT_XS, bottom[i], back ? K_DIM : K_LINE);
    }
    screen_blit(0, KNB_Y);
}
