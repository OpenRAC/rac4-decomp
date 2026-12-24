/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x1E0];
    vu0_q centre;
    vu0_q from;
    vu0_q to;
    vu0_q control;
    vu0_q next;
    vu0_q position;
    u8 pad240[0x18];
    f32 phase;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 func_004725D8(f32, f32);
extern vu0_q func_L05_00491340(vu0_q, vu0_q, vu0_q, vu0_q, f32);

static __inline__ f32 length_squared(vu0_q v) {
    vu0_q slot[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));
    slot[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a point along a random curve: at the end of a piece, picks a new target at least 10 away in the box around the centre. */
void func_L05_00491408(Moby *moby) {
    Vars *vars = moby->vars;

    vars->phase += 0.1f;
    if (vars->phase >= 1.0f) {
        vu0_q next;
        vars->phase -= 1.0f;
        do {
            f32 x = func_004725D8(-20.0f, 20.0f);
            f32 y = func_004725D8(-20.0f, 20.0f);
            f32 z = func_004725D8(-7.0f, 7.0f);
            next = vu0_add_xyz(vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)), vars->centre);
        } while (length_squared(vu0_sub_xyz(next, vars->position)) < 100.0f);
        vars->from = vars->to;
        vars->to = vars->position;
        vars->control = vars->next;
        vars->next = next;
    }
    vars->position = func_L05_00491340(vars->from, vars->to, vars->control, vars->next, vars->phase);
}
