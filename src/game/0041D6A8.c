/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x30];
    vu0_q f50;
} Type1;

extern s32 D_00221288;
extern u8 D_003CD700[];
extern s32 func_00453568(void *);
extern void func_00451938(void *, void *, s32, void *, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern u8 *func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Flashes where something sticks once its timer has run out near its start, else sets the wait for the next one. */
void func_0041D6A8(void *unused, Type1 *self, void *timer, u8 *wait) {
    s32 over = func_00453568(timer) == 0;
    vu0_q spot = self->f50;
    s32 near = square(vu0_sub_xyz(self->f10, spot)) < 7.0f;
    vu0_q still;

    if (over && *wait == 0 && near) {
        func_00451938(&D_00221288, self, 2, D_003CD700, 1.0f);
        still = vu0_zero_held();
        func_004932F0(&self->f50, 2, 0.15f, 0.15f, 0x7FFF4040, 0, func_00472560(5), still, 0.0f, 0);
    } else if ((!over && *wait == 0) || (over && !near)) {
        *wait = func_00472590(3, 0xD);
    }
}
