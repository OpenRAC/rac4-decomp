/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x450];
    u8 timer;
    u8 slot;
    u8 life[2];
    f32 pitch[2];
    f32 yaw[2];
} Vars;

typedef struct {
    u8 pad00[0xF8];
    f32 heading;
} Moby;

extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);

/* The length of v's x and y, through the stack. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Notes a hit from a direction in the other of two slots: its pitch, and its angle from the heading. */
void func_L10_004D6ED0(Moby *moby, Vars *vars, vu0_q direction) {
    vars->timer = 50;
    vars->slot = (vars->slot + 1) & 1;
    vars->life[vars->slot] = 50;
    vars->pitch[vars->slot] = func_00454208(length_xy(direction), vec_z(direction));
    vars->yaw[vars->slot] = func_00454370(moby->heading, func_00454208(vec_x(direction), vec_y(direction)));
}
