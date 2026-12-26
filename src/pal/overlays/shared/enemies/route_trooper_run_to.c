/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

void moby_walk_to_pal(u8 *, vu0_q, f32);
vu0_q func_L01_004B53C8(u8 *);
f32 math_atan2_pal(f32, f32);
f32 angle_distance(f32, f32);
f32 angle_add_pal(f32, f32);
void func_L00_00621580__pal(u8 *, vu0_q, f32, f32);
f32 angle_sub_pal(f32, f32);

static __inline__ f32 heading(vu0_q from, vu0_q to) {
    f32 x = vec_x(to) - vec_x(from);
    f32 y = vec_y(to) - vec_y(from);

    return math_atan2_pal(x, y);
}

/* When active, sends the moby to the target and sets two of its values from the turn that is left, at most 80 degrees; else only passes the target on. */
void route_trooper_run_to(u8 *moby, vu0_q target, s32 face_enemy) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (!face_enemy) {
        moby_walk_to_pal(moby, target, 0.120000005f);
    } else {
        f32 x, y, yaw, aim, turn;

        x = vec_x(func_L01_004B53C8(moby)) - vu0_lane_x(*(vu0_q *)(moby + 0x10));
        y = vec_y(func_L01_004B53C8(moby)) - vu0_lane_y(*(vu0_q *)(moby + 0x10));
        yaw = math_atan2_pal(x, y);
        aim = heading(*(vu0_q *)(moby + 0x10), target);

        if (angle_distance(yaw, aim) > 1.5707964f) {
            aim = angle_add_pal(aim, 3.1415927f);
        }
        func_L00_00621580__pal(moby, target, 0.120000005f, aim);
        turn = angle_sub_pal(yaw, *(f32 *)(moby + 0xF8));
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
