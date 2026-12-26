/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 rand_range_pal(f32, f32);
extern s32 timer_tick_pal(void *);
extern void moby_joint_world_position_pal(u8 *, s32, vu0_q *);
extern f32 lerp_float_pal(f32, f32, f32);
extern void straight_shot_spawn(u8 *, s32, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32);

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(v, length, saved);
}

/* Aims the object's shot at its target, leading a little and raising it over the
 * distance, then fires it when the timer allows and remembers the target's spot. */
void station_boss_fire_shot(u8 *object) {
    vu0_q point;
    vu0_q way;
    u8 *vars;
    u8 *target;

    if (object && (vars = *(u8 **)(object + 0xAC))) {
        rand_range_pal(-1.5f, 2.5f);
        *(s32 *)(vars + 0x784) = 0;
        if (timer_tick_pal(vars + 0x610)) {
            moby_joint_world_position_pal(object, 0, &point);
            *(s32 *)(vars + 0x610) = 8;
            way = resized(*(vu0_q *)(object + 0xC0), 0.6f);
            target = *(u8 **)(vars + 0x320);
            if (target) {
                f32 flat = flat_length(vu0_sub_xyz(point, *(vu0_q *)(target + 0x10))) + 0.025f;
                f32 low = vu0_lane_z(*(vu0_q *)(vars + 0x710));
                f32 top = vu0_lane_z(*(vu0_q *)(*(u8 **)(vars + 0x320) + 0x10));
                f32 drop;
                f32 aim = top + flat / 0.6f * (top - low);

                if (*(f32 *)(vars + 0x744) != 0.0f) {
                    aim = lerp_float_pal(aim, *(f32 *)(vars + 0x744), 0.75f);
                }
                *(f32 *)(vars + 0x744) = aim;
                aim = vu0_lane_z(*(vu0_q *)(vars + 0x310)) + *(f32 *)(vars + 0x784);
                drop = vu0_lane_z(point) - aim + 1.25f;
                way = vu0_sub_z(way, vu0_float_x(drop * 0.6f / flat));
            }
            straight_shot_spawn(object, 0, &point, &way, 0x801, 1, 1, 0, 0, (f32)vars[0x289]);
        }
        target = *(u8 **)(vars + 0x320);
        if (target) {
            *(vu0_q *)(vars + 0x710) = *(vu0_q *)(target + 0x10);
        }
    }
}
