/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

s32 D_002223A8 = 0;
extern s32 D_002239D0;
extern s32 func_004534D0(s32 *);
extern s32 func_00472590(s32, s32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* A vector of zeros. */
static __inline__ void clear(vu0_q *v) {
    u64 zero = vu0_pair_const(0, 0);

    *v = vu0_join(zero, zero);
}

static __inline__ void add_to(vu0_q *v, vu0_q a) {
    *v = vu0_add_xyz(*v, a);
}

static __inline__ void scale_by(vu0_q *v, vu0_q s) {
    *v = vu0_scale_xyz(*v, s);
}

/* Picks a random angle in radians. */
static __inline__ void turn_at(f32 *angle) {
    *angle = func_00472590(0, 0x168);
    *angle *= 0.017453292f;
}

static __inline__ vu0_q between(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(a, b);
}

static __inline__ void burst_offset(vu0_q *out, f32 radius, f32 yaw, f32 pitch) {
    *out = func_004FE850(&D_002239D0, radius, yaw, pitch);
}

/* Spawns a burst of sparks flying in random directions from the moby, then three glows at its centre. */
void func_L01_004E0228(u8 *moby) {
    f32 size;
    vu0_q velocity[1];
    vu0_q origin;
    vu0_q drag;
    s32 i;

    size = 2.5f;
    origin = *(vu0_q *)(moby + 0x10);
    clear(velocity);
    if (func_004534D0(&D_002223A8)) {
        D_002223A8 = 0x168;
    }
    drag = vu0_const_x(0xBCA3D70A);
    for (i = 0; i < 10; i++) {
        vu0_q position;
        f32 yaw;
        f32 pitch;

        turn_at(&yaw);
        turn_at(&pitch);
        burst_offset(&position, size * 0.35f, yaw, pitch);
        add_to(&position, origin);
        velocity[0] = between(position, origin);
        scale_by(velocity, drag);
        func_L00_00617B48(&position, velocity, func_00472590(0x14, 0x1E), 0x80404020, 0x23, 0x7F, 0, 6,
                          size * 0.3f * 210000.0f, size * 0.1f * 210000.0f, 0.0f);
    }
    for (i = 0; i < 3; i++) {
        func_L00_00617B48(&origin, velocity, func_00472590(0x14, 0x1E), 0x80804020, 0x23, 0x7F, 0, 2,
                          size * 0.5f * 210000.0f, size * 0.1f * 210000.0f, 0.0f);
    }
}
