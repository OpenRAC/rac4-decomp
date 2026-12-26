/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad000[0x170];
    Vars *vars;
} Moby;

extern vu0_q hoverbike_work[3];

/* The length of v's xyz, through the stack. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    vu0_q root;

    root = vu0_sqrt(vu0_sum_xyz(product, vu0_ones()), saved);
    return vu0_read_x(root);
}

/* Launch velocity: (x, y, z) turned by a fixed frame, at most 5/12 long. v is read before it is set, as on the disc: only its
 * w is left. */
void hoverbike_set_world_velocity(void *unused, Moby *m, f32 x, f32 y, f32 z) {
    Vars *vars = m->vars;
    vu0_q v;
    f32 length;

    v = vu0_set_xyz(v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
    v = vu0_turn(v, hoverbike_work);
    vars->velocity = v;
    length = length_xyz(v);
    if (length > 0.416666687f) {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_float_x(0.416666687f / length));
    }
}
