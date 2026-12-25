/* Not matching yet: BYTES 14/180 (4 words differ) (tools/try_func.py func_L01_004EE520 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    f32 (*f18)(void *);
} Type3;

typedef struct {
    u8 pad0[0x4C];
    Type3 *f4C;
    u8 pad50[0x3C0];
    vu0_q f410[3];
} Type2;

typedef struct {
    u8 pad0[0xB8];
    void *fB8;
} Type1;

/* Turns the object's axes round the vertical by the angle that its own handler gives. */
void func_L01_004EE520(Type1 *source, Type2 *self) {
    f32 pair[2];
    s32 vf15;
    vu0_q *axes;
    u64 lo;
    vu0_q hi;

    vu0_sin_cos(self->f4C->f18(source->fB8), pair, vf15);
    self->f410[0] = vu0_set_xyz(self->f410[0], vu0_join(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    axes = self->f410;
    lo = vu0_xy_zero();
    hi = vu0_z_const(0x3F800000);
    axes[2] = vu0_join(lo, hi);
    axes[1] = vu0_cross_xyz(axes[0], axes[2], axes[0]);
}
