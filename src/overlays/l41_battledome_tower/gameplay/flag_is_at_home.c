/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z;
    s32 fC;
    s16 f10;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;


/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The squared length of the x, y and z lanes. */
static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_dot_xyz(v, v);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether an idle moby stands within two units of the point it belongs to. */
s32 flag_is_at_home(Moby *moby) {
    s32 home = 0;
    Vars *vars = moby->vars;
    vu0_q point = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));

    if (vars->f10 == -1) {
        if (square_length(vu0_sub_xyz(moby->position, point)) < 4.0f) {
            home = 1;
        }
    }
    return home;
}
