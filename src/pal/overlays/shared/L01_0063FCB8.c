/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x2EF0];
    s32 f2EF0;
} Type1;

extern void *func_00510BE8(s32 arg0);
extern void func_00478E90(s32, s32, s32, vu0_q *);
/* Defined here so the retail gp-relative load is kept. */
s32 D_0022038C = 0;
extern s32 D_0021E8A4;

/* Writes pos to out when D_0022038C is clear; otherwise, unless D_0021E8A4 is 1,
   writes pos displaced (xyz) by the offset func_00478E90 computes for the hero
   (player 0 when none is given). */
void func_L01_0063FCB8(vu0_q *out, vu0_q *pos, s32 arg2, Type1 *hero) {
    vu0_q offset;
    vu0_q result;

    if (hero == NULL) {
        hero = func_00510BE8(0);
    }
    if (D_0022038C != 0) {
        if (D_0021E8A4 != 1) {
            func_00478E90(hero->f2EF0, D_0022038C, arg2, &offset);
            __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(*pos), "j"(offset));
            *out = result;
        }
    } else {
        *out = *pos;
    }
}
