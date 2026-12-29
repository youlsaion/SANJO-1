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
    int part = take.section;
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
        /* An occasional flute response after the whole roll has died. */
        if (take.active && par[P_PAD] && (part == 2 || part == 3) &&
            (temple.phrase % 3u == 1 || part == 3) && i < 4) {
            static const uint8_t echo[][3] = {{3,2,0},{4,3,2},{2,3,0}};
            int d = echo[temple.phrase % 3][i-1];
            int len = i == 3 ? 12 : i == 1 ? 7 : 3;
            daegeum_note(temple_note(d, base), len);
            temple.pos++;
            temple.wait = len - 1;
            return;
        }
        if (i == 4) temple_release();
        int landing = temple_note(temple.phrase & 1u ? 0 : 2, base - 12);
        gayageum_pick(landing, .93f);
        temple.wait = 7 + rest + irand(6);
        if (take.active) {
            static const int tail[] = {7,1,10,3,24};
            temple.wait += tail[part] + choose(8);
        }
        break;
    }
    case EN_RAIN: {
        static const uint8_t line[][5] = {
            {0,3,2,1,0}, {2,4,3,2,0}, {3,2,0,1,0}, {0,2,4,2,0}, {2,1,0,1,0}
        };
        float shower = temple.yard.flow;
        int d = line[part][i];
        if (i == 1 && frand() < evolve) d = 4;
        d = contour_degree(d, i, 5);
        gayageum_pick(temple_note(d, base - 12), i == 0 ? .98f : .67f + .18f * frand());
        temple.wait = step + irand(4) + (int)(shower * 6);
        if (i < 4 && !(i == 2 && (shower > .62f || part == 4))) { temple.pos++; return; }
        temple.wait += rest + 4;
        if (take.active) temple.wait += (part == 2 ? 30 : part == 4 ? 16 : 0) + choose(10);
        temple.clearing = shower > .55f;
        break;
    }
    case EN_PALACE: {
        /* The stone answers a bronze bell across two unequal spans. */
        static const uint8_t degrees[][6] = {
            {0,3,2,4,3,0}, {2,0,3,2,4,0}, {0,2,4,3,2,0},
            {3,4,5,4,2,0}, {3,2,0,2,1,0}
        };
        static const uint8_t beats[] = {5,3,4,3,6,5};
        temple.degree = degrees[part][i];
        if (i == 3 && frand() < evolve) temple.degree = 2;
        temple.degree = contour_degree(temple.degree, i, 6);
        if (!(i & 1)) remember_call(temple.degree, beats[i] * step);
        else if (i != 5) temple.degree = answer_degree(temple.degree, 0);
        if (par[P_PAD] && (part == 2 || part == 3) && i >= 2 && i <= 4) {
            daegeum_note(temple_note(temple.degree, base), beats[i]*step);
            if (part == 3 && i == 2) jing_strike(.64f);
        } else {
            if (i == 5) temple_release();
            jing_strike(i & 1 ? .76f : .92f);
        }
        temple.wait = breath_length(beats[i] * step, i) - 1;
        if (take.active && (part == 0 || part == 4)) temple.wait += 6 + choose(10);
        if (i < (part == 4 ? 2 : 5)) { temple.pos++; return; }
        temple.wait += rest;
        break;
    }
    case EN_SEA: {
        static const uint8_t fall[][5] = {
            {0,3,2,1,0}, {2,4,3,2,0}, {0,1,3,4,2}, {3,2,3,1,0}, {2,1,0,2,0}
        };
        if (i == 5) {
            temple.clearing = 1;
            temple.wait = 4 + rest;
            if (take.active) {
                static const int fog[] = {8,2,24,4,35};
                temple.wait += fog[part] + choose(10);
            }
            break;
        }
        int d = fall[part][i];
        if (i == 1 && frand() < evolve) d = 4;
        d = contour_degree(d, i, 5);
        bass_to((par[P_ROOT] + steps[d % nsteps]) % 12);
        temple.wait = (i == 4 ? 10 : 6) * step + irand(5);
        if (take.active) {
            if ((part == 2 && i == 1) || (part == 4 && (i == 0 || i == 3)))
                temple.clearing = 1;
            else if (part == 1 || part == 3) temple.wait += 5 + choose(6);
        }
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
        if (take.active && !i && (part == 1 || part == 4) && (temple.phrase & 1u)) {
            temple.clearing = 1;
            temple.wait = 31 + 2*rest + choose(20);
            break;
        }
        if (!i) {
            eave_strike(&temple.yard, take.active ? .29f + .16f * temple.yard.gust : .41f);
            temple.yard.rest = 4900;
            temple.pos = 1;
            temple.wait = 9 + rest + irand(9);
            return;
        }
        if (take.active && part == 3 && i == 1) {
            gayageum_pick(temple_note(4, base-12), .52f);
            temple.wait = 4 + choose(6);
            temple.pos++;
            return;
        }
        gayageum_pick(temple_note((temple.phrase & 1u) ? 0 : 2 + irand(2), base - 12), .84f);
        temple.wait = 15 + 2 * rest + irand(16) + (part == 4 ? 24 : 0);
        break;
    case EN_RIVER: {
        // Instrument in tens, degree in units. 30 means rest.
        static const unsigned char line[][8][2]={
         {{0,11},{2,5},{3,13},{30,9}},
         {{4,8},{3,3},{2,6},{0,12},{30,14}},
         {{20,5},{23,3},{22,9},{20,10},{30,6}},
         {{22,6},{24,2},{25,8},{23,6},{22,10},{30,8}},
         {{13,7},{14,3},{13,6},{12,10},{30,11}},
         {{2,5},{4,8},{30,9},{14,6},{13,4},{12,10},{30,6}},
         {{20,4},{22,2},{23,6},{5,9},{4,3},{3,8},{30,9}},
         {{15,8},{14,4},{13,5},{30,6},{23,4},{20,9},{30,12}},
         {{3,12},{2,6},{0,15},{30,18}},
         {{20,11},{22,6},{20,15},{30,23}},
         {{2,14},{30,17},{20,10},{30,18}},
         {{23,4},{22,4},{20,12},{30,9},{0,12},{30,10}}
        };
        static const int bank[5][5]={{0,1,10,0,2},{2,3,11,3,1},{4,5,7,4,8},{6,7,5,3,6},{8,9,10,8,11}};
        /* The score is latched at its first note. The two most recent
         * rows are excluded, including across minute boundaries. */
        int section = take.active ? take.section : (int)(temple.phrase % 5);
        if (!i) {
            int pick = choose(5), row = 0;
            for (int n=0; n<5; ++n) {
                row = bank[section][(pick+n)%5];
                if (row != temple.river_row && row != temple.river_prev) break;
            }
            if (!temple.phrase) row = 0;
            temple.river_prev = temple.river_row;
            temple.river_row = row;
        }
        const unsigned char (*phrase)[2] = line[temple.river_row];
        int role = phrase[i][0]/10, degree = phrase[i][0]%10;
        int len = breath_length(phrase[i][1], i);
        if (step != 2) len = (len * step + 1) / 2;
        temple.wait = len - 1;
        if (role == 3) {
            temple_release();
            temple.wait += rest + choose(8);
            temple.clearing = section == 4 || choose(3) == 0;
        } else if (role == 2) {
            if (par[P_BELLS]) gayageum_pick(temple_note(degree, base-12), .63f+.22f*frand());
        } else {
            temple.river_answer = role;
            daegeum_note(temple_note(degree, base), len);
            temple.flute.gate *= .91f;
        }
        if (i < 7 && phrase[i+1][1]) { temple.pos++; return; }
        break;
    }
    }
    temple.pos = 0;
    temple.phrase++;
    if (tour_request == TOUR_ARM) tour_request = TOUR_FORCE;
}
