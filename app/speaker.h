/* SPDX-License-Identifier: MPL-2.0 */
/* The platform feeds the post-master stereo stream to SBC after the USB tap.
 * Keep the transport, project and audio callback independent of this panel. */
static struct {
    int open, row, armed;
    uint32_t drawn, spoken, deadline;
} speaker;

static int speaker_saved(void)
{
    int n = 0;
    while (plat_bta_known(n, 0)) n++;
    return n;
}

static int speaker_count(int saved)
{
    int n = 0;
    if (plat_bta_state() == PLAT_BTA_OFF) return 0;
    while (plat_bta_found(n, 0)) n++;
    return saved + n;
}

static int speaker_busy(int st)
{
    return st >= PLAT_BTA_PAGING && st <= PLAT_BTA_STREAMING;
}

static void speaker_turn(int k, int delta)
{
    int st = plat_bta_state(), saved = speaker_saved(), total = speaker_count(saved);
    speaker.armed = 0;
    if (k == EN_K1) {
        if (delta < 0) {
            plat_bta_on(0);
            speaker.row = 0;
        } else if (!speaker_busy(st) && st != PLAT_BTA_SCANNING) {
            if (st == PLAT_BTA_FAILED || st == PLAT_BTA_REFUSED) {
                plat_bta_on(0);
                plat_bta_on(1); /* clear the previous paging error before inquiry */
            } else if (st == PLAT_BTA_OFF) {
                plat_ble_enable(0);  /* start Classic audio without advertising MIDI */
                plat_bta_on(1);
                if (speaker_saved()) return;
            }
            plat_bta_scan(1);
            speaker.row = 0;
        }
    } else if (k == EN_K3 && delta < 0) {
        if (st == PLAT_BTA_SCANNING) plat_bta_scan(0);
        else if (speaker_busy(st)) plat_bta_hangup();
    } else if (total && !speaker_busy(st)) {
        if (k == EN_K2 || k == EN_SELECT) {
            int r = speaker.row + delta;
            speaker.row = r < 0 ? 0 : r >= total ? total - 1 : r;
        } else if (k == EN_K3 && speaker.row < total) {
            if (st == PLAT_BTA_SCANNING) plat_bta_scan(0);
            if (speaker.row < saved) (void)plat_bta_reconnect(speaker.row);
            else plat_bta_pick(speaker.row - saved);
            speaker.row = 0;
        } else if (k == EN_K4 && delta > 0 && speaker.row < saved && st != PLAT_BTA_SCANNING) {
            speaker.armed = 1;
            speaker.deadline = plat_ms() + 5000u;
        }
    }
}

static int speaker_input(uint32_t btn, uint32_t ch, uint32_t keys)
{
    uint32_t press = btn & ch;
    int toggle = (btn & (1u << B_GLO)) && (press & (1u << B_PLAY));
    if (!speaker.open && !toggle) return 0;
    ui.btn_used |= btn | ch;
    ui.keys = keys;
    ui.help = 0;
    if (ch || keys) ui.act_t = plat_ms();
    if ((int32_t)(plat_ms() - speaker.deadline) >= 0) speaker.armed = 0;
    if (toggle || (press & (1u << B_HOME))) {
        speaker.open = !speaker.open;
        speaker.armed = 0;
        speaker.drawn = speaker.spoken = 0;
        ui.msg_until = ui.touch_until = 0;
        ui.frame = 0;
        memset(ui.sig, 0, sizeof ui.sig);
    } else if ((press & (1u << B_EDIT)) && speaker.armed) {
        if (speaker.row < speaker_saved() && !speaker_busy(plat_bta_state()))
            plat_bta_forget(speaker.row);
        speaker.row = speaker.armed = 0;
    } else if (press & (1u << B_PLAY)) {
        speaker.armed = 0;
        button(B_PLAY);
    }
    for (int i = 0; i < NE; i++) {
        int d = plat_enc(i);
        if (d && speaker.open) {
            ui.act_t = ui.turn_t = plat_ms();
            speaker_turn(i, d);
        }
    }
    return 1;
}
