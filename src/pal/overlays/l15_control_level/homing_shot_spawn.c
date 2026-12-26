/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q target;
    f32 yaw;
    f32 pitch;
    f32 floor;
    f32 ceiling;
    s32 life;
    f32 f24;
    f32 f28;
    u8 pad2C[0x30 - 0x2C];
    s32 owner;
    f32 yaw_goal;
    f32 f38;
    f32 scale;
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

extern Moby *moby_spawn_pal(s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Creates an object at start that turns from the given direction towards its target, with a trail of four points behind it. */
Moby *homing_shot_spawn(s32 owner_value, vu0_q *start, vu0_q *direction, vu0_q *target, s32 life, s32 spin_negative, f32 floor, f32 ceiling, f32 scale) {
    Moby *moby = moby_spawn_pal(0x26B0, 0x90);

    if (moby != NULL) {
        Vars *pvars = moby->vars;
        vu0_q step;
        vu0_q point;
        f32 targetYaw;
        f32 targetPitch;
        f32 yaw;
        f32 pitch;

        moby->position = *start;
        step = vu0_resize_copy(vu0_sub_xyz(*target, moby->position), 0.40000004f);
        point = vu0_sub_xyz(*start, step);
        pvars->trail[0] = point;
        point = vu0_sub_xyz(point, step);
        pvars->trail[1] = point;
        point = vu0_sub_xyz(point, step);
        pvars->trail[2] = point;
        point = vu0_sub_xyz(point, step);
        pvars->trail[3] = point;
        moby->f30 = 0xFF;
        pvars->target = *target;
        pvars->owner = owner_value;
        targetYaw = math_atan2_pal(vec_x(*target) - vec_x(moby->position), vec_y(*target) - vec_y(moby->position));
        targetPitch = math_atan2_pal(length_xy(vu0_sub_xyz(moby->position, *target)), vu0_lane_z(*target) - vu0_lane_z(moby->position));
        yaw = math_atan2_pal(vec_x(*direction), vec_y(*direction));
        pitch = math_atan2_pal(length_xy(*direction), vu0_lane_z(*direction));
        pvars->yaw = angle_sub_pal(yaw, targetYaw);
        pvars->pitch = angle_sub_pal(pitch, targetPitch);
        pvars->yaw_goal = rand_range_pal(10.0f, 60.0f) * 0.017453292f;
        if (spin_negative) {
            pvars->yaw_goal = -pvars->yaw_goal;
        }
        pvars->floor = floor;
        pvars->ceiling = ceiling;
        pvars->life = life;
        pvars->f38 = rand_angle_pal();
        pvars->f24 = rand_angle_pal();
        pvars->f28 = rand_range_pal(1.0f, 2.0f);
        pvars->f40 = -1;
        pvars->scale = scale;
    }
    return moby;
}
