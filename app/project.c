/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Charles Vestal */
/* AMB-1 project: one flash object (OBJ_PROJ). A project of another format, or none, gives the
 * defaults. Part of the unity build, after app.h.
 *
 * The pieces (their recipes are the engine's, en_piece): each keeps its own settings as you leave it;
 * Tune and MIDI out are global. */
project_t proj;

const char *piece_name(int i) { return en_piece_name(i); }

static int global_par(int p) { return p == P_TUNE || p == P_MIDI; }

static void recipe(int i, slot_t *s) { en_piece(i, s->par, &s->pool); }

static void take(const slot_t *s)                /* a piece's settings into play, the globals kept */
{
    int p;
    for (p = 0; p < P_NPARAMS; p++)
        if (!global_par(p))
            proj.par[p] = s->par[p];
    proj.pool = s->pool;
}

static void keep(void)                           /* the piece playing, into its slot */
{
    int p;
    for (p = 0; p < P_NPARAMS; p++)
        proj.slot[proj.piece].par[p] = proj.par[p];
    proj.slot[proj.piece].pool = proj.pool;
}

void project_defaults(void)
{
    int i;
    memset(&proj, 0, sizeof proj);
    proj.magic = PROJ_MAGIC;
    proj.format = PROJ_FORMAT;
    for (i = 0; i < NPIECES; i++)
        recipe(i, &proj.slot[i]);
    for (i = 0; i < P_NPARAMS; i++)
        proj.par[i] = en_param_info(i)->def;
    take(&proj.slot[0]);
    proj.leds = 1;
}

static int pool_ok(uint32_t p)                   /* the root and at least two more notes */
{
    int n = 0, i;
    for (i = 0; i < 12; i++)
        n += (int)(p >> i & 1u);
    return (p & 1u) && !(p >> 12) && n >= 3;
}

static int pars_ok(const int16_t *par)
{
    int i;
    for (i = 0; i < P_NPARAMS; i++) {
        const en_param_t *p = en_param_info(i);
        if (par[i] < p->lo || par[i] > p->hi)
            return 0;
    }
    return 1;
}

static int project_valid(void)                  /* an older format: the recipes again */
{
    int i;
    if (proj.magic != PROJ_MAGIC || !pool_ok(proj.pool) || !pars_ok(proj.par))
        return 0;
    if (proj.format != PROJ_FORMAT || proj.piece >= NPIECES)
        return 0;
    for (i = 0; i < NPIECES; i++)
        if (!pool_ok(proj.slot[i].pool) || !pars_ok(proj.slot[i].par))
            return 0;
    return 1;
}

/* Old records have exactly eight slots, even after new pieces are added. */
#define OLD_PIECES 8
/* format 3 (0.9 before the layer pages): 23 settings a piece. Carried over: each piece's own, the
 * new ones from its recipe */
#define V3_NPARAMS (P_PADTONE + 1)
typedef struct {
    int16_t par[V3_NPARAMS];
    uint16_t pool;
} slot_v3_t;
typedef struct {
    uint32_t magic, format;
    int16_t par[V3_NPARAMS];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_v3_t slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v3_t;

static void from_v3(const project_v3_t *o)
{
    slot_t r;
    int i, p;
    project_defaults();
    proj.format = PROJ_FORMAT;
    proj.pool = o->pool;
    proj.leds = o->leds;
    proj.piece = o->piece < OLD_PIECES ? o->piece : 0;
    for (i = 0; i < OLD_PIECES; i++) {
        recipe(i, &r);
        for (p = 0; p < P_NPARAMS; p++)
            proj.slot[i].par[p] = p < V3_NPARAMS ? o->slot[i].par[p] : r.par[p];
        proj.slot[i].pool = o->slot[i].pool;
    }
    recipe(proj.piece, &r);
    for (p = 0; p < P_NPARAMS; p++)
        proj.par[p] = p < V3_NPARAMS ? o->par[p] : r.par[p];
}

/* SANJO-1 v0.1.0 and AMB-1 format 4 had 28 parameters per slot. */
#define V4_NPARAMS 28
typedef struct {
    int16_t par[V4_NPARAMS];
    uint16_t pool;
} slot_v4_t;
typedef struct {
    uint32_t magic, format;
    int16_t par[V4_NPARAMS];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_v4_t slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v4_t;

static void from_v4(const project_v4_t *o)
{
    project_defaults();
    proj.piece = o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    for (int i = 0; i < OLD_PIECES; i++) {
        memcpy(proj.slot[i].par, o->slot[i].par, sizeof o->slot[i].par);
        proj.slot[i].pool = o->slot[i].pool;
    }
}

/* v0.2 through v0.3.5 kept Sigimsae in slot 28. */
#define V5_NPARAMS 29
typedef struct {
    int16_t par[V5_NPARAMS];
    uint16_t pool;
} slot_v5_t;
typedef struct {
    uint32_t magic, format;
    int16_t par[V5_NPARAMS];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_v5_t slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v5_t;

static void from_v5(const project_v5_t *o)
{
    project_defaults();
    proj.piece = o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    for (int i = 0; i < OLD_PIECES; i++) {
        memcpy(proj.slot[i].par, o->slot[i].par, sizeof o->slot[i].par);
        proj.slot[i].pool = o->slot[i].pool;
    }
}

/* Through v0.5.0 the last parameter was Baram. */
#define V6_NPARAMS 32
typedef struct {
    int16_t par[V6_NPARAMS];
    uint16_t pool;
} slot_v6_t;
typedef struct {
    uint32_t magic, format;
    int16_t par[V6_NPARAMS];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_v6_t slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v6_t;

static void from_v6(const project_v6_t *o)
{
    project_defaults();
    proj.piece = o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    for (int i = 0; i < OLD_PIECES; i++) {
        memcpy(proj.slot[i].par, o->slot[i].par, sizeof o->slot[i].par);
        proj.slot[i].pool = o->slot[i].pool;
    }
}

/* v0.5.1 saved the three Nature levels. */
#define V7_NPARAMS 35
typedef struct {
    int16_t par[V7_NPARAMS];
    uint16_t pool;
} slot_v7_t;
typedef struct {
    uint32_t magic, format;
    int16_t par[V7_NPARAMS];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_v7_t slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v7_t;

static void from_v7(const project_v7_t *o)
{
    project_defaults();
    proj.piece = o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    for (int i = 0; i < OLD_PIECES; i++) {
        memcpy(proj.slot[i].par, o->slot[i].par, sizeof o->slot[i].par);
        proj.slot[i].pool = o->slot[i].pool;
    }
}

/* Format 8 has the same parameter layout, followed by 16 reserved bytes. */
typedef struct {
    uint32_t magic, format;
    int16_t par[39];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    struct { int16_t par[39]; uint16_t pool; } slot[OLD_PIECES];
    uint8_t rsv[16];
} project_v8_t;

static void from_v8(const project_v8_t *o)
{
    project_defaults();
    proj.piece = o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    for (int i = 0; i < OLD_PIECES; i++) {
        memcpy(proj.slot[i].par, o->slot[i].par, sizeof o->slot[i].par);
        proj.slot[i].pool = o->slot[i].pool;
    }
}

/* v9 used slot 8 for Seoul. Keep both the live settings and the saved slots. */
typedef struct {
    uint32_t magic, format;
    int16_t par[39];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_t slot[9];
    uint8_t rsv[16];
} project_v9_t;

static void from_v9(const project_v9_t *o)
{
    project_defaults();
    proj.piece = o->piece == 8 ? EN_SEOUL : o->piece;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    memcpy(proj.slot, o->slot, 8 * sizeof(slot_t));
    proj.slot[EN_SEOUL] = o->slot[8];
}

/* Format 10 (0.8.2) left Bamboo and Seoul at indices 8 and 9. */
typedef struct {
    uint32_t magic, format;
    int16_t par[39];
    uint16_t pool;
    uint8_t leds, piece, rsv0[2];
    slot_t slot[10];
    uint8_t rsv[16];
} project_v10_t;

static void from_v10(const project_v10_t *o)
{
    project_defaults();
    proj.piece = o->piece < 8 ? o->piece : o->piece == 8 ? EN_BAMBOO : EN_SEOUL;
    proj.leds = o->leds;
    proj.pool = o->pool;
    memcpy(proj.par, o->par, sizeof o->par);
    memcpy(proj.slot, o->slot, 8 * sizeof(slot_t));
    proj.slot[EN_BAMBOO] = o->slot[8];
    proj.slot[EN_SEOUL] = o->slot[9];
}

/* Update only known factory pairs from the first 0.9.7 build or the
 * earlier bowed Sea/Seoul. Never write flash just to migrate a recipe. */
static void neoul_recipe(int piece, int16_t *p)
{
    static const uint8_t old_level[EN_NPIECES] = {35,0,0,71,52,0,0,0,36};
    int i = en_index(piece);
    if (p[P_BOW] != (piece == EN_PALACE ? LOW_SAENG : LOW_AJAENG) ||
        p[P_BASS] != old_level[i]) return;
    slot_t current;
    recipe(piece, &current);
    p[P_BOW] = current.par[P_BOW];
    p[P_BASS] = current.par[P_BASS];
}

/* Upgrade only a complete factory recipe. Preserve edited slots, even
 * if an individual control still happens to match the old default. */
static void refresh_score(int piece, int16_t *p, uint16_t mask)
{
    slot_t now;
    recipe(piece, &now);
    if (mask != now.pool) return;
    int river = piece == EN_RIVER;
    int tempo = river && !proj.rsv[1] && p[P_TEMPO] == 84;
    int level = river && !proj.rsv[2] && p[P_BELLS] == 19;
    int old_pad = piece == EN_PALACE ? 26 : piece == EN_MOON ? 24 : 51;
    int wind = !river && ((!proj.rsv[1] && piece != EN_SEOUL && p[P_PAD] == 0)
                          || (!proj.rsv[3] && p[P_PAD] == old_pad));
    if (!tempo && !level && !wind) return;
    for (int j = 0; j < P_NPARAMS; ++j) {
        if ((tempo && j == P_TEMPO) || (level && j == P_BELLS) || (wind && j == P_PAD)) continue;
        if (!global_par(j) && p[j] != now.par[j]) return;
    }
    if (tempo) p[P_TEMPO] = now.par[P_TEMPO];
    if (level) p[P_BELLS] = now.par[P_BELLS];
    if (wind) p[P_PAD] = now.par[P_PAD];
}

/* Older ALGORITHM settings could also switch the renderer back to AMB-1.
 * Keep the user's root and edits. Replace only an unedited legacy scale. */
static void restore_landscape(int piece, int16_t *p, uint16_t *pool)
{
    p[P_PADTONE] = 2;
    if (p[P_MODE] < MODE_PYEONGJO) {
        slot_t factory;
        recipe(piece, &factory);
        if (*pool == EN_MODE_POOL[p[P_MODE]]) *pool = factory.pool;
        p[P_MODE] = factory.par[P_MODE];
    }
}

int project_load(void)
{
    static union {
        project_t now;
        project_v3_t v3;
        project_v4_t v4;
        project_v5_t v5;
        project_v6_t v6;
        project_v7_t v7;
        project_v8_t v8;
        project_v9_t v9;
        project_v10_t v10;
    } buf;
    int n;
    memset(&buf, 0, sizeof buf);
    n = plat_store_load(OBJ_PROJ, &buf, sizeof buf);
    if (n >= (int)sizeof buf.v10 && buf.now.magic == PROJ_MAGIC && buf.now.format == 10u && buf.v10.piece < 10)
        from_v10(&buf.v10);
    else if (n >= (int)sizeof buf.v9 && buf.now.magic == PROJ_MAGIC && buf.now.format == 9u && buf.v9.piece < 9)
        from_v9(&buf.v9);
    else if (n >= (int)sizeof buf.v8 && buf.now.magic == PROJ_MAGIC && buf.now.format == 8u &&
        buf.v8.piece < OLD_PIECES)
        from_v8(&buf.v8);
    else if (n >= (int)sizeof buf.v7 && buf.now.magic == PROJ_MAGIC && buf.now.format == 7u)
        from_v7(&buf.v7);
    else if (n >= (int)sizeof buf.v6 && buf.now.magic == PROJ_MAGIC && buf.now.format == 6u)
        from_v6(&buf.v6);
    else if (n >= (int)sizeof buf.v5 && buf.now.magic == PROJ_MAGIC && buf.now.format == 5u)
        from_v5(&buf.v5);
    else if (n >= (int)sizeof buf.v4 && buf.now.magic == PROJ_MAGIC && buf.now.format == 4u)
        from_v4(&buf.v4);
    else if (n >= 8 && buf.now.magic == PROJ_MAGIC && buf.now.format == 3u)
        from_v3(&buf.v3);
    else
        proj = buf.now;
    if (n >= 8 && project_valid()) {
        if (proj.order > 2) proj.order = 0;
        if (proj.dim > 1) proj.dim = 0;
        /* A removed preset cannot become the live score on reboot. */
        if (proj.piece && proj.piece < EN_RIVER) {
            proj.piece = 0;
            take(&proj.slot[0]);
        }
        for (int i=0; i<EN_NPIECES; ++i) {
            int id=en_slot(i);
            restore_landscape(id, proj.slot[id].par, &proj.slot[id].pool);
        }
        restore_landscape(proj.piece, proj.par, &proj.pool);
        if (!proj.rsv[0]) {
            for (int i = 0; i < EN_NPIECES; ++i) {
                int piece = en_slot(i);
                neoul_recipe(piece, proj.slot[piece].par);
            }
            neoul_recipe(proj.piece, proj.par);
        }
        if (!proj.rsv[1] || !proj.rsv[2] || !proj.rsv[3]) {
            const int changed[] = {EN_RIVER, EN_PALACE, EN_MOON, EN_SEOUL};
            for (unsigned i = 0; i < sizeof changed / sizeof changed[0]; ++i) {
                int piece = changed[i];
                refresh_score(piece, proj.slot[piece].par, proj.slot[piece].pool);
                if (piece == proj.piece) refresh_score(piece, proj.par, proj.pool);
            }
        }
        return 0;
    }
    project_defaults();
    return -1;
}

int project_save(void)
{
    keep();
    proj.rsv[4] = 1; /* An explicit ORDER now overrides the shuffle default. */
    proj.rsv[3] = 1; /* Preserve subsequent wind mix edits. */
    proj.rsv[2] = 1; /* An explicit River level of 19 now belongs to the player. */
    proj.rsv[1] = 1;
    proj.rsv[0] = 1; /* Preserve subsequent explicit Low choices, even at legacy levels. */
    return plat_store_save(OBJ_PROJ, &proj, sizeof proj);
}

void project_piece(int i)
{
    keep();
    proj.piece = (uint8_t)en_slot((i % EN_NPIECES + EN_NPIECES) % EN_NPIECES);
    take(&proj.slot[proj.piece]);
}

void project_piece_reset(void)
{
    slot_t s;
    recipe(proj.piece, &s);
    take(&s);
}

void project_apply(void)
{
    int i;
    en_score(proj.piece);
    for (i = 0; i < P_NPARAMS; i++)
        en_set(i, proj.par[i]);
    en_pool(proj.pool);
}
