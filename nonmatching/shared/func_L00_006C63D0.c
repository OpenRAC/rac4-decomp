/* Not matching yet: BYTES 103/556 (31 words differ) (tools/try_func.py func_L00_006C63D0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    u8 _p0[0x20];
    vu0_q f20[4];
    vu0_q f60[3];
    u8 _p90[0xA0 - 0x90];
    vu0_q fA0;
    u8 _pB0[0x250 - 0xB0];
    vu0_q f250;
    u8 _p260[0x270 - 0x260];
    vu0_q f270;
    u8 _p280[0x2CC - 0x280];
    f32 f2CC;
    u8 _p2D0[0x2FE - 0x2D0];
    s16 f2FE;
    u8 _p300[0x3D6 - 0x300];
    s16 f3D6;
    u8 _p3D8[0x1A60 - 0x3D8];
    vu0_q f1A60;
    u8 _p1A70[0x1AE0 - 0x1A70];
    s32 f1AE0;
    u8 _p1AE4[0x25C4 - 0x1AE4];
    f32 f25C4;
    u8 _p25C8[0x2659 - 0x25C8];
    u8 f2659;
} Type1;

extern f32 D_0021DDEC;
extern void func_L00_006C59E0(Type1 *, vu0_q *, vu0_q *, s32, f32, f32, f32);

static __inline__ vu0_q turn_copy(vu0_q v, const vu0_q *m) {
    vu0_q p = vu0_copy(v);
    return vu0_turn4(p, m);
}

/* Tilts the player toward a reference up vector and keeps the point above the feet in place. */
void func_L00_006C63D0(Type1 *p)
{
    vu0_q mtx[4];
    vu0_q newOff[1];
    vu0_q up[1];
    vu0_q oldOff[1];
    vu0_q k;
    f32 hi;
    f32 lo;
    u64 zero;

    zero = vu0_pair_const(0, 0);
    up[0] = vu0_join(zero, vu0_pair_const(0x3F800000, 0));
    k = vu0_from_quad(vu0_join(zero, vu0_pair_const(0x3F4CCCCD, 0)));
    hi = D_0021DDEC * 0.035f * p->f25C4;
    lo = D_0021DDEC * 0.3f * p->f25C4;
    oldOff[0] = newOff[0] = turn_copy(k, p->f20);
    up[0] = p->f250;
    if (p->f2659 == 2) {
        up[0] = vu0_scale_xyz(p->f270, vu0_const_x(0xBF800000));
    }
    if (p->f2659 == 1 && (p->f2FE < 10 || p->f2CC < 1.0f)) {
        up[0] = p->f250;
    }
    if (p->f2FE != 0 && p->f3D6 != 0) {
        lo = D_0021DDEC * 0.001f * p->f25C4;
        hi = lo;
    }
    if (p->f1AE0 != 0) {
        p->f1A60 = vu0_turn(p->f1A60, p->f60);
    }
    func_L00_006C59E0(p, up, mtx, 0, hi, lo, 0.0f);
    if (p->f1AE0 != 0) {
        p->f1A60 = vu0_turn(p->f1A60, mtx);
    }
    if (p->f2659 == 1 && p->f2FE != 0) {
        newOff[0] = vu0_turn4(k, mtx);
        p->fA0 = vu0_sub_xyz(p->fA0, newOff[0]);
        p->fA0 = vu0_add_xyz(p->fA0, oldOff[0]);
    }
}
