/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type1 {
    u8 pad0[0x2EF0];
    s32 f2EF0;
} Type1;

extern void *local_hero_get(s32 arg0);
extern void func_00478568(s32, s32, s32, vu0_q *);
/* Defined here so the retail gp-relative load is kept. */
s32 D_002202CC = 0;
extern s32 D_0021E824;

/* Writes pos to out when D_002202CC is clear; otherwise, unless D_0021E824 is 1,
   writes pos displaced (xyz) by the offset func_00478568 computes for the hero
   (player 0 when none is given). */
void func_L01_0063ABC0(vu0_q *out, vu0_q *pos, s32 arg2, Type1 *hero) {
    vu0_q offset;
    vu0_q result;

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    if (D_002202CC != 0) {
        if (D_0021E824 != 1) {
            func_00478568(hero->f2EF0, D_002202CC, arg2, &offset);
            __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(*pos), "j"(offset));
            *out = result;
        }
    } else {
        *out = *pos;
    }
}
