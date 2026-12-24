/* Not matching yet: BYTES 2/288 (tools/try_func.py func_L02_0047E998 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));
extern f32 func_00453BA0(f32);

static __inline__ void sin_cos(f32 angle, f32 *out) {
    s32 vf15;
    vu0_q v = vu0_call_c60(angle, vf15);
    vu0_q p = (vu0_q)__builtin_prot3w((u128)v);
    out[0] = vec_x(v);
    out[1] = vec_x(p);
}

static __inline__ vu0_q move_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %2" : "=j"(d) : "0"(d), "j"(s));
    return d;
}

/* Get the world position of spark point `index` on two rings around a moby. */
void func_L02_0047E998(u8 *moby, vu0_q *out, s32 index) {
    vu0_q offset;
    f32 t[2];
    s32 ring;
    u8 segment;
    f32 angle, radius, base;

    if (index >= 6) {
        segment = index - 6;
        ring = 1;
    } else {
        segment = index;
        ring = 0;
    }
    base = segment;
    base = base + base + ring;
    angle = func_00453BA0(*(f32 *)(moby + 0xF8) + 0.5235988f * base);
    radius = 1.2f;
    if (ring) {
        radius = 2.5f;
    }
    sin_cos(angle, t);
    offset = move_xyz(offset, vu0_pack(vu0_pair_floats(t[1] * radius, t[0] * radius), vu0_pair_const(0, 0)));
    *out = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
    *out = vu0_add_z(*out, vu0_const_x(0x3EE66666));
}
