/* Not matching yet: BYTES 145/560 (tools/try_func.py func_L00_00608F78 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef union Grav {
    vu0_q q;
    f32 f[4];
} Grav;

extern s32 D_0021DE10;
extern Grav D_00222580;
extern f32 D_002225A0;
extern void func_00490AC8(void *);
extern f32 func_L00_005F0328(vu0_q);

static inline s32 outside(vu0_q p, f32 floor) {
    return vec_z(p) < floor || vec_x(p) < 0.0f || vec_y(p) < 0.0f || vec_x(p) > 1024.0f || vec_y(p) > 1024.0f;
}

static inline s32 below(f32 a, f32 b) {
    return a < b;
}

static inline s32 changed(vu0_q p, s32 x, s32 y) {
    return x != (s32)vec_x(p) || y != (s32)vec_y(p);
}

/* Move a falling particle by its velocity and gravity; free it below its floor or off the map. */
void func_L00_00608F78(u8 *e) {
    f32 floor = *(f32 *)(e + 0x3C);
    vu0_q *vel = (vu0_q *)(e + 0x30);
    vu0_q step, old, next;
    Grav *g;
    s32 x, y;
    f32 h;

    if (D_0021DE10 == 0xF) {
        if (!(u8)below(*(f32 *)(e + 0x18), floor)) goto body;
        goto remove;
    } else if ((u8)outside(*(vu0_q *)(e + 0x10), floor)) {
        goto remove;
    }
body:
    g = &D_00222580;
    step = vu0_add_xyz(*vel, g->q);
    next = *(vu0_q *)(e + 0x20);
    x = (s32)vec_x(next);
    y = (s32)vec_y(next);
    next = vu0_add_xyz(next, step);
    *(vu0_q *)(e + 0x20) = next;
    *(vu0_q *)(e + 0x10) = vu0_add_xyz(*(vu0_q *)(e + 0x10), step);
    if (*(s16 *)(e + 0xA) != 2) {
        if ((u8)changed(next, x, y)) {
            h = func_L00_005F0328(next);
            floor = D_002225A0 > h ? D_002225A0 : h;
            if ((u8)below(*(f32 *)(e + 0x28), floor)) {
            remove:
                func_00490AC8(e);
                return;
            }
        }
    }
    *vel = vu0_sub_z(*vel, vu0_const_x(0x3B326750));
    *vel = vu0_set_w(*vel, vu0_upper((u64)vu0_bits(floor + g->f[2]) << 32));
}
