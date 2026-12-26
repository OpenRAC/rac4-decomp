/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x98];
    f32 radius;
} Shape;

extern Shape *moby_get_motion_vars(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);

/* Tries a point on the circle round the moby, turned by an angle from where the target stands. */
s32 moby_try_circle_point(Moby *moby, vu0_q target, f32 turn, f32 margin) {
    Shape *shape = moby_get_motion_vars(moby);
    f32 pair[2];
    f32 reach;
    vu0_q away;
    vu0_q place;
    s32 vf15;
    s32 result;

    if (shape != 0) {
        reach = shape->radius * 2.0f + margin;
        away = vu0_sub_xyz(target, moby->position);
        vu0_sin_cos(angle_add(turn, math_atan2(vec_x(away), vec_y(away))), pair, vf15);
        place = vu0_set_xyz(away, vu0_pack(vu0_pair_floats(pair[1] * reach, pair[0] * reach), vu0_pair_const(0, 0)));
        place = vu0_add_xyz(place, moby->position);
        result = ui_player_set_lock_owner_default_mp_menu(moby, place, margin, math_atan2(vec_x(place) - vec_x(moby->position), vec_y(place) - vec_y(moby->position)));
    } else {
        result = 0;
    }
    return result;
}
