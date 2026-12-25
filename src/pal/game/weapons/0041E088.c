/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0xD4];
    u8 *kinds;
} Table;

typedef struct {
    u8 pad0[2];
    u8 kind;
} Particle;

u32 D_0021E508[2] = { 0x80805040, 0x40007EFF };
extern Table D_00270A18;
extern void func_0041CA60(Moby *, vu0_q, vu0_q);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern Particle *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Bursts at three joints of an object and throws sparks behind it. */
void func_0041E088(Moby *moby, s32 sparks, s32 bursts) {
    vu0_q center, point, step;
    s32 i, n;

    func_0046D258(moby, 0, &center);
    step = vu0_zero_r();
    for (i = 2; i < 5; i++) {
        if (bursts != 0) {
            func_0046D258(moby, i, &point);
            func_00493E80(&point, 2, 0.4f, 0.4f, D_0021E508[0], 0, func_00472E40(5), step, 0.0f, 0);
            {
                vu0_q from = center;
                vu0_q way = unit_of(vu0_sub_xyz(point, from));

                func_0041CA60(moby, point, way);
            }
        }
    }
    if (sparks != 0) {
        vu0_q *axes = moby->axes;

        for (n = 0; n < 1; n++) {
            Particle *spark;

            func_00473078(&point, 0.0f, 0.25f);
            point = vu0_add_xyz(point, center);
            func_00473078(&step, 0.0f, 0.25f);
            step = scaled(vu0_scale_xyz(vu0_add_xyz(step, axes[1]), vu0_const_x(0xBF800000)), func_00472EB8(2.4f, 15.0f) * 0.020000001f);
            spark = func_00495C00(&point, &step, (func_00472E70(13, 23) * 5 + 2) / 6, func_00472E70(-2, 2),
                func_00472E40(3) != 0 ? D_0021E508[0] : 0x7F002FFF, D_0021E508[func_00472E40(2)], 0,
                func_00472EB8(0.15f, 0.25f) * 210000.0f, 0.1f, 15.0f);
            if (spark != 0) {
                spark->kind = D_00270A18.kinds[0];
            }
        }
    }
}
