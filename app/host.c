/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Charles Vestal */
/* AMB-1 in fm1-base's host simulator (host/plat_host.c, which includes app.c and so this): AMB-1's checks for
 * "expect", its command, a reboot and the screen reader's dump.
 *
 * AMB-1's checks: playing frozen view piece pool dirty sixteenths ext pad_level bass_level chordroot chordN loopnotes
 * parN battery (fm1-base's own: store_writes clocks_out midi_out peak_db_max peak_db_min). Its commands: storev3 N
 * (the project as AMB-1 0.9 before the layer pages wrote it, format 3, the playing piece's Pad at N); battery N (the
 * battery read as N, plat.h's plat_battery: -1..4; "battery off" the simulator's own, full). */

static int remembered_piece;
int app_expect(const char *what, int *got)
{
    int g;
#ifdef SANJO_SPEAKER
    if (!strcmp(what, "speaker")) g = speaker.open;
    else if (!strcmp(what, "streaming")) g = plat_bta_streams();
    else if (!strcmp(what, "saved_speakers")) g = speaker_saved();
    else if (!strcmp(what, "speaker_off")) g = plat_bta_state() == PLAT_BTA_OFF;
    else
#endif
    if (!strcmp(what, "panel_visible")) g = (lit_btn | dim_btn) == ((1u << NB) - 1u);
    else if (!strcmp(what, "oct_leds")) g = ((lit_btn >> B_OCTDN) & 1u) | (((lit_btn >> B_OCTUP) & 1u) << 1);
    else if (!strcmp(what, "lights")) g = proj.leds;
    else if (!strcmp(what, "bright_keys")) g = lit_keys;
    else if (!strcmp(what, "soft_keys")) g = dim_keys | mid_keys;
    else if (!strcmp(what, "title"))
        g = ui.title_active;
    else if (!strcmp(what, "cover"))
        g = ui.cover;
    else if (!strcmp(what, "brightness"))
        g = ui.title_level;
    else if (!strcmp(what, "playing"))
        g = en_playing;
    else if (!strcmp(what, "usb_id"))
        g = (int)plat_usb_session();
    else if (!strcmp(what, "tour"))
        g = ui.tour;
    else if (!strcmp(what, "auto_turns"))
        g = (int)diag_turns;
    else if (!strcmp(what, "tour_total"))
        g = (int)diag_tour_ms;
    else if (!strcmp(what, "tour_hint"))
        g = ui.tour_hint && plat_ms() < ui.msg_until;
    else if (!strcmp(what, "same_piece"))
        g = remembered_piece == proj.piece;
    else if (!strcmp(what, "order"))
        g = proj.order;
    else if (!strcmp(what, "sleep"))
        g = ui.sleep;
    else if (!strcmp(what, "dimmed"))
        g = ui.dimmed;
    else if (!strcmp(what, "tour_ms"))
        g = (int)ui.tour_ms;
    else if (!strcmp(what, "frozen"))
        g = en_frozen;
    else if (!strcmp(what, "view"))
        g = ui.view;
    else if (!strcmp(what, "piece"))
        g = proj.piece;
    else if (!strcmp(what, "pool"))               /* the scale, relative to the root (hex ok) */
        g = proj.pool;
    else if (!strcmp(what, "battery"))
        g = batt();
    else if (!strcmp(what, "dirty"))
        g = ui.dirty;
    else if (!strcmp(what, "sixteenths"))
        g = (int)en_bars;
    else if (!strcmp(what, "ext"))
        g = en_ext;
    else if (!strcmp(what, "pad_level"))
        g = (int)(en_pad_level * 100.0f);
    else if (!strcmp(what, "bass_level"))
        g = (int)(en_bass_level * 100.0f);
    else if (!strcmp(what, "chordroot"))
        g = en_chord_root;
    else if (!strncmp(what, "chord", 5))          /* chordN: pad voice N's note */
        g = en_chord[atoi(what + 5) & 3];
    else if (!strcmp(what, "loopnotes")) {        /* the notes in all the loops */
        int l, i;
        g = 0;
        for (l = 0; l < EN_NLOOP; l++)
            for (i = 0; i < EN_LOOP_MAX; i++)
                g += en_loop_note[l][i] >= 0;
    } else if (!strncmp(what, "par", 3))          /* parN: parameter N (amb.h P_*) */
        g = proj.par[atoi(what + 3)];
    else
        return 0;
    *got = g;
    return 1;
}

int app_host_cmd(const char *cmd, const char *a, const char *b, const char *c, const char *d)
{
    (void)b, (void)c, (void)d;
    if (!strcmp(cmd, "store_old_river")) {
        project_defaults();
        proj.rsv[0] = proj.rsv[1] = 1;
        proj.slot[EN_PALACE].par[P_PAD] = 26;
        proj.slot[EN_MOON].par[P_PAD] = 24;
        proj.slot[EN_SEOUL].par[P_PAD] = 51;
        if (!strcmp(a, "edited")) proj.slot[EN_SEOUL].par[P_YEOBAEK] = 44;
        if (!strcmp(a, "early")) proj.slot[EN_MOON].par[P_PAD] = 0;
        slot_t *river = &proj.slot[EN_RIVER];
        river->par[P_BELLS] = 19;
        if (!strcmp(a, "edited")) river->par[P_YEOBAEK] = 44;
        if (!strcmp(a, "early")) {
            proj.rsv[1] = 0;
            river->par[P_TEMPO] = 84;
        }
        if (strcmp(a, "slot")) project_piece(1);
        return plat_store_save(OBJ_PROJ, &proj, sizeof proj) == 0;
    }
    if (!strcmp(cmd, "store_legacy_modes")) {
        /* Simulate the pre-1.0.1 encoder range, including a hand-edited slot. */
        proj.par[P_MODE] = MODE_DORIAN;
        proj.pool = EN_MODE_POOL[MODE_DORIAN];
        proj.slot[EN_RIVER].par[P_MODE] = MODE_DORIAN;
        proj.slot[EN_RIVER].pool = EN_MODE_POOL[MODE_DORIAN] | 0x10;
        proj.slot[EN_SEA].par[P_MODE] = MODE_PENT_MIN;
        proj.slot[EN_SEA].pool = EN_MODE_POOL[MODE_PENT_MIN];
        return project_save() == 0;
    }
    if (!strcmp(cmd, "remember_piece")) {
        remembered_piece = proj.piece;
        return 1;
    }
    if (!strcmp(cmd, "tour_end") && ui.tour) {
        ui.tour_ms = TOUR_FORCE_MS - 1;
        return 1;
    }
    if (!strcmp(cmd, "shuffle_check")) {
        /* Exercise the real selector from every starting point. */
        int saved = proj.piece;
        for (int start = 0; start < EN_NPIECES; start++) {
            proj.piece = en_slot(start);
            ui.visited = 0;
            unsigned mask = 0;
            for (int i = 0; i < EN_NPIECES * 100; ++i) {
                int here = en_index(proj.piece);
                if (i % EN_NPIECES == 0) mask = 0;
                if (mask & (1u << here)) return 0;
                mask |= 1u << here;
                int next = here + tour_direction();
                if (next == here || next < 0 || next >= EN_NPIECES) return 0;
                proj.piece = en_slot(next);
            }
        }
        proj.piece = saved;
        ui.visited = 0;
        return 1;
    }
    if (!strcmp(cmd, "battery")) {               /* battery N: plat_battery as N (-1..4), "battery off" its own */
        batt_host = (int8_t)(strcmp(a, "off") ? atoi(a) : -2);
        return 1;
    }
    if (!strcmp(cmd, "panic")) {
        app_panic();
        return 1;
    }
    if (!strcmp(cmd, "store0823")) {
        /* Format 11 from a5b245c, with independent widths and reserved bytes. */
        struct slot0823 { int16_t par[39]; uint16_t pool; };
        struct {
            uint32_t magic, format;
            int16_t par[39];
            uint16_t pool;
            uint8_t leds, piece, reserved[2];
            struct slot0823 slot[16];
            uint8_t tail[16];
        } old = {0};
        if (P_NPARAMS != 39 || NPIECES != 16) return 0;
        old.magic = 0x314A4E53u;
        old.format = 11;
        old.leds = 1;
        for (int i = 0; i < 16; ++i) {
            en_piece(i, old.slot[i].par, &old.slot[i].pool);
            old.slot[i].par[29] = (int16_t)(32 + i);
            old.slot[i].par[37] = 0;
        }
        old.piece = 8;
        memcpy(old.par, old.slot[8].par, sizeof old.par);
        old.pool = old.slot[8].pool;
        old.par[16] = -7;
        old.par[17] = 0;
        plat_store_save(OBJ_PROJ, &old, sizeof old);
        return 1;
    }
    if (!strcmp(cmd, "store_colour")) {
        keep();
        project_t old = proj;
        old.par[P_PADTONE] = 0;
        old.slot[en_slot(1)].par[P_PADTONE] = 1;
        plat_store_save(OBJ_PROJ, &old, sizeof old);
        return 1;
    }
    if (!strcmp(cmd, "store_removed")) {
        keep();
        project_t old = proj;
        old.piece = 4; /* Night Bus selected on format 11 */
        old.par[P_TEMPO] = 96;
        plat_store_save(OBJ_PROJ, &old, sizeof old);
        return 1;
    }
    if (!strcmp(cmd, "storev10")) {
        project_v10_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 10u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece == EN_BAMBOO ? 8 : proj.piece == EN_SEOUL ? 9 : proj.piece;
        memcpy(o.slot, proj.slot, 8 * sizeof(slot_t));
        o.slot[8] = proj.slot[EN_BAMBOO];
        o.slot[9] = proj.slot[EN_SEOUL];
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev9seoul")) {
        project_v9_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 9u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = 8;
        memcpy(o.slot, proj.slot, 8 * sizeof(slot_t));
        o.slot[8] = proj.slot[EN_SEOUL];
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev8")) {
        project_v8_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 8u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (int i = 0; i < OLD_PIECES; i++) {
            memcpy(o.slot[i].par, proj.slot[i].par, sizeof o.slot[i].par);
            o.slot[i].pool = proj.slot[i].pool;
        }
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev7")) {
        project_v7_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 7u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (int i = 0; i < OLD_PIECES; i++) {
            memcpy(o.slot[i].par, proj.slot[i].par, sizeof o.slot[i].par);
            o.slot[i].pool = proj.slot[i].pool;
        }
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev6")) {
        project_v6_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 6u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (int i = 0; i < OLD_PIECES; i++) {
            memcpy(o.slot[i].par, proj.slot[i].par, sizeof o.slot[i].par);
            o.slot[i].pool = proj.slot[i].pool;
        }
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev5")) {
        project_v5_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 5u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (int i = 0; i < OLD_PIECES; i++) {
            memcpy(o.slot[i].par, proj.slot[i].par, sizeof o.slot[i].par);
            o.slot[i].pool = proj.slot[i].pool;
        }
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev4")) {
        project_v4_t o = {0};
        keep();
        o.magic = PROJ_MAGIC;
        o.format = 4u;
        memcpy(o.par, proj.par, sizeof o.par);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (int i = 0; i < OLD_PIECES; i++) {
            memcpy(o.slot[i].par, proj.slot[i].par, sizeof o.slot[i].par);
            o.slot[i].pool = proj.slot[i].pool;
        }
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "storev3")) {
        static project_v3_t o;
        int i, k;
        memset(&o, 0, sizeof o);
        o.magic = PROJ_MAGIC;
        o.format = 3u;
        for (k = 0; k < V3_NPARAMS; k++)
            o.par[k] = proj.par[k];
        o.par[P_PAD] = (int16_t)atoi(a);
        o.pool = proj.pool;
        o.leds = proj.leds;
        o.piece = proj.piece;
        for (i = 0; i < OLD_PIECES; i++) {
            for (k = 0; k < V3_NPARAMS; k++)
                o.slot[i].par[k] = proj.slot[i].par[k];
            o.slot[i].pool = proj.slot[i].pool;
        }
        o.slot[proj.piece].par[P_PAD] = o.par[P_PAD];
        plat_store_save(OBJ_PROJ, &o, sizeof o);
        return 1;
    }
    return 0;
}

void app_host_reboot(void) { memset(&proj, 0, sizeof proj); }

void app_speak_dump(void) { speak_dump(); }

#ifdef PLAT_WEB
/* The compact Pages interface runs the same engine, project and UI as
 * the full panel. Expose only its six controls, never raw memory writes. */
#pragma push_macro("__attribute__")
#undef __attribute__
#define SITE_API __attribute__((used, visibility("default")))
static const int site_knobs[] = {P_SIGIMSAE, P_YEOBAEK, P_BARAM, P_EAVES, P_STREAM, P_LEAVES};
SITE_API int sanjo_read(unsigned field)
{
    if (field < 6) return knob_get(site_knobs[field]);
    if (field == 6) return en_index(proj.piece);
    if (field == 7) return ui.tour;
    if (field == 8) return ui.take_number;
    return -1;
}
SITE_API void sanjo_control(unsigned field, int value)
{
    title_skip();
    if (field < 6) knob_set(site_knobs[field], value);
    if (field == 6 && value >= 0 && value < EN_NPIECES && value != en_index(proj.piece))
        step_piece(value - en_index(proj.piece), 0);
}
#undef SITE_API
#pragma pop_macro("__attribute__")
#endif
