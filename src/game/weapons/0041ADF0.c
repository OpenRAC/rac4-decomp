/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x60]; vu0_q f60; u8 pad70[0x12]; s16 f82; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; } Moby;

/* Moves a point a given distance along the moby's own direction when it has one, else straight up. */
void func_0041ADF0(Moby *moby, vu0_q *point, f32 distance) {
    Vars *vars = moby->vars;

    if (vars->f82 != -1) {
        *point = vu0_add_z(*point, vu0_float_x(distance));
    } else {
        vu0_q step = vu0_resize_at(&vars->f60, distance);
        *point = vu0_add_xyz(*point, step);
    }
}
