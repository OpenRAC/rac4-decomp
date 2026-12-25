/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x9C];
    s16 f_bc;
} Moby;

typedef struct {
    u8 pad0[0x18];
    f32 top;
} Band;

typedef struct {
    u8 pad0[0x2B0];
    Band *f2B0;
} Info;

extern Info *func_L01_006AE9E8(Moby *);
extern s32 *class_vtable_get(s32, s32, s32);
extern f32 D_003AB640[];

/* The square of the distance between two points, seen from above. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q way = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xy(vu0_mul(way, way));
    return vu0_read_x(sum[0]);
}

/* Whether two points are at most the reach of a kind apart, seen from above. */
static __inline__ s32 is_beyond(vu0_q a, vu0_q b, const s32 *kind) {
    f32 distance = flat_square(a, b);
    return distance > D_003AB640[*kind];
}

/* Whether a point lies outside the height band under a ceiling. */
static __inline__ s32 is_outside(vu0_q pos, f32 top) {
    f32 height = top - vec_z(pos);
    s32 outside = 0;

    if (height < -1.0f || height > 5.0f) {
        outside = 1;
    }
    return outside;
}

/* Returns whether the moby is within its class range of the object and within its height band. */
s32 func_L01_004DBC38(Moby *object, Moby *moby) {
    Info *info = func_L01_006AE9E8(moby);
    s32 *kind = class_vtable_get(moby->f_bc, 6, 0xD0);
    vu0_q pos = object->pos;

    if ((u8)is_beyond(pos, moby->pos, kind)) {
        return 0;
    }
    return !is_outside(pos, vu0_load_f(&info->f2B0->top));
}
