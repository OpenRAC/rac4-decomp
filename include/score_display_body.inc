/* Shared SCORE wrapper body. Each program supplies the typed accessors
 * above the wrapper so SN GCC can inline the accesses and calls. */
    s32 mode = D_0021DFE8->game_mode;
    Opts *o;
    s32 i, j, next;
    s32 b, c, cj, cnext, d, e;
    f32 sum;
    s32 total;

    if (score_state()->time_limit == -1) {
        score_set_time(-1);
    } else {
        score_set_time(score_time_remaining(score_state()));
    }
    o = D_0021DFF0;
    if (o->x1D != 0 || mode == 3) {
        if (o->team_play != 0) {
            Grid *g = &D_00172963;
            for (i = 0; i < 10; i = next) {
                j = 0;
                sum = 0.0f;
                next = i + 1;
                for (; j < 10; j++) {
                    if ((D_0021DFE8->x104[j] != 0xFF && D_0021DFE8->slot_teams[j] == i) ||
                        (g->e[j].b != 0 && D_00172963.x[j] == i)) {
                        sum += score_state()->slot_points[j];
                    }
                }
                score_set_points(i, (s32)sum);
            }
        } else {
            for (b = 0; b < 10; b++) {
                if (D_0021DFE8->x104[b] != 0xFF && score_players()[b] != NULL) {
                    score_set_points(score_players()[b]->team,
                                     score_slot_points(score_state(), b));
                }
            }
        }
    } else if (o->x19 != 0 || mode == 2 || mode == 4) {
        if (D_0021DFF0->team_play != 0 && D_0021DFF0->x32 == 0) {
            Grid *g2 = &D_00172963;
            for (c = 0; c < 10; c = cnext) {
                total = 0;
                cj = 0;
                cnext = c + 1;
                for (; cj < 10; cj++) {
                    if ((D_0021DFE8->x104[cj] != 0xFF && D_0021DFE8->slot_teams[cj] == c) ||
                        (g2->e[cj].b != 0 && D_00172963.x[cj] == c)) {
                        total += score_lookup(cj);
                    }
                }
                score_set_points(c, total);
            }
        } else {
            for (d = 0; d < 10; d++) {
                if (D_0021DFE8->x104[d] != 0xFF && score_players()[d] != NULL) {
                    score_set_points(score_player_team(score_players()[d]),
                                     score_lookup(d));
                }
            }
        }
    } else if (o->x1A != 0 || mode == 1) {
        for (e = 0; e < 10; e++) {
            score_set_points(e, score_output()[e]);
        }
    }
