/* cflags: -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 33/308 (11 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_004540C0 nonmatching/pal/shared/func_L01_004540C0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q start;
    u8 pad10[8];
    f32 height;
} Vars;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_004748C0(vu0_q, s32, void *, f32, f32);

/* Moves an object forward along the ground; a wall or a step ends the move. */
void func_L01_004540C0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q *m = moby->fC0;
    vu0_q from, to;
    f32 height;

    vars->start = moby->position;
    moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(m[0], vu0_const_x(0x3F99999A)));
    from = vu0_add_xyz(vars->start, vu0_axis_xyz(m[2], vu0_const_x(0x3F800000)));
    to = vu0_add_xyz(moby->position, vu0_axis_xyz(m[2], vu0_const_x(0x3F800000)));
    if (func_004416B0(&from, &to, 2, NULL, 0) != 0) {
        func_00474368(moby, 1, -1);
    }
    height = func_004748C0(moby->position, 0, NULL, 0.5f, 32.0f);
    if (0.6667f < fabs_asm(height - vars->height)) {
        func_00474368(moby, 1, -1);
    } else {
        moby->position = vu0_set_z(moby->position, vu0_float_x(height));
    }
    vars->height = height;
}
