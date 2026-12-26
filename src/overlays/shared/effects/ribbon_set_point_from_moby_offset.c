/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern s32 draw_camera;
extern void ribbon_group_set_point_position(s32 *, u8 *, s32, vu0_q *);

/* Turns an offset by the moby axes, adds 1/1024 of the quadword at the start of the moby
   (probably its bounding sphere), and sets a ribbon point to the result. */
void ribbon_set_point_from_moby_offset(u8 *ribbon, Moby *moby, vu0_q *offset, s32 point_index, vu0_q *point) {
    vu0_q r = vu0_turn(*offset, moby->matrix);
    vu0_q row = moby->bounding_sphere;
    *point = r;
    *point = vu0_add_xyz(r, vu0_scale_xyz(row, vu0_const_x(0x3A800000)));
    ribbon_group_set_point_position(&draw_camera, ribbon, point_index, point);
}
