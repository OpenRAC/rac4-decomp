/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 bot_is_aim_point_across_spline(void *);
extern s32 func_L01_0045C038(void *);
extern s32 bot_is_dead(void *);
extern s32 nav_link_get_spline_index(u16);
extern s32 func_L01_0045C078(void);
extern void moby_set_state(void *, s32, s32);
extern void path_find_best_segment(void *, void *, void *, s32, f32, s32);
extern s32 level_splines[];

/* The squared length of a vector on the ground plane. */
static __inline__ f32 length_squared(vu0_q v, vu0_q *saved) {
    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vec_x(saved[0]);
}

/* The vector from b to a. */
static __inline__ vu0_q difference(vu0_q a, vu0_q b) { return vu0_sub_xyz(a, b); }
/* Starts the pickup or jump-at-target action of an object when its flags allow it. */
void bot_start_nav_link_action(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    vu0_q target;
    vu0_q delta;
    vu0_q held[1];
    s32 value;
    s32 index;

    if (object[0x69] == 6) return;
    if (func_L01_0045C078() != 0) return;
    if (bot_is_dead(object) != 0) return;
    if (linked[0x614] != 0) return;
    if (func_L01_0045C038(object) != 0) return;
    value = *(s32 *)(linked + 0x3D0);
    if ((value & 4) != 0) {
        if (bot_is_aim_point_across_spline(object) != 0) moby_set_state(object, 0xB, 6);
        return;
    }
    if ((value & 1) == 0) return;
    index = nav_link_get_spline_index(*(u16 *)(linked + 0x3DC));
    value = level_splines[index];
    *(s32 *)(linked + 0x5F8) = value;
    path_find_best_segment(&target, object + 0x10, linked + 0x3A0, value, 0.0f, 0);
    delta = difference(*(vu0_q *)(object + 0x10), target);
    if (length_squared(delta, held) < *(f32 *)(linked + 0x3E4) * *(f32 *)(linked + 0x3E4)) {
        moby_set_state(object, 0xE, 6);
    } else {
        vu0_q step = vu0_resize_xy(&delta, *(f32 *)(linked + 0x3E4));
        *(vu0_q *)(linked + 0x5A0) = vu0_add_xyz(target, step);
        moby_set_state(object, 0xD, 6);
    }
}
