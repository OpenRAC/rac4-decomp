/* Not matching yet: SIZE ours 632 / disc 636 (tools/try_func.py func_L01_00427F68 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Link;

typedef struct {
    u8 pad0[0x2EF0];
    Link *f2EF0;
} Hero;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x34 - 8];
    f32 f34;
    s32 f38;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

extern s32 D_00222728;
extern Hero *func_00510C58(u32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ s32 ring_colour(f32 fade) {
    s32 top = 0x75;
    return ((s32)(top * fade) << 24) | 0xAD7EC;
}

// Draw the five fading rings around the hero's link while the effect has frames left.
void func_L01_00427F68(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q m[4];
    vu0_q ring[4];
    Hero *hero;
    s32 i;

    if (vars->f38 > 0) {
        vu0_q *rows;

        hero = func_00510C58(vars->f4);
        m[0] = moby->rows[0];
        rows = moby->rows;
        m[1] = rows[1];
        m[2] = rows[2];
        vu0_store_unit(&m[3]);
        if (hero != 0) {
            u64 xy = vu0_pair_const(0, 0);
            u64 zw = vu0_pair_const(0x3F800000, 0);

            m[3] = vu0_add_xyz(hero->f2EF0->f10, vu0_pack(xy, zw));
        }
        m[0] = vu0_scale_xyz(m[0], vu0_const_x(0x3FC00000));
        m[1] = vu0_scale_xyz(m[1], vu0_const_x(0x3FC00000));
        m[2] = vu0_scale_xyz(m[2], vu0_const_x(0xC0800000));
        for (i = 0; i < 5; i++) {
            f32 t;
            f32 fade;

            ring[0] = m[0];
            ring[1] = m[1];
            ring[2] = m[2];
            ring[3] = m[3];
            t = vars->f34;
            if (t < 0.0f) t += 30.0f;
            t += i * 10.0f;
            if (t > 30.0f) t -= 30.0f;
            t /= 30.0f;
            ring[0] = vu0_scale_xyz(ring[0], vu0_float_x(t + t));
            ring[1] = vu0_scale_xyz(ring[1], vu0_float_x(t + t));
            ring[3] = vu0_add_z(ring[3], vu0_float_x(-t));
            fade = (1.5f - t) * (vars->f38 / 30.0f);
            func_L00_005B7820(&D_00222728, ring, 0x2B, ring_colour(fade), 6, 0, 4.0f);
        }
        vars->f34 += 1.0f;
        vars->f38--;
        if (vars->f34 > 30.0f) vars->f34 = 0.0f;
    }
}
