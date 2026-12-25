/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    f32 f10;
    u8 pad14[4];
    f32 f18;
    f32 f1C;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
    u8 padB0[0x40];
    f32 fF0;
    f32 fF4;
} Type2;

extern vu0_q D_00239880;
extern f32 func_00454328(f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern vu0_q func_L01_005A3878(void *, vu0_q, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves a tumbling piece one step: it turns, bounces off what it meets with 76 per cent of its speed, and falls. */
void func_L01_004648A8__pal(Type2 *self) {
    Type1 *vars = self->fAC;
    struct {
        vu0_q q;
    } old;

    self->fF0 = func_00454328(self->fF0, vars->f18);
    self->fF4 = func_00454328(self->fF4, vars->f1C);
    old.q = self->f10;
    self->f10 = vu0_add_xyz(self->f10, vars->f0);
    if (func_004416B0(&old, &self->f10, 2, self, 0)) {
        func_004E2EF0(0, 0, self);
        vars->f0 = func_004FF150__pal(vars->f0, D_00239880);
        vars->f0 = vu0_resize_at(&vars->f0, length_of(vars->f0) * 0.76f);
    }
    vars->f0 = func_L01_005A3878(self, vars->f0, vars->f10 * 0.00040000002f);
}
