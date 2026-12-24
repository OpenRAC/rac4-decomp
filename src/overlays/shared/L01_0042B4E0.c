/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x50]; u8 f50; u8 pad51[0x1F]; vu0_q f70; vu0_q pad80; vu0_q f90; u8 padA0[0xC]; f32 fAC; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; } Moby;

extern vu0_q D_00242360[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, void *);

static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Looks 27 units ahead for a wall and keeps the distance to it. */
void func_L01_0042B4E0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q end;

    vars->fAC = 27.0f;
    end = vu0_add_xyz(vars->f70, vu0_scale_xyz(vars->f90, vu0_const_x(0x41D80000)));
    if (func_00441088(&vars->f70, &end, 2, NULL, NULL) != 0) {
        vars->fAC = distance_xy(D_00242360[0], vars->f70);
        if (vars->fAC > 27.0f) {
            vars->fAC = 27.0f;
        }
        vars->f50 = 1;
    }
}
