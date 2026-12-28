/* SPDX-License-Identifier: MPL-2.0
 * The six scores share the temple voices. No second synth runs during rests.
 * Each event specifies a scale degree; resolve pitch after live pool edits. */
static void collection_tick(int base, int space)
{
    int i = temple.pos;
    int rest = space / 5;
    int step = par[P_JANGDAN] == 1 ? 3 : par[P_JANGDAN] == 3 ? 1 : 2;
    temple.clearing = 0;
    temple.stage = SAN_BREATH;
    switch (score) {
    case EN_MOON: {
        /* The answer engine plays a short roll. Let the long string bend
         * alone before beginning the next ornament. */
        if (!i) {
            temple.rhythm = par[P_JANGDAN];
            temple.form = WIND_FULL;
            silk_answer(base + ((temple.phrase & 1u) ? 12 : 0));
            temple.wait = temple.response ? temple.answer_wait : 5 + step;
            if (!temple.response) temple.pos = 1;
            return;
        }
        int landing = temple_note(temple.phrase & 1u ? 0 : 2, base - 12);
        gayageum_pick(landing, .93f);
        temple.wait = 7 + rest + irand(6);
        break;
    }
    case EN_RAIN: {
        static const uint8_t line[] = {0, 3, 2, 1, 0};
        float shower = temple.yard.flow;
        int d = line[i];
        if (i == 1 && frand() < evolve) d = 4;
        d = contour_degree(d, i, 5);
        gayageum_pick(temple_note(d, base - 12), i == 0 ? .98f : .67f + .18f * frand());
        temple.wait = step + irand(4) + (int)(shower * 6);
        if (i < 4 && !(i == 2 && shower > .62f)) { temple.pos++; return; }
        temple.wait += rest + 4;
        temple.clearing = shower > .55f;
        break;
    }
    case EN_PALACE: {
        /* The stone answers a bronze bell across two unequal spans. */
        static const uint8_t degrees[] = {0,3,2,4,3,0};
        static const uint8_t beats[] = {5,3,4,3,6,5};
        temple.degree = degrees[i];
        if (i == 3 && frand() < evolve) temple.degree = 2;
        temple.degree = contour_degree(temple.degree, i, 6);
        if (!(i & 1)) remember_call(temple.degree, beats[i] * step);
        else if (i != 5) temple.degree = answer_degree(temple.degree, 0);
        jing_strike(i & 1 ? .76f : .92f);
        temple.wait = breath_length(beats[i] * step, i) - 1;
        if (i < 5) { temple.pos++; return; }
        temple.wait += rest;
        break;
    }
    case EN_SEA: {
        static const uint8_t fall[] = {0,3,2,1,0};
        if (i == 5) {
            temple.clearing = 1;
            temple.wait = 4 + rest;
            break;
        }
        int d = fall[i];
        if (i == 1 && frand() < evolve) d = 4;
        d = contour_degree(d, i, 5);
        bass_to((par[P_ROOT] + steps[d % nsteps]) % 12);
        temple.wait = (i == 4 ? 10 : 6) * step + irand(5);
        if (i == 1 || i == 4) {
            if (take.active && par[P_BARAM] && par[P_STREAM] &&
                temple.yard.sea_phase < 131072u)
                temple.wait += 4;
            else ajaeng_cue(0);
        }
        temple.pos++;
        return;
    }
    case EN_SNOW:
        if (!i) {
            eave_strike(&temple.yard, take.active ? .29f + .16f * temple.yard.gust : .41f);
            temple.yard.rest = 4900;
            temple.pos = 1;
            temple.wait = 9 + rest + irand(9);
            return;
        }
        gayageum_pick(temple_note((temple.phrase & 1u) ? 0 : 2 + irand(2), base - 12), .84f);
        temple.wait = 15 + 2 * rest + irand(16);
        break;
    case EN_RIVER: {
        static const uint8_t notes[] = {0,2,3,4,3,2, 3,4,3,2,1,0};
        static const uint8_t beats[] = {3,1,2,3,1,2};
        if (i == 6 || i == 13) {
            temple_release();
            if (par[P_BELLS]) gayageum_pick(temple_note(i == 6 ? 2 : 0, base - 12), .63f);
            temple.wait = i == 6 ? 1 + rest / 3 : 3 + rest;
            if (i == 6) { temple.pos++; return; }
            break;
        }
        int j = i > 6 ? i - 1 : i;
        int length = breath_length(beats[j % 6] * step, j);
        int d = notes[j];
        if (j == 3 && frand() < evolve) d = 5;
        d = contour_degree(d, j % 6, 6);
        if (j < 6) remember_call(d, length);
        else if (j < 9) d = answer_degree(d, j - 6);
        if (j >= 6 && take.long_call && take.reply && length > 2) --length;
        daegeum_note(temple_note(d, base), length);
        temple.flute.gate *= j % 3 ? .79f : .96f;
        temple.wait = length - 1;
        temple.pos++;
        return;
    }
    }
    temple.pos = 0;
    temple.phrase++;
    if (tour_request == TOUR_ARM) tour_request = TOUR_FORCE;
}
