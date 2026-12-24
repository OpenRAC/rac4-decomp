/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

typedef struct {
    vu0_q start;
    vu0_q end;
    s32 f20;
    u8 pad24[0x10];
    s32 f34;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern void func_00473A88(Moby *, s32, s32);

/* Sets the two ends of the moby's line, its position and a point 4.4 ahead of it, and puts it in state 1. */
s32 func_L07_0049A6C0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q local;

    if (vars != 0) {
        local = join(vu0_xy_const(0x408CCCCD, 0), vu0_z_const(0));
        local = vu0_turn_xyz(local, moby->basis);
        vars->start = moby->position;
        vars->end = vu0_add_xyz(moby->position, local);
        vars->f34 = -1;
        vars->f20 = 0;
    }
    func_00473A88(moby, 1, 0);
    return 1;
}
