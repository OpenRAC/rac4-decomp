/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern s32 timer_tick(void *);
extern void moby_joint_world_position(u8 *, s32, vu0_q *);
extern f32 lerp_float(f32, f32, f32);
extern void straight_shot_spawn(u8 *, s32, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32);

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(v, length, saved);
}

/* Aims a shot from the boss's joint 0, raised or lowered by the target's height and distance,
   fires it when the 10-frame timer allows, and remembers the target's position. */
void station_boss_fire_shot(u8 *moby) {
    vu0_q muzzle;
    vu0_q velocity;
    u8 *vars;
    u8 *target;

    if (moby && (vars = *(u8 **)(moby + 0xAC))) {
        rand_range(-1.5f, 2.5f);
        *(s32 *)(vars + 0x784) = 0;
        if (timer_tick(vars + 0x610)) {
            moby_joint_world_position(moby, 0, &muzzle);
            *(s32 *)(vars + 0x610) = 10;
            velocity = resized(*(vu0_q *)(moby + 0xC0), 0.5f);
            target = *(u8 **)(vars + 0x320);
            if (target) {
                f32 flat_distance = flat_length(vu0_sub_xyz(muzzle, *(vu0_q *)(target + 0x10))) + 0.025f;
                f32 low = vu0_lane_z(*(vu0_q *)(vars + 0x710));
                f32 top = vu0_lane_z(*(vu0_q *)(*(u8 **)(vars + 0x320) + 0x10));
                f32 drop;
                f32 aim = top + (flat_distance + flat_distance) * (top - low);

                if (*(f32 *)(vars + 0x744) != 0.0f) {
                    aim = lerp_float(aim, *(f32 *)(vars + 0x744), 0.75f);
                }
                *(f32 *)(vars + 0x744) = aim;
                aim = vu0_lane_z(*(vu0_q *)(vars + 0x310)) + *(f32 *)(vars + 0x784);
                drop = vu0_lane_z(muzzle) - aim + 1.25f;
                velocity = vu0_sub_z(velocity, vu0_float_x(drop * 0.5f / flat_distance));
            }
            straight_shot_spawn(moby, 0, &muzzle, &velocity, 0x801, 1, 1, 0, 0, (f32)vars[0x289]);
        }
        target = *(u8 **)(vars + 0x320);
        if (target) {
            *(vu0_q *)(vars + 0x710) = *(vu0_q *)(target + 0x10);
        }
    }
}
