/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD8];
    f32 yaw;
} Type1;

extern s32 current_level;
extern s32 current_mission;
extern vu0_q jumping_bot_get_target_position(Type1 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 rand_below(s32);

/* Squared length of a vector's x and y. */
static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Picks the next move from the distance to the target and the turn that is needed to face it. */
s32 jumping_bot_choose_attack(Type1 *moby) {
    vu0_q target = jumping_bot_get_target_position(moby);
    vu0_q position = moby->position;
    f32 distance_sq = flat_square(vu0_sub_xyz(position, target));
    f32 turn = angle_distance(moby->yaw, math_atan2(vec_x(target) - vec_x(position), vec_y(target) - vec_y(position)));

    if (turn < 0.5235988f && distance_sq < 16.0f) {
        return 1;
    }
    if (turn < 0.5235988f && distance_sq < 64.0f) {
        return 2;
    }
    if (distance_sq > 400.0f) {
        return 0;
    }
    return rand_below(2) || ((current_level == 1 || current_level == 0x15) && (current_mission == 8 || current_mission == 0x25)) ||
           current_level == 5 || current_level == 0x19 ? 0 : 3;
}
