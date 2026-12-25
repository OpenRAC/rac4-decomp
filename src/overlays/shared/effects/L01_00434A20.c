/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q offset;
    u8 pad10[0x40];
    u8 f50[1];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q m[3];
} Moby;

extern f32 D_003ACBD0[];
extern f32 D_003ACC00[];
extern s32 draw_camera;
extern void ribbon_group_set_point_position(s32 *, u8 *, s32, vu0_q *);

/* Places eleven points around the object, scaled by two tables, and writes each into the slot table. */
void func_L01_00434A20(Moby *moby, f32 t) {
    Vars *vars = moby->vars;
    vu0_q pos;
    vu0_q offset = vars->offset;
    s32 i;

    for (i = 0; i < 11; i++) {
        vu0_q v = 0;

        v = vu0_set_x(v, vu0_float_x(t * D_003ACBD0[i]));
        v = vu0_set_y(v, vu0_float_x(t * D_003ACC00[i]));
        pos = vu0_turn(v, moby->m);
        pos = vu0_add_xyz(pos, offset);
        ribbon_group_set_point_position(&draw_camera, vars->f50, i, &pos);
    }
}
