/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Hero {
    u8 pad0[0x2EF0];
    s32 moby;
} Hero;

extern void *local_hero_get(s32 arg0);
extern void platform_get_point_delta(s32, s32, s32, vu0_q *);
/* Defined here so the retail gp-relative load is kept. */
s32 D_002202CC = 0;
extern s32 multiplayer_match_mode;

/* Writes pos to out when D_002202CC is clear; otherwise, unless `multiplayer_match_mode` is 1,
   writes pos displaced (xyz) by the offset `platform_get_point_delta` computes for the hero
   (player 0 when none is given). */
void big_blast_carry_point(vu0_q *out, vu0_q *pos, s32 arg2, Hero *hero) {
    vu0_q offset;
    vu0_q result;

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    if (D_002202CC != 0) {
        if (multiplayer_match_mode != 1) {
            platform_get_point_delta(hero->moby, D_002202CC, arg2, &offset);
            __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(*pos), "j"(offset));
            *out = result;
        }
    } else {
        *out = *pos;
    }
}
