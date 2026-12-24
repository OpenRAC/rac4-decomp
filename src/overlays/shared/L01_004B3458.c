/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

void func_00480EC8(u8 *, vu0_q, f32);
vu0_q func_L01_004B3898(u8 *);
f32 func_004539F0(f32, f32);
f32 func_00453BF8(f32, f32);
f32 func_00453B10(f32, f32);
void func_L00_0061E448(u8 *, vu0_q, f32, f32);
f32 func_00453B58(f32, f32);

static __inline__ f32 heading(vu0_q from, vu0_q to) {
    f32 x = vec_x(to) - vec_x(from);
    f32 y = vec_y(to) - vec_y(from);

    return func_004539F0(x, y);
}

/* When active, sends the moby to the target and sets two of its values from the turn that is left, at most 80 degrees; else only passes the target on. */
void func_L01_004B3458(u8 *moby, vu0_q target, s32 active) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (!active) {
        func_00480EC8(moby, target, 0.10000001f);
    } else {
        f32 x, y, yaw, aim, turn;

        x = vec_x(func_L01_004B3898(moby)) - vu0_lane_x(*(vu0_q *)(moby + 0x10));
        y = vec_y(func_L01_004B3898(moby)) - vu0_lane_y(*(vu0_q *)(moby + 0x10));
        yaw = func_004539F0(x, y);
        aim = heading(*(vu0_q *)(moby + 0x10), target);

        if (func_00453BF8(yaw, aim) > 1.5707964f) {
            aim = func_00453B10(aim, 3.1415927f);
        }
        func_L00_0061E448(moby, target, 0.10000001f, aim);
        turn = func_00453B58(yaw, *(f32 *)(moby + 0xF8));
        turn = turn < 1.3962634f ? turn : 1.3962634f;
        turn = turn > -1.3962634f ? turn : -1.3962634f;
        *(s32 *)(vars + 0x5F8) = 0;
        *(s32 *)(vars + 0x4F4) = 0;
        *(f32 *)(vars + 0x4F8) = turn * 0.4f;
        *(s32 *)(vars + 0x574) = 0;
        *(f32 *)(vars + 0x578) = turn * 0.5f;
        *(s32 *)(vars + 0x5F4) = 0;
    }
}
