/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x28A];
    u8 f28A;
    u8 pad28B[0x5FC - 0x28B];
    f32 f5FC;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
} Type2;

extern void func_0046C978(Type2 *, s32, vu0_q *);
extern void func_004742D8(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);

static __inline__ vu0_q offset_from(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* Hits everything round the object's first joint, then once more a step from there towards the object. */
void func_L01_004B8228(Type2 *self) {
    Type1 *vars = self->fAC;
    vu0_q spot;
    vu0_q direction;

    func_0046C978(self, 0, &spot);
    func_004742D8(self, spot, 0x801, 0, vars->f5FC * 1.5f, vars->f28A, 2.0f, 1, 0);
    direction = vu0_set_z(offset_from(&spot, &self->f10), vu0_const_x(0));
    direction = vu0_resize_xy(&direction, vars->f5FC * 3.0f);
    spot = vu0_add_xyz(spot, direction);
    func_004742D8(self, spot, 0x801, 0, vars->f5FC * 1.5f, vars->f28A, 2.0f, 1, 0);
}
