/* SPDX-License-Identifier: MPL-2.0
 * Boot-local diagnostic counters. Only the audio ISR writes render stats.
 * The caller computes percentages from raw ticks, never in the ISR. */
#pragma once
static volatile uint32_t diag_blocks, diag_lo, diag_hi, diag_max, diag_late;
static uint32_t diag_start, diag_session;

static void diag_init(void)
{
    diag_turns = diag_tour_ms = 0;
    diag_blocks = diag_lo = diag_hi = diag_max = diag_late = 0;
    diag_start = plat_ms();
    diag_session = plat_ticks24(); /* a hint, not a unique identifier */
}

static void diag_render(uint32_t ticks, uint32_t n)
{
    /* Only complete FM-1 blocks, not partial renders in the simulator. */
    if (n != APP_BLOCK) return;
    uint32_t low = diag_lo + ticks;
    if (low < ticks) ++diag_hi;
    diag_lo = low;
    if (ticks > diag_max) diag_max = ticks;
    if (ticks > APP_BLOCK * 240000u / 441u) ++diag_late;
    ++diag_blocks;
}

/* Non-commercial USB SysEx: 7D 'S' 'J' version 1, request 1 / reply 2.
 * Five low-first 7-bit digits per uint32. Never wait for the host. */
int app_sysex(const uint8_t *p, uint32_t n)
{
    if (n != 5 || p[0]!=0x7d || p[1]!=0x53 || p[2]!=0x4a || p[3]!=1 || p[4]!=1) return 0;
    uint32_t blocks, lo, hi, peak, late;
    do {
        blocks = diag_blocks;
        lo = diag_lo;
        hi = diag_hi;
        peak = diag_max;
        late = diag_late;
    } while (blocks != diag_blocks);
    const uint32_t data[] = {
        diag_session, plat_ms()-diag_start, diag_tour_ms, diag_turns, blocks,
        lo, hi, peak, late, plat_xruns(), en_output_faults(), plat_cpu_pct(),
        en_index(proj.piece), ui.tour, proj.order, en_playing, en_frozen
    };
    uint8_t msg[7+5*(sizeof data/sizeof data[0])] = {0xf0,0x7d,0x53,0x4a,1,2};
    unsigned j = 6;
    for (unsigned i=0; i<sizeof data/sizeof data[0]; ++i)
        for (unsigned shift=0; shift<32; shift+=7)
            msg[j++] = (data[i] >> shift) & 127u;
    msg[j] = 0xf7;
    if (plat_sysex_room() >= sizeof msg) plat_sysex_send(msg, sizeof msg);
    return 1;
}
