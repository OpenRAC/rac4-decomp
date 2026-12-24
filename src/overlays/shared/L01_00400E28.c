/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Object;

extern u8 *D_00298958[];
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Throws eight embers from random points above an object in random level directions. */
void func_L01_00400E28(Object *object)
{
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 0; i < 8; i++) {
        f32 x = func_004725D8(-1.0f, 1.0f);
        f32 y = func_004725D8(-1.0f, 1.0f);
        f32 z = func_004725D8(0.0f, 1.0f);
        f32 side;
        f32 ahead;
        u8 *ember;

        position = vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z));
        position = vu0_add_xyz(position, object->position);
        side = func_004725D8(-2.0f, 2.0f) * 0.016666668f;
        ahead = func_004725D8(-2.0f, 2.0f) * 0.016666668f;
        velocity = vu0_join(vu0_xy_mixed(side, ahead), vu0_z_const(0));
        ember = func_00494FC8(&position, &velocity, func_00472590(25, 35), 10, 0xFF804020, 0x30804020,
                              840000.0f, 42000.0f, 0.0f, 1);
        if (ember != 0) {
            ember[2] = D_00298958[0x61][14];
        }
    }
}
