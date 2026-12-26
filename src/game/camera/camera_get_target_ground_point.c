/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern void camera_get_target_position(u8 *, vu0_q *);
extern vu0_q coll_hit_point;
extern s32 coll_test_line(void *, void *, s32, s32, s32);

/* Puts the point at the given height above the ground: out gets it, or the hit point of a ray cast down. */
s32 camera_get_target_ground_point(u8 *record, vu0_q *out, s32 mode) {
    vu0_q position;
    vu0_q ray_start;
    vu0_q ray_end;
    u8 *info = record + 0x150;
    u8 *frame = record + 0x60;
    f32 clearance;

    if (*(s16 *)(info + 0x120) == 0) {
        camera_get_target_position(*(u8 **)(record + 0x50), out);
    } else {
        camera_get_target_position(*(u8 **)(record + 0x50), &position);
        clearance = *(f32 *)(info + 0x114);
        if (30.0f <= clearance || mode == 0) {
            ray_start = vu0_add_xyz(position, vu0_scale_xyz(*(vu0_q *)(frame + 0x30), vu0_const_x(0x3E4CCCCD)));
            ray_end = vu0_add_xyz(position, vu0_scale_xyz(*(vu0_q *)(frame + 0x30), vu0_const_x(0xC1F00000)));
            if (coll_test_line(&ray_start, &ray_end, 0x1002, *(s32 *)(info + 0xF0), 0)) {
                *out = coll_hit_point;
                return 0;
            }
            *out = position;
            return -1;
        }
        *out = vu0_add_xyz(position, vu0_scale_xyz(*(vu0_q *)(frame + 0x30), vu0_float_x(-clearance)));
    }
    return 1;
}
