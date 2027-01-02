/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Charles Vestal */
/* SANJO-1 panel. Included after gfx.c and project.c.
 * SELECT changes page, HOME + SELECT sets tempo. In Sanmun,
 * a second ENV or LFO press opens Akdae or Nature respectively.
 * Hold SEL for the shortcut card. PLAY acts on press. */
#include "fastmath.h"

/* Keep page IDs stable for saved host scenarios. SELECT follows PAGE_ORDER. */
enum { V_GARDEN, V_PAD, V_BELLS, V_BASS, V_PULSE, V_SPACE, V_SETUP, V_NATURE, V_TIMBRE, NVIEWS };
static const char *const VIEW_NAME[NVIEWS] = {"Garden", "Pad", "Bells", "Bass", "Pulse", "Space", "Setup", "Nature", "Akdae"};
static const uint8_t VIEW_BTN[NVIEWS] = {B_HOME, B_ENV, B_ARP, B_LFO, B_SEQ, B_FX, B_GLO, B_GLO, B_GLO};
static const uint8_t PAGE_ORDER[NVIEWS] = {V_GARDEN,V_TIMBRE,V_NATURE,V_PAD,V_BELLS,V_BASS,V_PULSE,V_SPACE,V_SETUP};
#define TOUR_MIN_MS 300000u
#define TOUR_FORCE_MS 594000u
#define TOUR_HINT "OCT- PREV OCT+ NEXT"
enum { TOUR_ORDER, TOUR_SHUFFLE, TOUR_SINGLE };
static const char *const order_name[] = {"ORDER","SHUFFLE","SINGLE"};
/* the four knobs of each page: a parameter, or one of these; and what the knob is called there */
enum { K_LEDS = 100, K_CPU, K_NONE };
static const uint8_t VIEW_KNOB[NVIEWS][4] = {
    {P_TEMPO, P_EVOLVE, P_MOTION, P_DRIFT},
    {P_PAD, P_SWELL, P_BRIGHT, K_NONE},
    {P_BELLS, P_DENSITY, P_BTONE, P_BOCT},
    {P_BASS, P_BASSOCT, P_GLIDE, P_FIFTH},
    {P_PULSE, P_HITS, P_SWING, P_HATS},
    {P_ECHO, P_ETIME, P_REVERB, P_SIZE},
    {P_ROOT, P_TUNE, P_MIDI, K_LEDS},
    {P_EAVES, P_STREAM, P_LEAVES, P_BARAM},
    {P_WIND, P_PLUCK, P_BOW, P_CHIME},
};
static const char *const KNOB_LABEL[NVIEWS][4] = {
    {"Tempo", "Evolve", "Motion", "Drift"},
    {"Level", "Swell", "Bright", ""},
    {"Level", "Density", "Tone", "Octave"},
    {"Level", "Octave", "Glide", "Fifth"},
    {"Level", "Hits", "Swing", "Hats"},
    {"Echo", "Echo time", "Reverb", "Size"},
    {"Root", "Tune", "MIDI out", "Lights"},
    {"Punggyeong", "Stream", "Leaves", "Baram"},
    {"Soom", "Jul", "Mit-eum", "Dudeurim"},
};

/* Night ink, celadon, paper and brass, in RGB565. */
#define K_BG RGB(9,22,32)
#define K_PANEL RGB(35,57,69)
#define K_LINE RGB(48,73,86)
#define K_DIM RGB(166,194,201)
#define K_TEXT RGB(249,242,218)
#define K_ACC RGB(255,191,99)
#define K_BELL RGB(98,200,214)
#define K_BELL_T RGB(36,78,92)
#define K_PAD RGB(109,217,186)
#define K_PAD_T RGB(40,83,79)
#define K_PULSE RGB(255,166,114)
#define K_PULSE_T RGB(91,62,55)
#define K_BASS RGB(228,190,107)
#define K_BASS_T RGB(92,78,58)
#define K_FROST RGB(140,210,255)
#define K_FROST_T RGB(53,91,117)

static struct {
    uint8_t view;
    uint8_t rings;
    uint32_t btn, keys, btn_used;
    uint32_t oct_flash, oct_ms, tails, last_key[NKEYS];
    uint32_t enc_t[NE];
    uint8_t enc_run[NE];               /* detents in the current quick run, per knob (accel) */
    uint32_t down_t[NB];               /* when each button went down */
    uint32_t turn_t;                   /* the last knob turn */
    uint8_t help;                      /* a button's card is up: the button + 1 */
    uint8_t reset_done;                /* SAVE held: the piece went back to its recipe this hold */
    uint8_t dirty;                     /* the project changed since the last save */
    uint32_t act_t, saved_t;
    char msg[2][24];
    uint32_t title_start;
    uint8_t title_active, title_level, title_logo, cover;
    uint32_t msg_until;
    uint8_t tour_hint;
    uint8_t note_hint, mode_hint;       /* one-based indices for localized messages */
    int8_t touched;                    /* the knob turned last (0..3), shown bright for a moment */
    uint32_t touch_until;
    uint32_t frame;
    uint32_t tour_ms, tour_tick;
    uint8_t tour;
    uint16_t visited;
    uint32_t shuffle_rng, idle_since;
    uint32_t take_rng;
    uint8_t dimmed, low_warned, sleep;
    uint16_t take_number;
    uint32_t attack, hit_ms, voice, chime_serial, chime_ms;
    uint32_t transition_ms, motion_ms, motion_tick;
    uint8_t from_piece, transition, chime_live;
    uint8_t full;
    uint32_t sig[3];                   /* what each band shows: redrawn when it changes */
} ui;

/* the screen reader (announce.c; speak() below): a message went to it this frame, so speak() leaves what it
 * changed be; and the transport as last said (PLAY says its own: the engine takes it a block later) */
static uint8_t sp_said;
static struct {
    uint8_t playing;
    uint32_t play_t;                   /* when PLAY (or the start) set it: the engine catches up within ms */
} sp_tp;
static void sp_piece(void);
static void msg_text(const char *a, const char *b, char *t)   /* the message as a reader gets it: "a b" */
{
    uint32_t i, k = 0;
    for (i = 0; i < 23u && a && a[i]; i++)
        t[k++] = a[i];
    if (b && b[0])
        t[k++] = ' ';
    for (i = 0; i < 23u && b && b[i]; i++)
        t[k++] = b[i];
    while (k && t[k - 1] == '.')               /* "UPDATE MODE IN 3..": the dots are for the eye */
        k--;
    t[k] = 0;
}
/* a message for a moment in the header; flags: how a screen reader gets it (0: the caller tells it) */
static void say_as(const char *a, const char *b, uint32_t flags)
{
    uint32_t i;
    char t[48];
    for (i = 0; i < 23u && a && a[i]; i++)
        ui.msg[0][i] = a[i];
    ui.msg[0][i] = 0;
    for (i = 0; i < 23u && b && b[i]; i++)
        ui.msg[1][i] = b[i];
    ui.msg[1][i] = 0;
    ui.tour_hint = 0;
    ui.note_hint = ui.mode_hint = 0;
    ui.msg_until = plat_ms() + 1300u;
    if (flags && ann_on()) {
        msg_text(a, b, t);
        ann_say(t, 0, flags);
        sp_said = 1;
    }
}
static void say(const char *a, const char *b) { say_as(a, b, ANN_NOW); }
/* something did not happen: a screen reader says it whole (what follows does not cut it off) */
static void warn(const char *a, const char *b) { say_as(a, b, ANN_NOW | ANN_KEEP); }
void ui_say(const char *a, const char *b) { say(a, b); }

static void itoa_u(uint32_t v, char *b)
{
    char t[12];
    int n = 0;
    do {
        t[n++] = (char)('0' + v % 10u);
        v /= 10u;
    } while (v);
    while (n)
        *b++ = t[--n];
    *b = 0;
}

static void mark_dirty(void) { ui.dirty = 1; }
int ui_dirty(void) { return ui.dirty != 0; }

static int pool_count(uint32_t p)
{
    int n = 0, i;
    for (i = 0; i < 12; i++)
        n += (int)(p >> i & 1u);
    return n;
}
static uint32_t pool_abs(void)                 /* the pool as absolute pitch classes */
{
    uint32_t p = proj.pool, r = (uint32_t)proj.par[P_ROOT];
    return ((p << r) | (p >> (12u - r))) & 0xFFFu;
}
static int sanjo_mode(void) { return proj.par[P_MODE] >= MODE_PYEONGJO; }
static int temple_mode(void) { return sanjo_mode() && proj.par[P_PADTONE] == 2; }
static const char *view_name(int view)
{
    if (temple_mode()) {
        if (view == V_PAD) return proj.par[P_WIND] ? "Piri" : "Daegeum";
        if (view == V_BELLS) return proj.par[P_PLUCK] ? "Geomungo" : "Gayageum";
        if (view == V_PULSE) return proj.par[P_CHIME] == 2 ? "Pyeongyeong" : proj.par[P_CHIME] ? "Pyeonjong" : "Jing";
        if (view == V_BASS && proj.par[P_BOW] == LOW_SAENG) return "Saenghwang";
        if (view == V_BASS) return proj.par[P_BOW] ? "Ajaeng" : "Neoul";
    }
    return VIEW_NAME[view];
}
static int view_knob(int view, int i)
{
    if (temple_mode()) {
        static const uint8_t home[] = {P_SIGIMSAE, P_YEOBAEK, P_JANGDAN, P_REVERB};
        if (view == V_GARDEN) return home[i];
        if (view == V_BASS && i == 3) return K_NONE;
        if (view == V_PULSE && i == 1) return P_MOTION;
    }
    return view == V_GARDEN && !i && sanjo_mode() ? P_SIGIMSAE : VIEW_KNOB[view][i];
}
static const char *view_label(int view, int i)
{
    if (temple_mode() && view == V_GARDEN) {
        static const char *const home[] = {"Sigimsae", "Yeobaek", "Jangdan", "Ullim"};
        return home[i];
    }
    if (temple_mode() && view == V_PULSE) {
        static const char *const labels[] = {"Level", "Motion", "Swing", "Shine"};
        return labels[i];
    }
    return view_knob(view, i) == P_SIGIMSAE ? "Sigimsae" : KNOB_LABEL[view][i];
}
static const char *mode_name(void)
{
    return proj.pool == EN_MODE_POOL[proj.par[P_MODE]] ? EN_MODE_NAME[proj.par[P_MODE]] : "Custom";
}

/* ------------------------------------------------------------ values --- */
static int knob_get(int k)
{
    if (k < P_NPARAMS)
        return proj.par[k];
    if (k == K_LEDS)
        return proj.leds;
    if (k == K_CPU)
        return (int)plat_cpu_pct();
    return 0;
}
static void knob_range(int k, int *lo, int *hi)
{
    if (k < P_NPARAMS) {
        *lo = en_param_info(k)->lo;
        *hi = en_param_info(k)->hi;
    } else {
        *lo = 0;
        *hi = k == K_LEDS ? 3 : k == K_CPU ? 100 : 0;
    }
}
static const char *knob_name(int k)
{
    if (k < P_NPARAMS)
        return en_param_info(k)->name;
    return k == K_LEDS ? "Lights" : k == K_CPU ? "CPU" : "";
}
static void knob_text(int k, char *b)
{
    int v = knob_get(k);
    if (k < P_NPARAMS) {
        en_param_text(k, v, b);
    } else if (k == K_LEDS) {
        const char *n = v == 3 ? "Both" : v == 2 ? "Scale" : v ? "Live" : "Off";
        while ((*b++ = *n++))
            ;
    } else if (k == K_CPU) {
        itoa_u((uint32_t)v, b);
        while (*b)
            b++;
        *b++ = '%';
        *b = 0;
    } else {
        b[0] = 0;
    }
}

static void knob_set(int k, int v)
{
    int lo, hi;
    if (k == K_CPU || k == K_NONE)
        return;
    knob_range(k, &lo, &hi);
    v = v < lo ? lo : v > hi ? hi : v;
    if (v == knob_get(k))
        return;
    if (k < P_NPARAMS) {
        proj.par[k] = (int16_t)v;
        en_set(k, v);
    } else if (k == K_LEDS) {
        proj.leds = (uint8_t)v;
    }
    mark_dirty();
}

/* knob acceleration by speed (X0X's): a few clicks are one step each however quick, so small
 * corrections stay exact; a longer quick turn speeds up to 8 a detent, so half a turn sweeps 0-100.
 * Small ranges never accelerate. */

static int32_t accel(int role, int32_t s, int range)
{
    uint32_t now = plat_ms(), dt = now - ui.enc_t[role], a = (uint32_t)(s < 0 ? -s : s), m;
    ui.enc_t[role] = now;
    if (!a)
        return s;
    if (a > 1)
        dt /= a;                                      /* per detent */
    ui.enc_run[role] = (uint8_t)(dt < 60u ? (ui.enc_run[role] + a > 255u ? 255u : ui.enc_run[role] + a) : a);
#ifdef PLAT_HOST
    if (plat_host_exact) return s;
#endif
    if (range <= 24 || ui.enc_run[role] < 4u)
        return s;
    m = dt < 12u ? 8u : dt < 25u ? 5u : dt < 45u ? 3u : 1u;
    if (range < 100 && m > 3u)
        m = 3u;
    return s * (int32_t)m;
}

static void turn(int role, int k, int32_t e)
{
    int lo, hi;
    if (!e || k == K_NONE || k == K_CPU)
        return;
    knob_range(k, &lo, &hi);
    knob_set(k, knob_get(k) + accel(role, e, hi - lo));
}

/* ------------------------------------------------------------- the pool --- */
static void toggle_note(int pc)                 /* a key: its note in or out of the scale */
{
    int rel = (pc - proj.par[P_ROOT] + 12) % 12;
    uint32_t p = proj.pool ^ (1u << rel);
    if (rel == 0) {
        warn("THE ROOT STAYS", "(SETUP)");
        return;
    }
    if (pool_count(p) < 3) {
        warn("3 NOTES", "AT LEAST");
        return;
    }
    proj.pool = (uint16_t)p;
    en_pool(p);
    say(p >> rel & 1u ? "ADDED" : "REMOVED", EN_NOTE_NAME[pc]);
    ui.note_hint = (uint8_t)(pc+1);
    mark_dirty();
}

static void step_mode(int step)
{
    int m = proj.par[P_MODE] + step;
    if (m > MODE_YUKJA) m = MODE_PYEONGJO;
    if (m < MODE_PYEONGJO) m = MODE_YUKJA;
    proj.par[P_MODE] = (int16_t)m;
    proj.pool = EN_MODE_POOL[m];
    en_set(P_MODE, m);
    en_pool(proj.pool);
    say("MODE", EN_MODE_NAME[m]);
    ui.mode_hint = (uint8_t)(m-MODE_PYEONGJO+1);
    mark_dirty();
}

/* Include the current piece. The last one in a completed cycle can
 * appear anywhere except first in the next cycle. */
static int tour_direction(void)
{
    int current = en_index(proj.piece);
    if (proj.order == TOUR_SINGLE) return 0;
    if (proj.order != TOUR_SHUFFLE) return 1;
    unsigned all = (1u << EN_NPIECES) - 1;
    ui.visited |= 1u << current;
    if (ui.visited == all) ui.visited = 0;
    unsigned choices = all & ~ui.visited & ~(1u << current);
    int count = 0;
    for (int i = 0; i < EN_NPIECES; i++) count += (choices >> i) & 1u;
    ui.shuffle_rng = 1664525u * ui.shuffle_rng + 1013904223u;
    unsigned pick = (ui.shuffle_rng >> 8) % (unsigned)count;
    for (int i = 0; i < EN_NPIECES; i++)
        if ((choices & (1u << i)) && !pick--) return i - current;
    return 1;
}

/* Independent streams: new takes never change the remaining shuffle order.
 * Mix the timer's upper bits too, even on a regularly clocked MIDI start. */
static uint32_t performance_seed(void)
{
    uint32_t x = (ui.take_rng += 0x9e3779b9u) ^ plat_ticks24() ^ plat_ms();
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}

static void step_piece(int direction, int automatic)
{
    ui.tails = 0;
    ui.oct_flash = 1u << (direction > 0 ? B_OCTUP : B_OCTDN);
    ui.oct_ms = plat_ms();
    if (automatic) ++diag_turns;
    if (!automatic) ui.visited = 0;
    ui.rings = 0;
    if (automatic) en_tour_bridge();
    else en_bridge();
    if (ui.tour) en_tour(TOUR_CANCEL);
    ui.tour_ms = 0;
    ui.tour_tick = plat_ms();
    ui.touch_until = 0;
    /* If the user scrolls again early, keep the dominant source image. */
    uint32_t now = plat_ms();
    if (!ui.transition || now-ui.transition_ms >= 640) ui.from_piece = proj.piece;
    ui.transition_ms = now;
    ui.transition = 1;
    ui.chime_live = 0;
    ui.chime_serial = en_chime_hit;
    project_piece(en_index(proj.piece) + direction);
    if (ui.from_piece == proj.piece) ui.transition = 0;
    project_apply();
    en_seed(performance_seed());
    en_regrow();
    if (temple_mode() && (!proj.piece || proj.piece>=EN_RIVER))
        ui.msg_until=0;  /* The artwork already identifies the piece in both languages. */
    else say_as("PIECE", piece_name(proj.piece), 0);
    sp_piece();                                  /* a screen reader: the piece with its key and tempo */
    if (!automatic) mark_dirty();
}

/* Count only running transport time, including when MIDI controls playback.
 * Unsigned subtraction also works across the platform clock's wrap. */
static void tour_update(void)
{
    uint32_t now = plat_ms(), dt = now - ui.tour_tick;
    ui.tour_tick = now;
    if (!ui.tour || !en_playing || en_frozen) return;
    diag_tour_ms += dt;
    uint32_t before = ui.tour_ms;
    ui.tour_ms += dt;
    if (before < TOUR_MIN_MS && ui.tour_ms >= TOUR_MIN_MS) en_tour(TOUR_ARM);
    if (before < TOUR_FORCE_MS && ui.tour_ms >= TOUR_FORCE_MS) en_tour(TOUR_FORCE);
    if (ui.tour_ms >= TOUR_MIN_MS && en_tour_done)
        step_piece(tour_direction(), 1);
}

/* ------------------------------------------------------------ buttons --- */
static void set_view(int v)
{
    ui.view = (uint8_t)v;
    ui.touched = -1;
}

static void button(int b)
{
    int v;
    if (b == B_GLO) {
        set_view(ui.view == V_TIMBRE ? V_NATURE : ui.view == V_NATURE ? V_SETUP : V_TIMBRE);
        return;
    }
    for (v = 0; v < NVIEWS; v++)                 /* a page's button: its page */
        if (VIEW_BTN[v] == b) {
            if (temple_mode() && ui.view == v && v == V_BASS) v = V_NATURE;
            else if (temple_mode() && ui.view == v && v == V_PAD) v = V_TIMBRE;
            set_view(v);
            return;
        }
    switch (b) {
    case B_SEL:
        if (!temple_mode()) {
            ui.rings = !ui.rings;
            say(ui.rings ? "LOOPS" : "SCENE", 0);
        }
        break;
    case B_EDIT:
        en_next();
        say(sanjo_mode() ? "NEXT PHRASE" : "NEXT CHORD", en_playing ? "ON THE BAR" : 0);
        break;
    case B_PLAY:
        sp_tp.playing = !en_playing;
        sp_tp.play_t = plat_ms();
        if (en_playing) {
            en_play(0);
            say("RESTING", 0);
        } else {
            en_seed(performance_seed());
            en_play(1);
            say("GROWING", 0);
        }
        break;
    case B_REC:
        say("FREEZE", en_frozen ? "OFF" : "ON");
        en_freeze(!en_frozen);                   /* the engine takes it at its next block */
        break;
    case B_OCTDN: case B_OCTUP:
        step_piece(b == B_OCTUP ? 1 : -1, 0);
        break;
    case B_SAVE:
        if (project_save() == 0) {
            ui.dirty = 0;
            say("SAVED", 0);
        } else {
            warn("NOT SAVED", "FLASH ERROR");
        }
        break;
    default: break;
    }
}

/* MIDI in (USB and the TRS jack): channel 1 notes add or remove their note from the scale; clock and
 * start / stop drive the grid */
static void midi_in(void)
{
    uint32_t pkt;
    while (plat_midi_in(&pkt, 0)) {
        uint32_t st = (pkt >> 8) & 0xFFu, n = (pkt >> 16) & 0x7Fu, v = pkt >> 24;
        if (st == 0xF8u || st == 0xFAu || st == 0xFBu || st == 0xFCu)
            en_clock(st == 0xF8u ? EN_CLK_TICK : st == 0xFAu ? EN_CLK_START : st == 0xFBu ? EN_CLK_CONTINUE : EN_CLK_STOP);
        else if (st == 0x90u && v)
            toggle_note((int)(n % 12u));
    }
}

/* HELP CARDS (X0X's): hold one button alone for HELP_HOLD and a card says what it does. A key, a
 * turn or another button puts it away; letting go after its card does nothing else. PLAY acts on
 * its press. A single held OCT key steps once instead of showing a card. */
#define HELP_HOLD 900u
#define RESET_HOLD 1500u
static void help_tick(uint32_t btn, uint32_t keys)
{
    uint32_t now = plat_ms();
    int i;
    if (ui.help) {
        uint32_t m = 1u << (ui.help - 1);
        if (btn != m || keys || (int32_t)(ui.turn_t - ui.down_t[ui.help - 1]) > 0)
            ui.help = 0;
        return;
    }
    if (!btn || (btn & (btn - 1u)) || keys)
        return;
    for (i = 0; i < NB; i++)
        if (btn == 1u << i && i != B_PLAY && !(ui.btn_used & btn) && now - ui.down_t[i] >= HELP_HOLD &&
            (int32_t)(ui.turn_t - ui.down_t[i]) <= 0) {
            ui.btn_used |= btn;                  /* its release now does nothing */
            if (i == B_OCTDN || i == B_OCTUP)
                button(i);                       /* one step, no repeat */
            else
                ui.help = (uint8_t)(i + 1);
        }
}

/* Reduce the RGB565 image only. The LCD interface exposes no panel
 * backlight control. Each dirty band is repainted before transmission. */
static void screen_blit(uint32_t x, uint32_t y)
{
    if (ui.dimmed)
        for (uint32_t i = 0; i < cv_w * cv_h; i++)
            cv_px[i] = swap16((swap16(cv_px[i]) & 0xf7deu) >> 1);
    cv_blit(x, y);
}

#include "title.h"
#if FM1B_BT_AUDIO && !defined(PLAT_WEB)
#define SANJO_SPEAKER 1
#include "speaker.h"
#endif

static void input(void)
{
    uint32_t btn = plat_buttons(), keys = plat_keys(), ch, i;
    int32_t e;
    if (btn || keys)
        title_skip();
    ch = btn ^ ui.btn;
    ui.btn = btn;
#ifdef SANJO_SPEAKER
    if (speaker_input(btn, ch, keys)) {
        midi_in();
        return;
    }
#endif
    for (i = 0; i < NB; i++) {
        uint32_t m = 1u << i;
        if (!(ch & m))
            continue;
        if (btn & m) {
            ui.btn_used &= ~m;
            ui.down_t[i] = plat_ms();
            if (i == B_SAVE)
                ui.reset_done = 0;
            if ((btn & (1u << B_SEL)) && i == B_EDIT && temple_mode()) {
                ui.btn_used |= m | (1u << B_SEL);
                ui.help = 0;
                if (ui.tour) en_tour(TOUR_CANCEL);
                ui.tour_ms = 0;
                ui.tour_tick = plat_ms();
                if (en_frozen) en_freeze(0);
                en_bridge();
                ++ui.take_number;
                en_seed(performance_seed());
                en_regrow();
                if (!en_playing) {
                    sp_tp.playing = 1;
                    sp_tp.play_t = plat_ms();
                    en_play(1);
                }
                char id[8] = "#";
                itoa_u(ui.take_number, id+1);
                say("NEW TAKE", id);
            } else if ((btn & (1u << B_SEL)) && i == B_PLAY) {
                ui.btn_used |= m | (1u << B_SEL);
                ui.help = 0;
                ui.tour ^= 1;
                ui.visited = 0;
                ui.shuffle_rng = performance_seed();
                en_tour(TOUR_CANCEL);
                ui.tour_ms = 0;
                ui.tour_tick = plat_ms();
                if (ui.tour && !en_playing) {
                    sp_tp.playing = 1;
                    sp_tp.play_t = plat_ms();
                    en_seed(performance_seed());
                    en_play(1);
                }
                if (ui.tour) {
                    say(proj.order == TOUR_SHUFFLE ? "TOUR SHUFFLE" :
                        proj.order == TOUR_SINGLE ? "TOUR SINGLE" : "TOUR ON", TOUR_HINT);
                    ui.tour_hint = 1;
                    ui.msg_until = plat_ms() + 2000u;
                } else say("TOUR", "OFF");
            } else if (i == B_PLAY)            /* transport on the press */
                button((int)i);
        } else if (!(ui.btn_used & m) && i != B_PLAY) {
            button((int)i);
        }
    }
    /* Both OCT keys together belong to the platform's update shortcut. */
    const uint32_t oct = (1u << B_OCTDN) | (1u << B_OCTUP);
    if ((btn & oct) == oct) ui.btn_used |= oct;
    ch = keys ^ ui.keys;
    ui.keys = keys;
    if (btn == (1u << B_SEL) && (ch & keys)) {
        ui.btn_used |= btn;
        ui.help = 0;
        for (i = 0; i < NKEYS; i++)
            if ((ch & keys) >> i & 1u)
                toggle_note((int)((5u + i) % 12u));  /* key 0 is F3 */
    }
    if (btn || keys || ch)
        ui.act_t = plat_ms();
    midi_in();
    if ((e = plat_enc(EN_SELECT)) != 0) {        /* SELECT: the pages; with HOME held, the tempo */
        if (ui.cover) {
            if (e < 0) title_skip();            /* SETUP stays underneath the cover */
        } else if (btn >> B_HOME & 1u) {
            turn(EN_SELECT, P_TEMPO, e);
            ui.btn_used |= 1u << B_HOME;
            if (ui.view == V_GARDEN && !sanjo_mode()) {
                ui.touched = 0;
                ui.touch_until = plat_ms() + 1200u;
            } else {
                char t[8];
                itoa_u((uint32_t)proj.par[P_TEMPO], t);
                say("TEMPO", t);
            }
        } else {
            title_skip();
            for (int j=0;j<NVIEWS;j++) if (PAGE_ORDER[j]==ui.view) {
                int next=j+(e>0?1:-1);
                if (next>=0 && next<NVIEWS) set_view(PAGE_ORDER[next]);
                else if (next==NVIEWS && !btn && !keys) {
                    ui.cover=1;
                    ui.title_level=0;
                    ui.msg_until=ui.touch_until=0;
                }
                break;
            }
        }
        ui.turn_t = plat_ms();
    }
    if ((e = plat_enc(EN_ALGO)) != 0) {
        title_skip();
        step_mode(e > 0 ? 1 : -1);
        ui.turn_t = plat_ms();
    }
    if ((e = plat_enc(EN_PRESET)) != 0) {
        title_skip();
        step_piece(e > 0 ? 1 : -1, 0);
        ui.turn_t = plat_ms();
    }
    if ((btn >> B_SAVE & 1u) && !ui.reset_done && plat_ms() - ui.down_t[B_SAVE] > RESET_HOLD) {
        ui.reset_done = 1;                     /* held: the piece back to its recipe (not saved) */
        ui.btn_used |= 1u << B_SAVE;
        ui.help = 0;
        project_piece_reset();
        project_apply();
        en_regrow();
        say("RESET", piece_name(proj.piece));
        mark_dirty();
    }
    for (i = 0; i < 4; i++)
        if ((e = plat_enc(EN_K1 + (int)i)) != 0) {
            if (ui.cover) {
                ui.turn_t = plat_ms();
                continue;                     /* wake without blind edits */
            }
            title_skip();
            if (i == 3 && (btn & (1u << B_SEL))) {
                static const uint8_t minutes[] = {0,15,30,60,90,120};
                static const char *const labels[] = {"OFF","15 MIN","30 MIN","60 MIN","90 MIN","120 MIN"};
                int v = ui.sleep + e;
                ui.sleep = (uint8_t)(v < 0 ? 0 : v > 5 ? 5 : v);
                ui.btn_used |= 1u << B_SEL;
                ui.help = 0;
                en_sleep(minutes[ui.sleep]);
                say("SLEEP", labels[ui.sleep]);
                ui.act_t = ui.turn_t = plat_ms();
                continue;
            }
            if (i == 1 && (btn & (1u << B_SEL)) && temple_mode()) {
                char value[8];
                ui.btn_used |= 1u << B_SEL;
                ui.help = 0;
                turn(EN_K1 + 1, P_EVOLVE, e);
                itoa_u(proj.par[P_EVOLVE], value);
                say("EVOLVE", value);
                ui.act_t = ui.turn_t = plat_ms();
                continue;
            }
            if ((i == 0 || i == 2) && (btn & (1u << B_SEL))) {
                ui.btn_used |= 1u << B_SEL;
                ui.help = 0;
                uint8_t *setting = i ? &proj.dim : &proj.order;
                int v = *setting + e;
                if (v < 0) v = 0;
                if (v > (i ? 1 : 2)) v = i ? 1 : 2;
                if (v != *setting) {
                    *setting = (uint8_t)v;
                    if (!i) ui.visited = 0;
                    mark_dirty();
                }
                if (i) say("DIM AFTER 5 MIN", v ? "ON" : "OFF");
                else say("TOUR MODE", order_name[v]);
                ui.act_t = ui.turn_t = plat_ms();
                continue;
            }
            int k = view_knob(ui.view, i);
            if (k == K_NONE) continue;
            turn(EN_K1 + (int)i, k, e);
            ui.touched = (int8_t)i;
            ui.touch_until = plat_ms() + 1200u;
            ui.act_t = ui.turn_t = plat_ms();
        }
    help_tick(btn, keys);
}

/* ------------------------------------------------------------- screen --- */
/* three bands: the header (28 px), the garden (144), the knobs (68) */
#define HDR_H 28
#define MAIN_Y 28
#define MAIN_H 144
#define KNB_Y 172
#define KNB_H 68

static uint32_t hash(uint32_t h, uint32_t v) { return (h ^ v) * 16777619u; }

/* a rectangle with rounded corners (radius r, up to 6) */
static void cv_round(int32_t x, int32_t y, int32_t w, int32_t h, int32_t r, uint16_t c)
{
    static const uint8_t IN[7][6] = {{0}, {1}, {1, 0}, {2, 1, 0}, {2, 1, 0, 0}, {3, 2, 1, 0, 0}, {4, 2, 1, 1, 0, 0}};
    int32_t j;
    if (r > 6)
        r = 6;
    if (r > h / 2)
        r = h / 2;
    cv_rect(x, y + r, w, h - 2 * r, c);
    for (j = 0; j < r; j++) {
        int32_t d = IN[r][j];
        cv_rect(x + d, y + j, w - 2 * d, 1, c);
        cv_rect(x + d, y + h - 1 - j, w - 2 * d, 1, c);
    }
}

/* a filled circle of radius r (0..6) centred on (cx, cy): HW[r][d] is the half width d rows from the middle */
static void cv_disc(int32_t cx, int32_t cy, int32_t r, uint16_t c)
{
    static const uint8_t HW[7][7] = {{0}, {1, 0}, {2, 1, 0}, {3, 2, 2, 0}, {4, 4, 3, 2, 0}, {5, 5, 4, 4, 3, 0},
                                     {6, 6, 5, 5, 4, 3, 0}};
    int32_t j;
    if (r <= 0) {
        cv_rect(cx, cy, 1, 1, c);
        return;
    }
    if (r > 6)
        r = 6;
    for (j = -r + 1; j < r; j++) {
        int32_t w = HW[r][j < 0 ? -j : j];
        cv_rect(cx - w, cy + j, 2 * w + 1, 1, c);
    }
}

static void text_c(int32_t cx, int32_t y, const felucca_font_t *f, const char *s, uint16_t c)
{
    cv_text(cx - text_w(f, s) / 2, y, f, s, c);
}

/* anti-aliased drawing (X0X's): a pixel blended over the canvas, a disc, and a knob's ring */
static void px_blend(int32_t x, int32_t y, uint16_t c, uint32_t a)
{
    uint16_t *q;
    uint32_t bg;
    y += cv_oy;
    if ((uint32_t)x >= cv_w || y < cv_y0 || y >= cv_y1 || !a)
        return;
    q = &cv_px[(uint32_t)y * cv_w + (uint32_t)x];
    if (a >= 16u) {
        *q = swap16(c);
        return;
    }
    bg = swap16(*q);
    *q = swap16((uint32_t)(((((c >> 11) * a + (bg >> 11) * (16u - a)) >> 4) << 11) |
                           (((((c >> 5) & 63u) * a + ((bg >> 5) & 63u) * (16u - a)) >> 4) << 5) |
                           (((c & 31u) * a + (bg & 31u) * (16u - a)) >> 4)));
}

static void disc(float cx, float cy, float r, uint16_t c)
{
    int32_t x0 = (int32_t)fm_floorf(cx - r - 1.0f), x1 = (int32_t)(cx + r + 1.0f);
    int32_t y0 = (int32_t)fm_floorf(cy - r - 1.0f), y1 = (int32_t)(cy + r + 1.0f), x, y;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++) {
            float dx = (float)x + 0.5f - cx, dy = (float)y + 0.5f - cy, d = fm_sqrtf(dx * dx + dy * dy);
            px_blend(x, y, c, (uint32_t)(fm_clampf(r - d + 0.5f, 0.0f, 1.0f) * 16.0f + 0.5f));
        }
}

/* atan2 in turns, 0..1 from +x going clockwise on screen (y down) */
static float turns(float y, float x)
{
    float ax = fm_fabsf(x), ay = fm_fabsf(y), a = ax < ay ? ax / (ay + 1e-9f) : ay / (ax + 1e-9f), s = a * a, r;
    r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;   /* atan on [0, 1] */
    if (ay > ax)
        r = 1.57079637f - r;
    if (x < 0.0f)
        r = FM_PI - r;
    if (y < 0.0f)
        r = FM_TWO_PI - r;
    return r * (1.0f / FM_TWO_PI);
}

/* a knob: a 270-degree track from 7:30 to 4:30, anti-aliased, round ends; the value filled from
 * the start (or from the top, for a centred value) and a round handle */
static void arc(int32_t cx, int32_t cy, int32_t r, float v, uint16_t track, uint16_t fill, uint16_t bg, int bipolar)
{
    const float th = 3.4f, a0 = 0.375f, sweep = 0.75f;
    float ro = (float)r, ri = ro - th, rm = ro - th * 0.5f, fx = (float)cx + 0.5f, fy = (float)cy + 0.5f, lo, hi;
    int32_t x, y;
    v = fm_clampf(v, 0.0f, 1.0f);
    lo = bipolar ? (v < 0.5f ? v : 0.5f) : 0.0f;
    hi = bipolar ? (v < 0.5f ? 0.5f : v) : v;
    for (y = -r - 1; y <= r + 1; y++)
        for (x = -r - 1; x <= r + 1; x++) {
            float dx = (float)x, dy = (float)y, d = fm_sqrtf(dx * dx + dy * dy), t, a;
            a = fm_clampf(ro + 0.5f - d, 0.0f, 1.0f) * fm_clampf(d - ri + 0.5f, 0.0f, 1.0f);
            if (a <= 0.0f)
                continue;
            t = turns(dy, dx) - a0;
            if (t < 0.0f)
                t += 1.0f;
            t /= sweep;
            if (t > 1.0f)
                continue;
            px_blend(cx + x, cy + y, (t >= lo && t <= hi) ? fill : track, (uint32_t)(a * 16.0f + 0.5f));
        }
    {
        float e0 = a0 * FM_TWO_PI, e1 = (a0 + sweep) * FM_TWO_PI, ev = (a0 + sweep * v) * FM_TWO_PI;
        float el = (a0 + sweep * lo) * FM_TWO_PI;
        disc(fx + fm_cosf(e0) * rm - 0.5f, fy + fm_sinf(e0) * rm - 0.5f, th * 0.5f, lo <= 0.0f && hi > 0.0f ? fill : track);
        disc(fx + fm_cosf(e1) * rm - 0.5f, fy + fm_sinf(e1) * rm - 0.5f, th * 0.5f, hi >= 1.0f ? fill : track);
        if (hi > lo)
            disc(fx + fm_cosf(el) * rm - 0.5f, fy + fm_sinf(el) * rm - 0.5f, th * 0.5f, fill);
        disc(fx + fm_cosf(ev) * rm - 0.5f, fy + fm_sinf(ev) * rm - 0.5f, th * 0.5f + 1.3f, bg);
        disc(fx + fm_cosf(ev) * rm - 0.5f, fy + fm_sinf(ev) * rm - 0.5f, th * 0.5f + 0.6f, fill);
    }
}

static void caps(char *d, const char *s, int n)  /* s in capitals, at most n - 1 characters */
{
    int i;
    for (i = 0; i < n - 1 && s[i]; i++)
        d[i] = (char)(s[i] >= 'a' && s[i] <= 'z' ? s[i] - 32 : s[i]);
    d[i] = 0;
}

static uint16_t mix(uint16_t a, uint16_t b, int t)   /* t 0..16: a -> b */
{
    int r, g, bl;
    if (t <= 0)
        return a;
    if (t >= 16)
        return b;
    r = ((a >> 11) * (16 - t) + (b >> 11) * t) / 16;
    g = (((a >> 5) & 63) * (16 - t) + ((b >> 5) & 63) * t) / 16;
    bl = ((a & 31) * (16 - t) + (b & 31) * t) / 16;
    return (uint16_t)(r << 11 | g << 5 | bl);
}
static int q16(float x) { return x <= 0.0f ? 0 : x >= 1.0f ? 16 : (int)(x * 16.0f + 0.5f); }

static void tag(int32_t *x, const char *s, uint16_t bg, uint16_t fg)
{
    int32_t w = text_w(&FONT_XS, s) + 10;
    cv_round(*x, 6, w, 16, 6, bg);
    cv_text(*x + 5, 7, &FONT_XS, s, fg);
    *x += w + 4;
}

/* the battery (plat_battery): 0 (low) .. 3 bars, 4 a USB host powers the FM-1, -1 not read yet. The
 * simulator's "battery N" (host.c) stands in for it */
#ifdef PLAT_HOST
static int8_t batt_host = -2;                  /* -2: plat_battery's */
static int batt(void) { return batt_host > -2 ? batt_host : plat_battery(); }
#else
#define batt() plat_battery()
#endif
#define K_LOW RGB(196, 84, 52)                 /* the battery at one bar or none */
#define BATT_W 20                              /* the body 18 wide and its nub */
/* lying down at the header's right, its middle on the beat light's: three bars, rust at one or none; a
 * bolt instead on USB power; nothing until it is read */
static void draw_batt(int32_t x, int b)
{
    static const int8_t BOLT[7][2] = {{10, 2}, {9, 2}, {8, 2}, {7, 5}, {9, 2}, {8, 2}, {7, 2}};
    uint16_t c = b <= 1 ? K_LOW : K_DIM;
    int i;
    cv_round(x, 9, 18, 10, 2, c);
    cv_rect(x + 1, 10, 16, 8, K_BG);
    cv_rect(x + 18, 12, 2, 4, c);
    if (b == 4) {
        for (i = 0; i < 7; i++)
            cv_rect(x + BOLT[i][0], 10 + i, BOLT[i][1], 1, K_TEXT);
        return;
    }
    for (i = 0; i < b && i < 3; i++)
        cv_rect(x + 2 + i * 5, 11, 4, 6, b <= 1 ? K_LOW : K_PAD);
}
static const char *batt_words(int b)
{
    static const char *const W[5] = {"Battery low", "Battery one third", "Battery two thirds", "Battery full",
                                     "On USB power"};
    return b >= 0 && b <= 4 ? W[b] : 0;
}

/* the header: the piece in a tag, its root and mode; on the right, the battery, the tempo with a slow
 * beat light (pause bars while resting) and a dot while there is something unsaved. Messages take
 * its place for a moment. */
static void draw_header(void)
{
    char t[24];
    int msg = plat_ms() < ui.msg_until;
    uint32_t h = hash(hash(hash(2166136261u, proj.piece | (uint32_t)proj.par[P_ROOT] << 8 | (uint32_t)proj.pool << 12),
                           en_playing | ui.dirty << 4 | (uint32_t)msg << 5 | (uint32_t)en_ext << 6 | (uint32_t)proj.par[P_MODE] << 8),
                      (uint32_t)proj.par[P_TEMPO] | (ui.view == V_SETUP ? plat_cpu_pct() << 8 : 0u) |
                      (uint32_t)(batt() + 1) << 24);
    if (msg)
        h = hash(hash(h, (uint32_t)ui.msg[0][0] << 8 | ui.msg[0][1]), ui.msg_until);
    if (en_playing)
        h = hash(h, (en_bars / 4u) & 1u);
    if (h == ui.sig[0])
        return;
    ui.sig[0] = h;
    cv_begin(240, HDR_H, K_BG);
    if (msg) {
        int32_t x = cv_text(10, 6, &FONT_B, ui.msg[0], K_TEXT);
        cv_text(x + 8, 6, &FONT_B, ui.msg[1], K_ACC);
    } else {
        int32_t x = 232, w;
        if (batt() >= 0) {
            x -= BATT_W;
            draw_batt(x, batt());
            x -= 6;
        }
        if (ui.dirty) {                            /* unsaved */
            cv_round(x - 5, 12, 5, 5, 2, K_ACC);
            x -= 11;
        }
        if (en_ext) {
            t[0] = 'E';
            t[1] = 'X';
            t[2] = 'T';
            t[3] = 0;
        } else {
            itoa_u((uint32_t)proj.par[P_TEMPO], t);
        }
        if (ui.view == V_SETUP) {                 /* Setup: the audio load too */
            char c[12] = "CPU ";
            itoa_u(plat_cpu_pct(), c + 4);
            x -= text_w(&FONT_XS, c);
            cv_text(x, 8, &FONT_XS, c, K_DIM);
            x -= 10;
        }
        x -= text_w(&FONT_S, t);
        cv_text(x, 6, &FONT_S, t, en_playing ? K_TEXT : K_DIM);
        x -= 16;
        if (en_playing) {                         /* a slow beat light */
            int on = ((en_bars / 4u) & 1u) == 0u;
            cv_round(x, 9, 10, 10, 5, on ? K_PAD : K_PAD_T);
        } else {
            cv_rect(x, 9, 3, 10, K_DIM);
            cv_rect(x + 6, 9, 3, 10, K_DIM);
        }
        w = text_w(&FONT_B, piece_name(proj.piece)) + 12;   /* the piece, in a coral tag */
        cv_round(4, 4, w, 20, 6, K_TEXT);
        cv_text(10, 6, &FONT_B, piece_name(proj.piece), K_BG);
        w += 10;                                  /* the root, then the mode, where they clear the right side */
        if (w + text_w(&FONT_XS, EN_NOTE_NAME[proj.par[P_ROOT]]) + 4 <= x) {
            w = cv_text(w, 8, &FONT_XS, EN_NOTE_NAME[proj.par[P_ROOT]], K_TEXT);
            if (w + 3 + text_w(&FONT_XS, mode_name()) + 4 <= x)
                cv_text(w + 3, 8, &FONT_XS, mode_name(), K_DIM);
        }
    }
    screen_blit(0, 0);
}

/* the garden: the scale as a ring of twelve, the chord lit in it; the four bell loops around it, each
 * a ring of its steps with its notes on it and its playhead going round; the three pulses on the
 * right, the four layers' levels on the left */
#define CX 120
#define CY 84
static const int32_t LOOP_R[EN_NLOOP] = {36, 43, 50, 57};

static void polar(int32_t cx, int32_t cy, float r, int i, int n, int32_t *x, int32_t *y)
{
    float a = (float)i * (FM_TWO_PI / (float)n);  /* step i of n, clockwise from the top */
    float sx = fm_sinf(a) * r, sy = fm_cosf(a) * r;
    *x = cx + (int32_t)(sx + (sx < 0.0f ? -0.5f : 0.5f));
    *y = cy - (int32_t)(sy + (sy < 0.0f ? -0.5f : 0.5f));
}

static const char *chord_now(char *nm)          /* the chord's name, as the garden shows it ("Em7") */
{
    int pcs[EN_NPAD + 1], k;
    if (sanjo_mode()) {
        const char *s = EN_NOTE_NAME[en_colour % 12u];
        nm[0] = s[0];
        nm[1] = s[1];
        nm[2] = 0;
        return nm;
    }
    pcs[0] = en_chord_root;
    for (k = 0; k < EN_NPAD; k++)
        pcs[k + 1] = en_chord[k] % 12;
    return en_chord_name(pcs, EN_NPAD + 1, nm);
}

static void draw_ring(void)
{
    uint32_t abs_pool = pool_abs(), chord = 0;
    int i, l;
    for (i = 0; i < EN_NPAD; i++)
        chord |= 1u << (en_chord[i] % 12u);
    for (l = 0; l < EN_NLOOP; l++) {
        int len = EN_LOOP_LEN[l], s, pos = en_loop_pos[l], g = q16(en_loop_glow[l]);
        for (s = 0; s < len; s++) {
            int32_t x, y;
            polar(CX, CY, (float)LOOP_R[l], s, len, &x, &y);
            if (en_loop_note[l][s] >= 0)
                cv_disc(x, y, 2, (s == pos && en_playing) ? mix(K_BELL, K_FROST, g / 2) : mix(K_BELL_T, K_BELL, 12));
            else
                cv_rect(x, y, 2, 2, K_LINE);
        }
        if (en_playing) {                        /* the playhead */
            int32_t x, y;
            polar(CX, CY, (float)LOOP_R[l], pos, len, &x, &y);
            cv_disc(x, y, 1 + g / 6, mix(K_DIM, K_BELL, g));
        }
    }
    for (i = 0; i < 12; i++) {                  /* the scale: C at the top */
        int32_t x, y;
        int in = (int)(abs_pool >> i & 1u), ch = (int)(chord >> i & 1u);
        polar(CX, CY, 24.0f, i, 12, &x, &y);
        if (i == proj.par[P_ROOT])
            cv_disc(x, y, 5, K_TEXT);           /* the root: ringed in ink */
        if (ch)
            cv_disc(x, y, 4, mix(K_PAD_T, K_PAD, 6 + q16(en_pad_level) * 10 / 16));
        else if (in)
            cv_disc(x, y, 3, mix(K_PAD_T, K_PAD, 7));
        else
            cv_disc(x, y, 1, K_LINE);
    }
    {   /* the chord's name, in the middle */
        char nm[16];
        chord_now(nm);
        if (text_w(&FONT_B, nm) <= 38)
            text_c(CX, CY - 8, &FONT_B, nm, en_frozen ? K_FROST : K_TEXT);
        else
            text_c(CX, CY - 6, &FONT_XS, nm, en_frozen ? K_FROST : K_TEXT);
    }
}

static void draw_meters(void)                    /* left: the four layers */
{
    static const uint16_t C[4] = {K_PAD, K_BELL, K_BASS, K_PULSE}, T[4] = {K_PAD_T, K_BELL_T, K_BASS_T, K_PULSE_T};
    float lv[4], bm = 0.0f, dm = 0.0f;
    int i;
    for (i = 0; i < EN_NLOOP; i++)
        bm = fm_maxf(bm, en_loop_glow[i]);
    for (i = 0; i < EN_NDRUM; i++)
        dm = fm_maxf(dm, en_drum_glow[i]);
    lv[0] = en_pad_level * (float)proj.par[P_PAD] * 0.01f;
    lv[1] = bm * (float)proj.par[P_BELLS] * 0.01f;
    lv[2] = en_bass_level * (float)proj.par[P_BASS] * 0.01f;
    lv[3] = dm * (float)proj.par[P_PULSE] * 0.01f;
    for (i = 0; i < 4; i++) {
        int32_t x = 10 + i * 11, h = (int32_t)(fm_clampf(lv[i], 0.0f, 1.0f) * 80.0f + 0.5f);
        cv_round(x, 46, 7, 86, 3, T[i]);
        if (h > 0)
            cv_round(x, 46 + 86 - h - 2, 7, h + 2, 3, C[i]);
    }
}

static void draw_pulse(void)                     /* right: the three Euclidean rings */
{
    int d;
    for (d = 0; d < EN_NDRUM; d++) {
        int32_t cx = 212, cy = 52 + d * 34, s, n = EN_DRUM_N[d];
        int g = q16(en_drum_glow[d]);
        uint32_t p = en_drum_pat[d];
        for (s = 0; s < n; s++) {
            int32_t x, y;
            int cur = en_playing && s == en_drum_pos[d];
            polar(cx, cy, 13.0f, s, n, &x, &y);
            if ((p >> s & 1u) && en_pulse_rest)   /* sitting a few bars out: faded */
                cv_disc(x, y, 2, K_LINE);
            else if (p >> s & 1u)
                cv_disc(x, y, cur ? 3 : 2, cur ? K_PULSE : mix(K_PULSE_T, K_PULSE, 10));
            else if (cur)
                cv_disc(x, y, 1, K_DIM);
            else
                cv_rect(x, y, 2, 2, K_LINE);
        }
        if (g)
            cv_disc(cx, cy, 1 + g / 4, mix(K_BG, K_PULSE, g));
    }
}

/* a button's card (help_tick): its name, then what it does, in the garden's place. A line starting with a
 * space goes on from the one before (a screen reader joins them: sp_line) */
#define HELP_LINES 6
static const char *const BTN_LABEL[NB] = {"FX", "SEL", "ENV", "LFO", "EDIT", "GLO", "HOME", "SAVE", "ARP", "SEQ",
                                          "PLAY", "REC", "OCT-", "OCT+"};
static int help_lines(int b, const char *l[HELP_LINES])
{
    int n = 0;
#define L(t) (l[n++] = (t))
    switch (b) {
    case B_SEL:
        L("PLAY: TOUR 5-10 MIN");
        L("EDIT: NEW TAKE");
        L("K1 ORDER / K2 EVOLVE");
        L("K3 DIM / K4 SLEEP"); L("KEY: EDIT SCALE"); break;
    case B_HOME:
        if (temple_mode()) {
            L("SIGIMSAE / YEOBAEK"); L("JANGDAN / ULLIM"); L("+ SELECT: TEMPO");
            L("ALGORITHM: 4 MODES"); L("Pyeongjo / Gyemyeon"); L("Menari / Yukjabaegi"); break;
        }
        L("THE GARDEN"); L(sanjo_mode() ? "SIGIMSAE, EVOLVE, MOTION, DRIFT" : "TEMPO, EVOLVE, MOTION, DRIFT"); L("+ SELECT: TEMPO"); break;
    case B_ENV:
        if (temple_mode()) {
            L(view_name(V_PAD)); L("LEVEL / SWELL / BRIGHT"); L("2X: AKDAE");
        } else { L("THE PAD"); L("LEVEL, SWELL, BRIGHT"); }
        break;
    case B_ARP: L(temple_mode() ? (proj.par[P_PLUCK] ? "GEOMUNGO" : "GAYAGEUM") : "THE BELLS"); L("LEVEL, DENSITY, TONE,"); L("OCTAVE"); break;
    case B_LFO:
        if (temple_mode()) {
            L(proj.par[P_BOW] == LOW_SAENG ? "SAENGHWANG" : proj.par[P_BOW] ? "AJAENG" : "NEOUL");
            L("LEVEL / OCTAVE"); L("GLIDE"); L("2X: NATURE");
        } else {
            L("THE BASS"); L("LEVEL, OCTAVE, GLIDE, FIFTH");
        }
        break;
    case B_SEQ: L(temple_mode() ? "JING / P.JONG / P.GYEONG" : "THE PULSE"); L(temple_mode() ? "LEVEL, MOTION, SWING, SHINE" : "LEVEL, HITS, SWING, HATS"); break;
    case B_FX: L("THE SPACE"); L("ECHO, ECHO TIME, REVERB,"); L("SIZE"); break;
    case B_GLO: L("1X: AKDAE"); L("INSTRUMENTS"); L("2X: NATURE"); L("AMBIENT SOUNDS"); L("3X: SETUP / K4 LIGHTS");
#ifdef SANJO_SPEAKER
        L("PLAY: BT AUDIO");
#endif
        break;
    case B_EDIT: L(sanjo_mode() ? "NEXT PHRASE" : "NEXT CHORD"); L("ON THE NEXT BAR");
        if (temple_mode()) L("SEL+EDIT: NEW TAKE");
        break;
    case B_REC: L(temple_mode() ? "FREEZE: THE PHRASE HOLDS" : sanjo_mode() ? "FREEZE: THE PAD HOLDS" : "FREEZE: THE CHORD HOLDS"); L(" AND THE REVERB RINGS ON"); L("AGAIN: THAW"); break;
    case B_OCTDN: L("PREVIOUS PIECE"); L("TAP OR HOLD ONCE"); L("WITH OCT+, 5 S: UPDATE MODE"); break;
    case B_OCTUP: L("NEXT PIECE"); L("TAP OR HOLD ONCE"); L("WITH OCT-, 5 S: UPDATE MODE"); break;
    case B_SAVE: L("SAVES ALL 9 PIECES"); L("KEEP HOLDING: THE PIECE"); L(" BACK TO ITS RECIPE"); break;
    default: break;
    }
#undef L
    return n;
}

static void draw_help(void)
{
    const char *l[HELP_LINES];
    int n = help_lines(ui.help - 1, l), k;
    cv_round(16, 14, 208, 116, 6, K_PANEL);
    cv_round(16, 14, 208, 26, 6, K_TEXT);
    cv_rect(16, 34, 208, 6, K_TEXT);
    text_c(120, 18, &FONT_B, BTN_LABEL[ui.help - 1], K_BG);
    for (k = 0; k < n; k++)
        text_c(120, n>4 ? 42+k*14 : 54+k*19, n>4 || text_w(&FONT_S, l[k]) > 200 ? &FONT_XS : &FONT_S,
               l[k] + (l[k][0] == ' '), n>4 && k==3 ? K_ACC : K_TEXT);
}

#include "ensemble.inc"

static int draw_label(int left, int top, const uint8_t *mask, uint16_t color)
{
    int w=mask[0], h=mask[1];
    for (int r=0;r<h;++r)
        for (int x=0;x<w;++x) {
            unsigned a=(mask[2+(r*w+x)/4] >> (2*(x%4))) & 3;
            if (a) px_blend(left+x,top+r,color,(a*16+1)/3);
        }
    return left+w;
}

/* Hyangak display convention: Hwangjong = Eb. Do not transpose the DSP. */
static int draw_pitch(int x, int y, int pc, int brief, uint16_t color)
{
    x=draw_label(x,y,brief ? note_labels[pc] : root_labels[pc],color);
    x=cv_text(x+1,y,&FONT_XS,"(",color);
    x=cv_text(x,y,&FONT_XS,EN_NOTE_NAME[pc],color);
    return cv_text(x,y,&FONT_XS,")",color);
}

#include "landscape.h"

static int menu_title_x(int view)
{
    /* Same order as tools/ensemble_labels.py. */
    unsigned i;
    switch (view) {
    case V_TIMBRE: i=0; break;
    case V_NATURE: i=1; break;
    case V_SPACE: i=2; break;
    default:
        if (!temple_mode()) return 7;
        switch (view) {
        case V_PAD:   i=3+proj.par[P_WIND]; break;
        case V_BELLS: i=5+proj.par[P_PLUCK]; break;
        case V_BASS:  i=7+proj.par[P_BOW]; break;
        case V_PULSE: i=10+proj.par[P_CHIME]; break;
        default: return 7;
        }
    }
    if (i>=sizeof ensemble_labels/sizeof ensemble_labels[0]) return 7;
    return draw_label(7,1,ensemble_labels[i],K_ACC)+5;
}

static void draw_main(void)
{
    uint32_t h = hash(2166136261u, pool_abs() | (uint32_t)proj.par[P_ROOT] << 12 | (uint32_t)en_frozen << 16 | proj.piece << 24 |
                                        (uint32_t)en_playing << 17 | (uint32_t)proj.par[P_MODE] << 20), i;
    if (full_art() && !ui.help) {
        performance(h);
        return;
    }
    if (ui.frame % 3u)                           /* the garden moves slowly: 20 frames a second is plenty */
        return;
    if (ui.help) {
        h = hash(0x48454C50u, ui.help);
        if (h != ui.sig[1]) {
            ui.sig[1] = h;
            cv_begin(240, MAIN_H, K_BG);
            draw_help();
            screen_blit(0, MAIN_Y);
        }
        return;
    }
    if (temple_mode() || !ui.rings) {
        uint32_t scene = en_playing && temple_mode() ? en_scene : 0;
        unsigned beat = proj.piece >= EN_RIVER && en_playing && !en_frozen ? en_bars : 0;
        h = hash(h, beat);
        h = hash(h, temple_mode());
        if (!temple_mode()) {
            h = hash(h, en_chord_root | ((uint32_t)en_colour<<8));
            for (i=0; i<EN_NPAD; ++i) h = hash(h,en_chord[i]);
        }
        h = hash(h, scene);
        for (i = 0; i < EN_NLOOP; ++i) h = hash(h, en_loop_pos[i]);
        if (h == ui.sig[1]) return;
        ui.sig[1] = h;
        cv_begin(240, MAIN_H, K_BG);
        draw_landscape(scene,beat);
        screen_blit(0, MAIN_Y);
        return;
    }
    for (i = 0; i < EN_NPAD; i++)
        h = hash(h, en_chord[i]);
    for (i = 0; i < EN_NLOOP; i++) {
        uint32_t s;
        h = hash(h, en_loop_pos[i] | (uint32_t)q16(en_loop_glow[i]) << 8);
        for (s = 0; s < EN_LOOP_LEN[i]; s++)
            h = hash(h, (uint32_t)(en_loop_note[i][s] >= 0));
    }
    for (i = 0; i < EN_NDRUM; i++)
        h = hash(h, en_drum_pos[i] | (uint32_t)q16(en_drum_glow[i]) << 8 | en_drum_pat[i] << 13 | (uint32_t)en_pulse_rest << 31);
    h = hash(h, (uint32_t)(en_drift * 40.0f) | (uint32_t)q16(en_pad_level) << 8 | (uint32_t)q16(en_bass_level) << 13);
    for (i = 0; i < 4; i++)
        h = hash(h, (uint32_t)proj.par[i]);
    if (h == ui.sig[1])
        return;
    ui.sig[1] = h;
    cv_begin(240, MAIN_H, K_BG);
    if (en_frozen) {                             /* the way to the next chord, top right (held: frozen) */
        cv_text(232 - text_w(&FONT_XS, "held"), 4, &FONT_XS, "held", K_FROST);
    } else {
        int32_t w = 30, f = (int32_t)(en_drift * (float)w + 0.5f);
        cv_round(232 - w, 8, w, 6, 3, K_LINE);
        if (f > 0)
            cv_round(232 - w, 8, f < 6 ? 6 : f, 6, 3, K_PAD);
    }
    draw_ring();
    draw_meters();
    draw_pulse();
    screen_blit(0, MAIN_Y);
}

/* the knob strip (X0X's): a rule with the page's name and five page dots at its right end; under
 * it a cell a knob: its name, a ring (or pips, for a switch of a few positions), the value. The
 * knob being turned is drawn on a tint. Only redrawn when what it shows changes (the rings cost a
 * square root and an arctangent per pixel). */
static void draw_knobs(void)
{
    uint32_t h = hash(2166136261u, ui.view | (uint32_t)ui.touched << 8), i;
    int now_touch = plat_ms() < ui.touch_until;
    for (i = 0; i < 4; i++)
        h = hash(h, (uint32_t)knob_get(view_knob(ui.view, i)));
    h = hash(hash(h, ui.rings),proj.piece);
    if (ui.tour) h=hash(h,1u+ui.tour_ms/1000u);
    if (full_art() && ui.view==V_GARDEN) {
        h=hash(h,proj.pool);
        h=hash(h,proj.par[P_ROOT] | ((uint32_t)proj.par[P_MODE]<<8));
    }
    if (full_art() && ui.view==V_SETUP)
        h=hash(h,plat_cpu_pct() | (ui.dirty<<8) | (proj.order<<9) | (proj.dim<<11));
    h = hash(h, (uint32_t)now_touch | (uint32_t)sanjo_mode() << 1 | (uint32_t)temple_mode() << 2);
    for (i = P_WIND; i <= P_CHIME; ++i) h = hash(h, proj.par[i]);
    if (h == ui.sig[2])
        return;
    ui.sig[2] = h;
    cv_begin(240, KNB_H, K_BG);
    if (temple_mode()) {
        static const char *const hint[] = {"HOLD SEL  HELP", "ENV > AKDAE", "ARP",
            "LFO > NATURE", "SEQ", "FX", "GLO", "GLO x2", "GLO > NATURE"};
        const char *tip = hint[ui.view];
        cv_rect(0, 0, 240, 15, K_PANEL);
        if (full_art() && ui.view==V_GARDEN) {
            int m=proj.par[P_MODE];
            int x=draw_pitch(7,1,proj.par[P_ROOT],0,K_ACC);
            cv_rect(x+4,6,2,2,K_ACC);
            draw_label(x+10,1,mode_labels[proj.pool==EN_MODE_POOL[m] ? m-MODE_PYEONGJO : 4],K_ACC);
        } else {
            char name[16];
            caps(name,view_name(ui.view),sizeof name);
            int x=menu_title_x(ui.view);
            cv_text(x,1,&FONT_XS,name,K_ACC);
        }
        if (ui.tour && ui.view==V_GARDEN) {
            unsigned seconds=ui.tour_ms/1000;
            char clock[]="TOUR 0:00";
            clock[5]+=(char)(seconds/60%10);
            clock[7]+=(char)(seconds/10%6);
            clock[8]+=(char)(seconds%10);
            cv_text(111,1,&FONT_T,clock,K_PAD);
        }
        if (now_touch && ui.touched >= 0) {
            char num[] = "K1";
            char value[16];
            int k = view_knob(ui.view, ui.touched);
            num[1] += ui.touched;
            knob_text(k, value);
            const char *full = k == P_CHIME ? view_name(V_PULSE) : value;
            int x = 233 - text_w(&FONT_XS, full);
            if (k==P_ROOT) {
                x=180;
                draw_pitch(x,1,proj.par[P_ROOT],0,K_TEXT);
            } else cv_text(x, 1, &FONT_XS, full, K_TEXT);
            cv_text(x - 19, 1, &FONT_XS, num, K_ACC);
        } else if (full_art() && ui.view==V_SETUP) {
            char cpu[16]="CPU ";
            cv_text(46,1,&FONT_T,EN_VERSION,K_TEXT);
            cv_text(96,1,&FONT_XS,order_name[proj.order],K_PAD);
            if (proj.dim) cv_text(151,1,&FONT_XS,"D",K_DIM);
            if (ui.dirty) cv_text(164,1,&FONT_XS,"*",K_ACC);
            itoa_u(plat_cpu_pct(),cpu+4);
            cv_text(233-text_w(&FONT_XS,cpu),1,&FONT_XS,cpu,K_TEXT);
        } else cv_text(233-text_w(&FONT_XS, tip), 1, &FONT_XS, tip, K_TEXT);
    } else {   /* the rule; at its right end, where you are: the page, then the dots */
        char t[12];
        int k;
        int32_t xd = 237 - NVIEWS * 6, xt;
        caps(t, view_name(ui.view), sizeof t);
        xt = xd - 5 - text_w(&FONT_XS, t);
        cv_text(6, -1, &FONT_XS, ui.rings ? "SEL > SCENE" : "SEL > LOOPS", K_DIM);
        cv_rect(78, 5, xt - 83, 1, K_LINE);
        cv_text(xt, -1, &FONT_XS, t, K_ACC);
        for (k = 0; k < NVIEWS; k++)
            cv_round(xd + k * 6, 3, 4, 4, 2, k == ui.view ? K_ACC : K_LINE);
    }
    for (i = 0; i < 4; i++) {
        int k = view_knob(ui.view, i), lo, hi, v, hot = now_touch && ui.touched == (int)i;
        int32_t x = (int32_t)i * 60, cx = x + 30;
        char t[16];
        uint16_t bg = hot ? K_PANEL : K_BG, fill = hot ? K_ACC : K_PAD;
        if (k == K_NONE)
            continue;
        if (temple_mode()) {
            if (hot) cv_rect(x, 16, 60, 52, K_PANEL);
            if (i) cv_rect(x, 20, 1, 43, K_LINE);
            knob_range(k, &lo, &hi);
            v = knob_get(k);
            {
                const char *label=view_label(ui.view,i);
                uint16_t ink = hot ? K_ACC : K_DIM;
                int w = text_w(&FONT_XS, label);
                if (ui.view == V_NATURE && i == 0 && w > 56) {
                    /* FONT_T has no lowercase. Tighten XS tracking within the knob cell. */
                    int x = cx - 28, gap = 0, gaps = 0;
                    while (label[gaps + 1]) ++gaps;
                    for (const char *s = label; *s; ++s) {
                        char ch[2] = {*s, 0};
                        x = cv_text(x, 18, &FONT_XS, ch, ink);
                        gap += w - 56;
                        if (gap >= gaps) { --x; gap -= gaps; }
                    }
                } else text_c(cx,18,w>58 ? &FONT_T : &FONT_XS,label,ink);
            }
            knob_text(k, t);
            if (k==P_ROOT) {
                int width=root_labels[v][0]+1+text_w(&FONT_XS,"(")+text_w(&FONT_XS,t)+text_w(&FONT_XS,")");
                draw_pitch(cx-width/2,37,v,0,hot ? K_ACC : K_TEXT);
            } else if (text_w(&FONT_B, t) > 56) text_c(cx, 36, &FONT_XS, t, hot ? K_ACC : K_TEXT);
            else text_c(cx, 34, &FONT_B, t, hot ? K_ACC : K_TEXT);
            if (hi > lo) {
                if (hi-lo < 6) {
                    int step = 48/(hi-lo+1);
                    for (int j=lo; j<=hi; ++j)
                        cv_rect(x+7+(j-lo)*step, 59, step-3, 4, j==v ? fill : K_LINE);
                } else {
                    int pos=46*(v-lo)/(hi-lo), origin=lo<0 ? -46*lo/(hi-lo) : 0;
                    cv_rect(x+7,60,46,2,K_LINE);
                    cv_rect(x+7+(pos<origin?pos:origin),60,pos<origin?origin-pos:pos-origin,2,fill);
                    cv_rect(x+5+pos,58,4,6,fill);
                }
            }
            continue;
        }
        if (i)
            cv_rect(x, 16, 1, 46, K_LINE);
        if (hot)
            cv_round(x + 3, 11, 54, 57, 6, K_PANEL);
        knob_range(k, &lo, &hi);
        v = knob_get(k);
        caps(t, view_label(ui.view, i), sizeof t);
        text_c(cx,12,text_w(&FONT_XS,t)>58 ? &FONT_T : &FONT_XS,t,hot ? K_TEXT : K_DIM);
        if (k != K_CPU && hi - lo < 6) {         /* a switch: its positions as pips */
            int n = hi - lo + 1, j, pw = n > 4 ? 6 : 9, gap = 3, w0 = n * (pw + gap) - gap;
            for (j = 0; j < n; j++)
                cv_round(cx - w0 / 2 + j * (pw + gap), 33, pw, 8, 2, j == v - lo ? fill : K_LINE);
        } else if (k != K_CPU) {
            arc(cx, 37, 12, hi > lo ? (float)(v - lo) / (float)(hi - lo) : 0.0f, K_LINE, fill, bg, lo < 0);
        }
        knob_text(k, t);
        if ((k == P_JANGDAN || ui.view == V_TIMBRE) && text_w(&FONT_B, t) > 54)
            text_c(cx, 52, &FONT_XS, t, hot ? K_ACC : K_TEXT);
        else
            text_c(cx, 50, &FONT_B, t, hot ? K_ACC : K_TEXT);
    }
    screen_blit(0, KNB_Y);
}

/* F3..G5. Fold out-of-range notes by octaves, never light every octave. */
static uint32_t melody_keys(uint32_t notes)
{
    uint32_t mask = 0;
    while (notes) {
        int n = notes & 255u;
        notes >>= 8;
        if (!n) continue;
        while (n < 53) n += 12;
        while (n > 79) n -= 12;
        mask |= 1u << (n - 53);
    }
    return mask;
}

static void leds(void)
{
    uint32_t now = plat_ms(), b = 1u << VIEW_BTN[ui.view];
    const uint32_t oct = (1u << B_OCTDN) | (1u << B_OCTUP);
    if (ui.tour) b |= 1u << B_SEL;
    if (en_playing) b |= LED_PLAY_GREEN;
    if (en_frozen) b |= 1u << B_REC;
    if (ui.dirty) b |= 1u << B_SAVE;
    if (ui.view == V_GARDEN && !ui.cover) b |= oct;
    uint32_t elapsed = now - ui.oct_ms;
    if (elapsed < 300u) {
        if (elapsed < 140u) b ^= ui.oct_flash;
        else b |= ui.oct_flash;
    } else ui.oct_flash = 0;

    uint32_t k = 0, mid = 0, dim = 0, ap = pool_abs();
    if (proj.leds & 1u) {
        if (en_playing && !en_frozen && temple_mode()) {
            k = melody_keys(en_key_notes);
            /* Top key marks a wind chime, independent of the scale. */
            if (ui.chime_live && now - ui.chime_ms < 180u)
                k |= 1u << (NKEYS - 1);
        }
        ui.tails |= k;
    } else ui.tails = 0;
    for (unsigned i = 0; i < NKEYS; ++i) {
        uint32_t bit = 1u << i;
        if ((proj.leds & 2u) && (ap >> ((5u + i) % 12u) & 1u)) {
            if (proj.leds == 2) k |= bit;
            else dim |= bit;
        }
        if (!(ui.tails & bit)) continue;
        uint32_t age = now - ui.last_key[i];
        if (k & bit) ui.last_key[i] = now;
        else if (age < 100u) mid |= bit;
        else if (age < 260u) dim |= bit;
        else ui.tails &= ~bit;
    }
    /* The physical PLAY button has separate red and green LED lines. */
    uint32_t panel = (((1u << NB) - 1u) & ~(1u << B_PLAY)) | LED_PLAY_GREEN;
    plat_lights(b, k, panel & ~b, dim & ~(k | mid), 2);
    plat_lights_mid(0, mid);
}

/* AUTOSAVE: a few seconds after a change, while resting and quiet, nothing touched (a flash erase
 * silences the audio for a moment: never while the garden grows; SAVE saves then) */
#define AUTOSAVE_QUIET 4000u
static void autosave(void)
{
    uint32_t now = plat_ms();
    if (!ui.dirty || en_playing || ui.btn || ui.keys || now - ui.act_t < AUTOSAVE_QUIET || en_pad_level > 0.01f)
        return;
    if (project_save() == 0) {
        ui.dirty = 0;
        ui.saved_t = now;
    }
}

/* ------------------------------------------------------ screen reader --- */
/* The screen as text for a screen reader on the computer (announce.c; fm1-reader): a page once it settles,
 * with its knobs; a knob's value as it turns; a help card as it comes up; the chord as it moves (queued: the
 * garden moves it by itself, every 20 s at the quickest); growing and resting from MIDI, and a MIDI clock
 * arriving or going; what a button did (say). WHERE (the reader asks, or it has just started listening) is
 * the whole screen in two: the page, its knobs and the header, then the garden (the chord, the scale).
 * Nothing is built while no reader listens. */
static struct {
    uint8_t view, help, ext, started;
    int16_t val[4];
    uint32_t chord;                            /* the chord's name, hashed */
} sp;
static char sp_buf[ANN_MAX + 1];
static uint32_t sp_n;
/* the chord names (en_chord_name's, after the root) in words: "m" and "M7" differ only in capitals, which
 * the words file ignores */
static const char *const CHORD_Q[][2] = {
    {"", "major"}, {"m", "minor"}, {"7", "7"}, {"M7", "major 7"}, {"m7", "minor 7"}, {"6", "6"},
    {"m6", "minor 6"}, {"add9", "add 9"}, {"madd9", "minor add 9"}, {"aug", "augmented"}, {"dim", "diminished"},
    {"dim7", "diminished 7"}, {"m7b5", "half diminished"}, {"mM7", "minor major 7"}, {"sus2", "suspended 2"},
    {"sus4", "suspended 4"}, {"7sus4", "7 suspended 4"}, {"5", "5"},
};
#define NCHORD_Q (sizeof CHORD_Q / sizeof CHORD_Q[0])

static void sp_cat(const char *s)
{
    while (*s && sp_n < ANN_MAX)
        sp_buf[sp_n++] = *s++;
    sp_buf[sp_n] = 0;
}
static void sp_int(uint32_t v)
{
    char t[12];
    itoa_u(v, t);
    sp_cat(t);
}
static int sp_same(const char *a, const char *b)
{
    while (*a && *a == *b)
        a++, b++;
    return *a == *b;
}

/* a value as it is said: Drift in minutes and seconds (the screen's "1:05", "45s"), the rest as shown */
static void sp_value(int k)
{
    char t[16];
    knob_text(k, t);
    if (k == P_CHIME && temple_mode()) { sp_cat(view_name(V_PULSE)); return; }
    if (k == P_DRIFT) {
        uint32_t m = 0, s = 0, i;
        for (i = 0; t[i] >= '0' && t[i] <= '9'; i++)
            s = s * 10u + (uint32_t)(t[i] - '0');
        if (t[i] == ':') {
            m = s;
            s = 0;
            for (i++; t[i] >= '0' && t[i] <= '9'; i++)
                s = s * 10u + (uint32_t)(t[i] - '0');
        }
        if (m) {
            sp_int(m);
            sp_cat(m == 1u ? " minute" : " minutes");
            if (!s)
                return;
            sp_cat(" ");
        }
        sp_int(s);
        sp_cat(s == 1u ? " second" : " seconds");
        return;
    }
    sp_cat(t);
}
static void sp_knob(int view, int i)           /* "Swell 60": the name the page gives it, then its value */
{
    sp_cat(view_label(view, i));
    sp_cat(" ");
    sp_value(view_knob(view, i));
}

static void sp_chord_q(int root, const char *q)   /* "E minor 7" */
{
    uint32_t i;
    sp_cat(EN_NOTE_NAME[root % 12]);
    sp_cat(" ");
    for (i = 0; i < NCHORD_Q; i++)
        if (sp_same(q, CHORD_Q[i][0])) {
            sp_cat(CHORD_Q[i][1]);
            return;
        }
    sp_cat(q);
}
static void sp_chord(void)                     /* the chord in the middle of the garden */
{
    char nm[16];
    const char *q = chord_now(nm), *r = EN_NOTE_NAME[en_chord_root % 12u];
    if (sanjo_mode()) {
        sp_cat(q);
        return;
    }
    while (*r && *q == *r)
        q++, r++;
    sp_chord_q(en_chord_root % 12u, q);
}

/* the page: its name and its knobs; all: the header too (the piece, its key, the tempo, growing or resting) */
static void sp_page(int all)
{
    int i;
    sp_n = 0;
    sp_buf[0] = 0;
    sp_cat(view_name(ui.view));
    sp_cat(" page");
    for (i = 0; i < 4; i++) {
        if (view_knob(ui.view, i) == K_NONE) continue;
        sp_cat(i ? ", " : ": ");
        sp_knob(ui.view, i);
    }
    if (!all)
        return;
    sp_cat(". Piece ");
    sp_cat(piece_name(proj.piece));
    sp_cat(", ");
    sp_cat(EN_NOTE_NAME[proj.par[P_ROOT]]);
    sp_cat(" ");
    sp_cat(mode_name());
    if (en_ext) {
        sp_cat(", tempo EXT");
    } else if (ui.view != V_GARDEN || sanjo_mode()) {
        sp_cat(", tempo ");
        sp_int((uint32_t)proj.par[P_TEMPO]);
    }
    sp_cat(sp_tp.playing ? ", growing" : ", resting");
    if (ui.tour) {
        sp_cat(", tour on ");
        sp_cat(order_name[proj.order]);
    }
    if (ui.dirty)
        sp_cat(", not saved yet");
    if (ui.view == V_SETUP) {
        sp_cat(". CPU ");
        sp_int(plat_cpu_pct());
        sp_cat("%");
        sp_cat(". " EN_VERSION " ");
        sp_cat(order_name[proj.order]);
        sp_cat(proj.dim ? ", dim on" : ", dim off");
    }
    if (batt_words(batt())) {
        sp_cat(". ");
        sp_cat(batt_words(batt()));
    }
}

/* the garden: the chord and how far to the next, the scale from the root up ("F and F sharp": one letter's
 * two notes joined, so they are heard as two), the pulse sitting out */
static void sp_garden(void)
{
    uint32_t ap = pool_abs();
    int i, last = -1;
    sp_n = 0;
    sp_buf[0] = 0;
    if (temple_mode()) {
        uint32_t scene = en_scene;
        sp_cat(scene_name(scene));
        if (en_playing && !en_frozen && ((scene >> 8) & 255u)) {
            sp_cat(" ");
            sp_cat(EN_NOTE_NAME[((scene >> 8) & 255u) % 12]);
        }
    } else {
        sp_cat(sanjo_mode() ? "Pad note " : "Chord ");
        sp_chord();
        if (en_frozen) {
            sp_cat(", frozen");
        } else {
            sp_cat(sanjo_mode() ? ", next phrase " : ", next chord ");
            sp_int((uint32_t)(fm_clampf(en_drift, 0.0f, 1.0f) * 100.0f + 0.5f));
            sp_cat("% of the way");
        }
    }
    sp_cat(". Scale");
    for (i = 0; i < 12; i++) {
        int pc = (proj.par[P_ROOT] + i) % 12;
        if (ap >> pc & 1u) {
            sp_cat(last < 0 ? " " : EN_NOTE_NAME[last][0] == EN_NOTE_NAME[pc][0] ? " and " : ", ");
            sp_cat(EN_NOTE_NAME[pc]);
            last = pc;
        }
    }
    if (!temple_mode() && en_pulse_rest && proj.par[P_PULSE])
        sp_cat(". Pulse resting");
}

/* a help card: its button, then its lines ("ENV button. THE PAD. LEVEL, SWELL, BRIGHT") */
static void sp_line(const char *s)
{
    char p = sp_n ? sp_buf[sp_n - 1] : 0;
    if (*s == ' ')                             /* it goes on from the line before */
        s++;
    else if (p != ',' && p != ':')
        sp_cat(".");
    sp_cat(" ");
    sp_cat(s);
}
static void sp_help(void)
{
    const char *l[HELP_LINES];
    int n = help_lines(ui.help - 1, l), k;
    sp_n = 0;
    sp_buf[0] = 0;
    sp_cat(BTN_LABEL[ui.help - 1]);
    sp_cat(" button");
    for (k = 0; k < n; k++)
        sp_line(l[k]);
}

static void sp_piece_text(void)                /* "PIECE Departures, C# Ionian, tempo 60" */
{
    sp_n = 0;
    sp_buf[0] = 0;
    sp_cat("PIECE ");
    sp_cat(piece_name(proj.piece));
    sp_cat(", ");
    sp_cat(EN_NOTE_NAME[proj.par[P_ROOT]]);
    sp_cat(" ");
    sp_cat(mode_name());
    sp_cat(", tempo ");
    sp_int((uint32_t)proj.par[P_TEMPO]);
}
static void sp_piece(void)
{
    if (!ann_on())
        return;
    sp_piece_text();
    ann_say(sp_buf, 0, ANN_NOW);
    sp_said = 1;
}

static uint32_t sp_chord_sig(void)
{
    char nm[16];
    const char *s = chord_now(nm);
    uint32_t h = 2166136261u;
    while (*s)
        h = hash(h, (uint8_t)*s++);
    return h;
}
static void sp_snap(void)
{
    int i;
    for (i = 0; i < 4; i++)
        sp.val[i] = (int16_t)knob_get(view_knob(ui.view, i));
    sp.view = ui.view;
    sp.help = ui.help;
    sp.ext = en_ext;
    sp.chord = sp_chord_sig();
}

#ifdef SANJO_SPEAKER
#include "speaker_screen.h"
#endif

static void speak(void)
{
    uint32_t now = plat_ms(), c;
    int where = ann_where(), i, changed = -1;
    if (!ann_on()) {
        sp.started = 0;
        sp_said = 0;
        return;
    }
    if (ui.cover) {
        if (!sp.started || where || sp.view != NVIEWS)
            ann_say("SANJO-1 title " EN_VERSION, 0, ANN_NOW);
        sp.started = 1;
        sp.view = NVIEWS;
        sp_said = 0;
        return;
    }
    if (!sp.started || where) {                       /* everything on the screen, in two */
        sp.started = 1;
        sp_snap();
        if (ui.help) {
            sp_help();
            ann_say(sp_buf, 0, ANN_NOW);
            sp_page(1);
        } else {
            sp_page(1);
            ann_say(sp_buf, 0, ANN_NOW);
            sp_garden();
        }
        ann_say(sp_buf, 0, 0);
        sp_said = 0;
        return;
    }
    if (sp_said) {                                    /* a button said what it did (and what it changed) */
        sp_said = 0;
        sp_snap();
        return;
    }
    if (en_playing != sp_tp.playing && now - sp_tp.play_t > 150u) {   /* MIDI start / stop */
        sp_tp.playing = en_playing;
        ann_say(en_playing ? "GROWING" : "RESTING", 0, 0);
    }
    if (en_ext != sp.ext) {                           /* a MIDI clock arrived, or stopped */
        sp.ext = en_ext;
        sp_n = 0;
        sp_cat("Tempo ");
        if (en_ext)
            sp_cat("EXT");
        else
            sp_int((uint32_t)proj.par[P_TEMPO]);
        ann_say(sp_buf, 0, 0);
    }
    if (ui.help != sp.help) {                         /* a help card: at once */
        sp.help = ui.help;
        if (ui.help) {
            sp_help();
            ann_say(sp_buf, 0, ANN_NOW);
            return;
        }
    }
    if (ui.view != sp.view) {                         /* a new page: said when it settles */
        sp_snap();
        sp_page(0);
        ann_later(sp_buf, ANN_NOW, 200u, now);
        return;
    }
    for (i = 0; i < 4; i++) {                         /* a knob turning */
        int v = knob_get(view_knob(ui.view, i));
        if (v != sp.val[i]) {
            sp.val[i] = (int16_t)v;
            if (changed < 0)
                changed = i;
        }
    }
    if (changed >= 0) {
        sp_n = 0;
        sp_knob(ui.view, changed);
        ann_later(sp_buf, ANN_NOW, 120u, now);
    }
    if (temple_mode()) return;   /* WHERE reads the live voice on demand. */
    c = sp_chord_sig();
    if (c != sp.chord) {                              /* the chord moved: queued, after what is being said */
        sp.chord = c;
        sp_n = 0;
        sp_cat(sanjo_mode() ? "Pad note " : "Chord ");
        sp_chord();
        ann_say(sp_buf, 0, 0);
    }
}

#ifdef PLAT_HOST
/* every page, knob value, help card, chord and message as a screen reader gets them (the "speakdump"
 * command): KIND <tab> the text sent (fm1-reader/tools/audit.mjs puts it in words with web/words/ and checks it) */
static void sp_print(const char *kind, const char *t) { printf("%s\t%s\n", kind, t); }
static void speak_dump(void)
{
    static const char *const MSG[][2] = {{"UPDATE MODE IN", "3.."}, {"UPDATE MODE", "CANCELLED"},
                                         {"NEXT CHORD", "ON THE BAR"}, {"NEXT CHORD", 0}, {"RESTING", 0},
                                         {"GROWING", 0}, {"FREEZE", "ON"}, {"FREEZE", "OFF"}, {"SAVED", 0}};
    static const char *const WARN[][2] = {{"THE ROOT STAYS", "(SETUP)"}, {"3 NOTES", "AT LEAST"},
                                          {"NOT SAVED", "FLASH ERROR"}};
    project_t keep = proj;
    uint8_t keep_view = ui.view, keep_help = ui.help, keep_dirty = ui.dirty, keep_play = sp_tp.playing;
    uint8_t keep_ext = en_ext, keep_frozen = en_frozen, keep_rest = en_pulse_rest;
    int v, i, x, lo, hi;
    char t[48];
    for (v = 0; v < NVIEWS; v++) {
        ui.view = (uint8_t)v;
        sp_page(0);
        sp_print("SCREEN", sp_buf);
        for (i = 0; i < 4; i++) {
            int k = view_knob(v, i);
            if (k == K_NONE) continue;
            knob_range(k, &lo, &hi);
            for (x = lo; x <= hi; x++) {
                if (k < P_NPARAMS)
                    proj.par[k] = (int16_t)x;
                else
                    proj.leds = (uint8_t)x;
                sp_n = 0;
                sp_knob(v, i);
                sp_print("KNOB", sp_buf);
            }
            proj = keep;
        }
    }
    for (x = 0; x < 8; x++) {                         /* WHERE: growing, resting, unsaved, a clock, frozen, custom */
        ui.view = (uint8_t)(x * 3 % NVIEWS);
        sp_tp.playing = (uint8_t)(x & 1);
        ui.dirty = (uint8_t)(x >> 1 & 1);
        en_ext = (uint8_t)(x == 3);
        en_frozen = (uint8_t)(x == 5);
        en_pulse_rest = (uint8_t)(x == 2);
        proj.pool = x == 6 ? 0xFFFu : x == 7 ? 0x91u : keep.pool;
        proj.par[P_ROOT] = (int16_t)(x * 5 % 12);
        sp_page(1);
        sp_print("WHERE", sp_buf);
        sp_garden();
        sp_print("WHERE", sp_buf);
    }
    proj = keep;
    ui.dirty = keep_dirty;
    sp_tp.playing = keep_play;
    en_ext = keep_ext;
    en_frozen = keep_frozen;
    en_pulse_rest = keep_rest;
    ui.view = keep_view;
    for (i = 0; i < NB; i++) {
        const char *l[HELP_LINES];
        if (!help_lines(i, l))
            continue;
        ui.help = (uint8_t)(i + 1);
        sp_help();
        sp_print("HELP", sp_buf);
    }
    ui.help = keep_help;
    for (x = 0; x < 12; x++)
        for (i = 0; i < (int)NCHORD_Q; i++) {
            sp_n = 0;
            sp_cat("Chord ");
            sp_chord_q(x, CHORD_Q[i][0]);
            sp_print("CHORD", sp_buf);
        }
    for (i = 0; i < (int)(sizeof MSG / sizeof MSG[0]); i++) {
        msg_text(MSG[i][0], MSG[i][1], t);
        sp_print("MSG", t);
    }
    for (i = 0; i < (int)(sizeof WARN / sizeof WARN[0]); i++) {
        msg_text(WARN[i][0], WARN[i][1], t);
        sp_print("WARN", t);
    }
    for (x = 0; x < 12; x++) {
        msg_text("ADDED", EN_NOTE_NAME[x], t);
        sp_print("MSG", t);
        msg_text("REMOVED", EN_NOTE_NAME[x], t);
        sp_print("MSG", t);
    }
    for (x = 0; x < EN_NMODES; x++) {
        msg_text("MODE", EN_MODE_NAME[x], t);
        sp_print("MSG", t);
    }
    sp_print("MSG", "TOUR ON " TOUR_HINT);
    sp_print("MSG", "TOUR SHUFFLE " TOUR_HINT);
    sp_print("MSG", "TOUR SINGLE " TOUR_HINT);
    sp_print("MSG", "DIM AFTER 5 MIN ON");
    sp_print("MSG", "DIM AFTER 5 MIN OFF");
    sp_print("WARN", "BATTERY LOW CONNECT USB");
    for (x = 0; x < 3; ++x) {
        msg_text("TOUR MODE", order_name[x], t);
        sp_print("MSG", t);
    }
    sp_print("MSG", "TOUR OFF");
    for (x = 30; x <= 120; x += 45) {
        char o[8];
        itoa_u((uint32_t)x, o);
        msg_text("TEMPO", o, t);
        sp_print("MSG", t);
    }
    for (x = 0; x < EN_NPIECES; x++) {
        project_piece(x);
        sp_piece_text();
        sp_print("MSG", sp_buf);
        msg_text("RESET", piece_name(proj.piece), t);
        sp_print("MSG", t);
    }
    proj = keep;
    sp_print("MSG", "Tempo EXT");
    sp_print("MSG", "Tempo 72");
    for (x = 0; x <= 4; x++)                          /* the battery, at the end of WHERE's first part */
        sp_print("WHERE", batt_words(x));
}
#endif

void ui_init(void)
{
    memset(&ui, 0, sizeof ui);
#ifdef SANJO_SPEAKER
    memset(&speaker, 0, sizeof speaker);
#endif
    ui.touched = -1;
    ui.chime_serial = en_chime_hit;
    ui.title_active = title_pending;
    title_pending = 0;
    ui.title_start = plat_ms();
    ui.idle_since = ui.title_start;
    lcd_fill(0, 0, 240, 240, ui.title_active ? 0 : K_BG);
    ui.tour = 1;
    ui.tour_tick = plat_ms();
    ui.take_rng = plat_master() ^ plat_ticks24();
    ui.shuffle_rng = performance_seed();
    if (!en_playing && proj.order == TOUR_SHUFFLE) {
        int first = (int)((ui.shuffle_rng >> 8) % EN_NPIECES);
#ifdef PLAT_HOST
        /* Scripted encoder and migration fixtures start at a known slot. */
        if (getenv("SANJO_KEEP_START") || getenv("SANJO_REFERENCE"))
            first = en_index(proj.piece);
#endif
        if (first != en_index(proj.piece)) {
            project_piece(first);
            project_apply();
        }
    }
#ifdef PLAT_HOST
    /* Fixed-timing screenshots use the original opening. */
    if (!getenv("SANJO_REFERENCE"))
#endif
        en_seed(performance_seed());
    if (!en_playing)
        en_play(1);                              /* it grows from the start */
    sp_tp.playing = 1;
    sp_tp.play_t = plat_ms();
}

void ui_frame(void)
{
    input();
#ifdef SANJO_SPEAKER
    if (plat_bta_lost() == PLAT_BTA_LOST_STREAMING && !speaker.open)
        say("BT DISCONNECTED", "FM-1 OUTPUT");
#endif
    if (en_asleep) {
        ui.sleep = ui.tour = ui.visited = 0;
        ui.tour_ms = 0;
    }
    tour_update();
    autosave();
    uint32_t now = plat_ms();
    if (ui.btn || ui.keys || (int32_t)(ui.act_t - ui.idle_since) > 0 ||
        (int32_t)(ui.turn_t - ui.idle_since) > 0) ui.idle_since = now;
    int battery = batt();
    if (battery > 0) ui.low_warned = 0;
    if (battery == 0 && !ui.low_warned && !ui.title_active && !ui.cover &&
        !ui.help && now >= ui.msg_until) {
        ui.low_warned = 1;
        ui.idle_since = now;
        warn("BATTERY LOW", "CONNECT USB");
    }
    int dim = en_asleep || (proj.dim && now - ui.idle_since >= 300000u);
    if (dim != ui.dimmed) {
        ui.dimmed = (uint8_t)dim;
        memset(ui.sig, 0, sizeof ui.sig);
        if (ui.cover) ui.title_level = 0;
        ui.frame = 0;
    }
    /* Age attacks even while the title or a help card covers the landscape. */
    uint32_t event=en_attack;
    if (event!=ui.attack) {
        ui.attack=event;
        ui.hit_ms=plat_ms();
        ui.voice=event&65535u;
    }
    uint32_t chime = en_chime_hit;
    if (ui.chime_serial != chime) {
        ui.chime_serial = chime;
        ui.chime_ms = now;
        ui.chime_live = 1;
    }
    if (ui.chime_live && (now-ui.chime_ms >= 1600 || !en_playing ||
        (now-ui.chime_ms >= 420 && (int32_t)(ui.hit_ms-ui.chime_ms)>0)))
        ui.chime_live = 0;
    if (ui.transition && now-ui.transition_ms >= 1280) ui.transition = 0;
    if (en_playing && !en_frozen && !ui.dimmed) ui.motion_ms += now-ui.motion_tick;
    ui.motion_tick = now;
#ifdef SANJO_SPEAKER
    if (speaker.open) {
        speaker_screen();
        leds();
        ann_tick(now);
        ui.frame++;
        return;
    }
#endif
    if (!title_draw()) {
        int full=full_art() && !ui.help;
        if (full!=ui.full) {
            ui.full=full;
            ui.sig[0]=ui.sig[1]=0;
        }
        if (!full) draw_header();
        draw_main();
        draw_knobs();
    }
    leds();
    speak();
    ann_tick(plat_ms());
    ui.frame++;
}

void ui_input_only(void) { input(); }
