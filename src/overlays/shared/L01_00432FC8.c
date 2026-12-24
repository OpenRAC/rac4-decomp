/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern s32 D_00222B28;
extern void func_00452698(s32 *, u8 *, s32, vu0_q *);

/* A point given in the object's axes, moved by its scaled first row, passed on to func_00452698. */
void func_L01_00432FC8(u8 *arg0, Moby *moby, vu0_q *offset, s32 arg3, vu0_q *out) {
    vu0_q r = vu0_turn(*offset, moby->matrix);
    vu0_q row = moby->f0;
    *out = r;
    *out = vu0_add_xyz(r, vu0_scale_xyz(row, vu0_const_x(0x3A800000)));
    func_00452698(&D_00222B28, arg0, arg3, out);
}
