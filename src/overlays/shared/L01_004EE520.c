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

/* Points a vector along an angle on the ground plane; w stays as it is. */
static __inline__ void set_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Turns the object's axes round the vertical by the angle that its own handler gives. */
void func_L01_004EE520(Type1 *source, Type2 *self) {
    vu0_q *axes;
    u64 lo;
    vu0_q hi;

    set_direction(&self->f410[0], self->f4C->f18(source->fB8));
    lo = vu0_xy_zero();
    hi = vu0_z_const(0x3F800000);
    axes = self->f410;
    axes[2] = vu0_join(lo, hi);
    axes[1] = vu0_cross_xyz(axes[0], axes[2], axes[0]);
}
