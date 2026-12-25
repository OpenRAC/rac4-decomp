/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q *f0;
} OriginPointer;

extern vu0_q D_00220EE0[];
OriginPointer joint_spark_axis = { D_00220EE0 };
extern u8 *D_00298B0C[];

extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L01_00464780(vu0_q, vu0_q, s32, f32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* A vector turned by the three rows of a basis. */
static __inline__ vu0_q turned(const vu0_q *basis, const vu0_q *v) {
    vu0_q m[4], r[1];

    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    m[3] = vu0_unit_r();
    r[0] = vu0_turn4(*v, m);
    return r[0];
}

/* Throws a spark, or one time in five a chunk, out of joint 1 of a moby along its upward direction. */
void moby_joint_spark_emit(Moby *moby) {
    vu0_q position, velocity, direction;

    func_0046D258(moby, 1, &position);
    func_00473078(&velocity, 0.125f, 0.25f);
    direction = unit_of(vu0_add_xyz(velocity, turned(moby->basis, joint_spark_axis.f0)));
    velocity = vu0_scale_xyz(direction, vu0_float_x(func_00472EB8(3.5f, 6.5f) * 0.020000001f));
    if (func_00472E40(5) == 0) {
        func_L01_00464780(position, velocity, 0x50, 30.0f, 1.0f);
    } else {
        s32 life = (func_00472E70(0x21, 0x2F) * 5 + 2) / 6;
        f32 size = 21000.0f;
        u8 *particle = func_00495C00(&position, &velocity, life, func_00472E70(-1, 2), 0x7F666666, 0x7F666666, size, size, 30.0f, 0);

        if (particle != 0) {
            particle[9] = 0x12;
            particle[2] = D_00298B0C[0][func_00472E70(1, 3)];
            particle[3] = 0x44;
        }
    }
}
