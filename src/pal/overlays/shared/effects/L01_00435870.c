/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0xAC];
    vu0_q *vars;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern f32 D_L01_003ACBD0[];
extern f32 D_L01_003ACC00[];
extern s32 draw_camera;
extern void ribbon_group_set_point_position(void *, void *, s32, vu0_q *);

/* Updates eleven ring points around an object, scaled and turned with it. */
void func_L01_00435870(Moby *moby, f32 scale) {
    vu0_q point[1];
    vu0_q origin;
    vu0_q *vars = moby->vars;
    s32 i;

    origin = vars[0];
    for (i = 0; i < 11; i++) {
        vu0_q v = 0;

        v = vu0_set_x(v, vu0_float_x(scale * D_L01_003ACBD0[i]));
        v = vu0_set_y(v, vu0_float_x(scale * D_L01_003ACC00[i]));
        point[0] = vu0_turn(v, moby->fC0);
        point[0] = vu0_add_xyz(point[0], origin);
        ribbon_group_set_point_position(&draw_camera, &vars[5], i, point);
    }
}
