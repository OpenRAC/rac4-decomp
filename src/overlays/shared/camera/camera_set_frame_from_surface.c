/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 pad0[0xE0]; vu0_q normal; } Normal;
typedef struct { u8 pad0[0x40]; vu0_q q40; u8 pad50[0xA0]; Normal *ground; u8 padF4[0x37]; u8 b12B; } Inner;
typedef struct { u8 pad0[0x54]; vu0_q *axis; u8 pad58[0xF8]; Inner inner; u8 pad27C[0x1F0]; } Entry;
extern Entry mp_players[];

/* A vector with x, y and z cleared. */
static __inline__ vu0_q cleared_xyz(void) {
    vu0_q zero;
    __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
    return zero;
}

/* Scales x, y and z by Q. */
static __inline__ vu0_q scale_q(vu0_q v) {
    __asm__("vmulq.xyz %0, %0, Q" : "+j"(v));
    return v;
}

/* Reads the x lane's word. */
static __inline__ s32 word_x(vu0_q v) {
    s32 bits;
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(v));
    return bits;
}

/* Builds an object's frame and position from the surface normal under it. */
void camera_set_frame_from_surface(u8 *obj) {
    vu0_q saved[1];
    vu0_q cleared[1];
    vu0_q n;
    vu0_q side;
    vu0_q *unit;
    vu0_q *sideUnit;
    s32 bits, acc;
    vu0_q kept;
    Inner *s;
    vu0_q up;
    vu0_q ones, weight, normal, sum, y, z, scaled, nv;

    s = &mp_players[*(s32 *)(obj + 0x94)].inner;
    ones = vu0_ones();
    weight = vu0_copy(ones);
    normal = s->ground->normal;
    ones = vu0_sum_acc(vu0_mul(normal, normal), ones, acc);
    n = normal;
    bits = word_x(ones);
    unit = &n;
    vu0_start_unit(ones, saved);
    if (bits) {
        __asm__("vwaitq" : : );
        *unit = scale_q(*unit);
    } else {
        n = cleared[0] = cleared_xyz();
    }
    kept = n;
    nv = kept;
    if (s->b12B == 1) {
        scaled = vu0_scale_xyz(kept, vu0_const_x(0x3F400000));
    } else {
        scaled = vu0_scale_xyz(kept, vu0_const_x(0x3FCCCCCD));
    }
    *(vu0_q *)(obj + 0x30) = vu0_add_xyz(s->q40, scaled);
    y = *mp_players[*(s32 *)(obj + 0x94)].axis;
    y = vu0_cross_xyz(y, nv, y);
    side = y;
    sum = vu0_reduce_xyz(vu0_square(y), weight);
    bits = word_x(sum);
    sideUnit = &side;
    vu0_start_unit(sum, saved);
    if (bits) {
        __asm__("vwaitq" : : );
        *sideUnit = scale_q(*sideUnit);
    } else {
        side = cleared[0] = cleared_xyz();
    }
    up = side;
    z = vu0_cross_xyz(nv, up, nv);
    *(vu0_q *)(obj + 0x20) = kept;
    *(vu0_q *)(obj + 0x10) = up;
    *(vu0_q *)(obj + 0x40) = *(vu0_q *)(obj + 0x0) = z;
}
