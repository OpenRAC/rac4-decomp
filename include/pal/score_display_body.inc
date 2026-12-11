/* Included inside an entry that selects its score tables and display callbacks. */
    s32 mode = D_0021E070->x1A9;
    Opts *o;
    s32 i, j, n, next;
    s32 b, c, cj, cnext, d, e;
    f32 sum;
    s32 total;

    if (PAL_SCORE_STATE.x0 == -1) {
        PAL_SCORE_TIME_FN(-1);
    } else {
        n = PAL_SCORE_STATE.x0 - (D_001723F8[0] - PAL_SCORE_STATE.x4);
        if (n < 0) {
            n = 0;
        }
        PAL_SCORE_TIME_FN(n);
    }
    o = D_0021E078;
    if (o->x1D != 0 || mode == 3) {
        if (o->x22 != 0) {
            Grid *g = &D_001729E3;
            for (i = 0; i < 10; i = next) {
                j = 0;
                sum = 0.0f;
                next = i + 1;
                for (; j < 10; j++) {
                    if ((D_0021E070->x104[j] != 0xFF && D_0021E070->xFA[j] == i) ||
                        (g->e[j].b != 0 && D_001729E3.x[j] == i)) {
                        sum += PAL_SCORE_STATE.x4CC[j];
                    }
                }
                PAL_SCORE_VALUE_FN(i, (s32)sum);
            }
        } else {
            for (b = 0; b < 10; b++) {
                if (D_0021E070->x104[b] != 0xFF && PAL_SCORE_PLAYERS[b] != NULL) {
                    PAL_SCORE_VALUE_FN(PAL_SCORE_PLAYERS[b]->x2F14, (s32)PAL_SCORE_STATE.x4CC[b]);
                }
            }
        }
    } else if (o->x19 != 0 || mode == 2 || mode == 4) {
        if (D_0021E078->x22 != 0 && D_0021E078->x32 == 0) {
            Grid *g2 = &D_001729E3;
            for (c = 0; c < 10; c = cnext) {
                total = 0;
                cj = 0;
                cnext = c + 1;
                for (; cj < 10; cj++) {
                    if ((D_0021E070->x104[cj] != 0xFF && D_0021E070->xFA[cj] == c) ||
                        (g2->e[cj].b != 0 && D_001729E3.x[cj] == c)) {
                        total += PAL_SCORE_LOOKUP_FN(cj);
                    }
                }
                PAL_SCORE_VALUE_FN(c, total);
            }
        } else {
            for (d = 0; d < 10; d++) {
                if (D_0021E070->x104[d] != 0xFF && PAL_SCORE_PLAYERS[d] != NULL) {
                    PAL_SCORE_VALUE_FN(PAL_SCORE_PLAYER_FN(PAL_SCORE_PLAYERS[d]), PAL_SCORE_LOOKUP_FN(d));
                }
            }
        }
    } else if (o->x1A != 0 || mode == 1) {
        for (e = 0; e < 10; e++) {
            PAL_SCORE_VALUE_FN(e, PAL_SCORE_OUTPUT[e]);
        }
    }
