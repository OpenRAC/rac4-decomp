/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xD8];
    f32 fF8;
} Type1;

extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern vu0_q func_L01_00469318(Type1 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern s32 func_00472560(s32);

static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Picks the next move from the distance to the target and the turn that is needed to face it. */
s32 func_L01_004690D8(Type1 *self) {
    vu0_q target = func_L01_00469318(self);
    vu0_q place = self->f10;
    f32 square = flat_square(vu0_sub_xyz(place, target));
    f32 turn = func_00453BF8(self->fF8, func_004539F0(vec_x(target) - vec_x(place), vec_y(target) - vec_y(place)));

    if (turn < 0.5235988f && square < 16.0f) {
        return 1;
    }
    if (turn < 0.5235988f && square < 64.0f) {
        return 2;
    }
    if (square > 400.0f) {
        return 0;
    }
    return func_00472560(2) || ((D_0021DE10 == 1 || D_0021DE10 == 0x15) && (D_0021EBD8 == 8 || D_0021EBD8 == 0x25)) ||
           D_0021DE10 == 5 || D_0021DE10 == 0x19 ? 0 : 3;
}
