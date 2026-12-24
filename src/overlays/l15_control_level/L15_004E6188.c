/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q fE0;
    u8 padF0[0xC];
    f32 fFC;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

extern f32 func_004757A0(f32 *, f32, f32);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved);
    return vu0_read_x(root);
}

/* Moves the object towards its goal; the speed follows the root of the distance and never passes it. */
void func_L15_004E6188(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q step;
    f32 speed = sqrt_asm(distance(moby->f10, vars->fE0) * 80.0f) * 0.0166666675f;

    func_004757A0(&vars->fFC, speed, 0.0111111114f);
    vars->fFC = speed < vars->fFC ? speed : vars->fFC;
    step = vu0_resize_copy(vu0_sub_xyz(vars->fE0, moby->f10), vars->fFC);
    moby->f10 = vu0_add_xyz(moby->f10, step);
}
