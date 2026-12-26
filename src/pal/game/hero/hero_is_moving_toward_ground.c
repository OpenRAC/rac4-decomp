/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q pos;
    u8 padB0[0xB8 - 0xB0];
    f32 yaw;
    u8 padBC[0x150 - 0xBC];
    vu0_q vel;
    u8 pad160[0x1B4 - 0x160];
    f32 speed;
    u8 pad1B8[0x204 - 0x1B8];
    f32 radius;
    u8 pad208[0x2659 - 0x208];
    u8 mode;
    u8 pad265A[0x2EF0 - 0x265A];
    s32 obj;
} Hero;

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q coll_hit_point;

/* Returns 1 if the moving hero faces the way he is going (within 30 degrees) and there is ground just ahead. */
s32 hero_is_moving_toward_ground(Hero *hero)
{
    vu0_q top;
    vu0_q bottom;
    f32 turn[2];
    f32 height;
    f32 reach;
    s32 state;

    if (hero->mode == 2) {
        return 0;
    }
    if (hero->speed < hero->radius / 17.0f) {
        return 0;
    }
    if (angle_distance(math_atan2_pal(vec_x(hero->vel), vec_y(hero->vel)), hero->yaw) > 0.5235988f) {
        return 0;
    }
    top = hero->pos;
    vu0_sin_cos(hero->yaw, turn, state);
    reach = hero->radius * 0.75f;
    top = vu0_add_xy(top, pcpyld_asm(0, vu0_xy_mixed(turn[1] * reach, turn[0] * reach)));
    bottom = top;
    top = vu0_add_z(top, vu0_const_x(0x3EF0A3D7));
    bottom = vu0_sub_z(bottom, vu0_const_x(0x3F800000));
    if (coll_test_line(&top, &bottom, 2, hero->obj, 0) == 0) {
        return 0;
    }
    height = vu0_lane_z(coll_hit_point) - ((f32 *)&hero->pos)[2];
    if (height < 0.37f && -1.0f < height) {
        return 1;
    }
    return 0;
}
