/* Not matching yet: SIZE ours 144 / disc 148 (tools/try_func.py func_L01_0048B7A8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xDA0];
    vu0_q before;
    vu0_q end;
    vu0_q after;
} Owner;

/* The point t of the way from a to b, xyz lanes. acc stands for ACC, as in vu0_spin. */
static __inline__ vu0_q lerp_xyz(vu0_q a, vu0_q b, vu0_q t) {
    s32 acc;
    __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a));
    __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
    __asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
    return a;
}

void func_L01_0048B7A8(Owner *owner, vu0_q *path, s32 i, vu0_q *out, f32 t) {
    vu0_q a, b;
    s32 count = *(s32 *)path;

    if (i >= count) {
        a = owner->end;
        b = owner->after;
    } else if (i == count - 2) {
        vu0_q *p = ((vu0_q *)((i << 4) + (s32)path));
        vu0_q *q = ((vu0_q *)((i << 4) + (s32)path));
        a = p[1];
        b = q[2];
    } else if (i == count - 1) {
        b = owner->end;
        a = path[i + 1];
    } else {
        if (i < 0) {
            a = owner->before;
        } else {
            a = path[i + 1];
        }
        b = path[i + 2];
    }
    *out = lerp_xyz(a, b, vu0_float_x(t));
}
