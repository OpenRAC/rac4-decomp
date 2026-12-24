/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q target;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[0x30 - 0x2C];
    s32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    s32 f40;
    u8 pad44[0x50 - 0x44];
    vu0_q trail[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    Vars *vars;
} Moby;

extern Moby *func_0046B930(s32, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Creates an object at start that turns from the given direction towards its target, with a trail of four points behind it. */
Moby *func_L15_004E7B30(s32 arg0, vu0_q *start, vu0_q *direction, vu0_q *target, s32 arg4, s32 left, f32 arg6, f32 arg7, f32 arg8) {
    Moby *moby = func_0046B930(0x26B0, 0x90);

    if (moby != NULL) {
        Vars *vars = moby->vars;
        vu0_q step;
        vu0_q point;
        f32 targetYaw;
        f32 targetPitch;
        f32 yaw;
        f32 pitch;

        moby->position = *start;
        step = vu0_resize_copy(vu0_sub_xyz(*target, moby->position), 0.33333334f);
        point = vu0_sub_xyz(*start, step);
        vars->trail[0] = point;
        point = vu0_sub_xyz(point, step);
        vars->trail[1] = point;
        point = vu0_sub_xyz(point, step);
        vars->trail[2] = point;
        point = vu0_sub_xyz(point, step);
        vars->trail[3] = point;
        moby->f30 = 0xFF;
        vars->target = *target;
        vars->f30 = arg0;
        targetYaw = func_004539F0(vec_x(*target) - vec_x(moby->position), vec_y(*target) - vec_y(moby->position));
        targetPitch = func_004539F0(length_xy(vu0_sub_xyz(moby->position, *target)), vu0_lane_z(*target) - vu0_lane_z(moby->position));
        yaw = func_004539F0(vec_x(*direction), vec_y(*direction));
        pitch = func_004539F0(length_xy(*direction), vu0_lane_z(*direction));
        vars->f10 = func_00453B58(yaw, targetYaw);
        vars->f14 = func_00453B58(pitch, targetPitch);
        vars->f34 = func_004725D8(10.0f, 60.0f) * 0.017453292f;
        if (left) {
            vars->f34 = -vars->f34;
        }
        vars->f18 = arg6;
        vars->f1C = arg7;
        vars->f20 = arg4;
        vars->f38 = func_00472690();
        vars->f24 = func_00472690();
        vars->f28 = func_004725D8(1.0f, 2.0f);
        vars->f40 = -1;
        vars->f3C = arg8;
    }
    return moby;
}
