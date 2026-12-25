#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    u8 pad0[0x2EF0];
    s32 f2EF0;
} Type1;

extern void *local_hero_get(s32 arg0);
extern void func_00478018(s32, s32, vu0_q, vu0_q *, vu0_q *, vu0_q *);
s32 D_0022084C = 0;
extern s32 is_online_game;

/* Writes pos to out when D_0022084C is clear; otherwise, unless `is_online_game` is 1,
   has func_00478018 place out from pos for the hero (player 0 when none is given). */
void func_004EDD90(vu0_q *out, vu0_q *pos, Type1 *hero) {
    vu0_q work[2];

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    if (D_0022084C != 0) {
        if (is_online_game != 1) {
            qzero_r(&work[1]);
            func_00478018(hero->f2EF0, D_0022084C, *pos, &work[1], out, &work[0]);
        }
    } else {
        *out = *pos;
    }
}
