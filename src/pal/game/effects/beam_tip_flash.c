/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x30];
    vu0_q f50;
} Type1;

extern s32 D_00221388;
extern u8 D_003CD700[];
extern s32 func_00453D80(void *);
extern void ribbon_draw(void *, void *, s32, void *, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Spawns a flash where a beam reaches its point once its timer has run out near that point, else
   picks a random wait for the next one. */
void beam_tip_flash(void *unused, Type1 *beam, void *timer, u8 *wait) {
    s32 over = func_00453D80(timer) == 0;
    vu0_q spot = beam->f50;
    s32 near = square(vu0_sub_xyz(beam->f10, spot)) < 7.0f;
    vu0_q still;

    if (over && *wait == 0 && near) {
        ribbon_draw(&D_00221388, beam, 2, D_003CD700, 1.0f);
        still = vu0_zero_held();
        func_00493E80(&beam->f50, 2, 0.15f, 0.15f, 0x7FFF4040, 0, func_00472E40(5), still, 0.0f, 0);
    } else if ((!over && *wait == 0) || (over && !near)) {
        *wait = (func_00472E70(3, 13) * 5 + 2) / 6;
    }
}
