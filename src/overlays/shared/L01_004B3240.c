/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

void func_L01_005AB318(u8 *, f32);
vu0_q func_L01_004B3898(u8 *);
f32 func_004539F0(f32, f32);
f32 func_00453B58(f32, f32);

static __inline__ vu0_q square(vu0_q v) {
    return vu0_mul(v, v);
}

static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(square(vu0_sub_xyz(a, b))), saved));
}

/* Turns the moby to its target and spreads the turn that is left, at most 80 degrees, over three of its values; two kinds pitch to the target as well. */
void func_L01_004B3240(u8 *moby, s32 active, s32 always) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (!active) {
        func_L01_005AB318(moby, *(f32 *)(moby + 0xF8));
    } else {
        vu0_q target = func_L01_004B3898(moby);
        f32 yaw, turn, pitch;

        yaw = func_004539F0(vec_x(target) - vec_x(*(vu0_q *)(moby + 0x10)), vec_y(target) - vec_y(*(vu0_q *)(moby + 0x10)));
        turn = func_00453B58(yaw, *(f32 *)(moby + 0xF8));
        if (*(u16 *)(moby + 0x34) & 0x8000) {
            turn = -turn;
        }
        if (always || fabs_asm(turn) > 1.3962634f) {
            func_L01_005AB318(moby, yaw);
        } else {
            func_L01_005AB318(moby, *(f32 *)(moby + 0xF8));
        }
        turn = turn < 1.3962634f ? turn : 1.3962634f;
        turn = turn > -1.3962634f ? turn : -1.3962634f;
        *(f32 *)(vars + 0x4F8) = turn * 0.4f;
        *(f32 *)(vars + 0x578) = turn * 0.5f;
        *(f32 *)(vars + 0x5F8) = turn * 0.3f;
        if (moby[0x20] == 0x13 || moby[0x20] == 0x15) {
            pitch = func_004539F0(flat_distance(*(vu0_q *)(moby + 0x10), target), vec_z(target) - vu0_lane_z(*(vu0_q *)(moby + 0x10)));
            pitch = pitch < 1.3962634f ? pitch : 1.3962634f;
            pitch = pitch > -1.3962634f ? pitch : -1.3962634f;
            *(f32 *)(vars + 0x4F4) = pitch * -0.3f;
            *(f32 *)(vars + 0x574) = pitch * -0.4f;
            *(f32 *)(vars + 0x5F4) = pitch * -0.3f;
        } else {
            *(s32 *)(vars + 0x4F4) = 0;
            *(s32 *)(vars + 0x574) = 0;
            *(s32 *)(vars + 0x5F4) = 0;
        }
    }
}
