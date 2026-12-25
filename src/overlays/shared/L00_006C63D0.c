/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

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
extern void moby_align_to_up(Type1 *, vu0_q *, vu0_q *, f32, f32, f32, vu0_q *);

/* Tilts the player toward a reference up vector and keeps the point above the feet in place. */
void func_L00_006C63D0(Type1 *p)
{
    vu0_q mtx[4];
    vu0_q newOff[1];
    vu0_q up[1];
    vu0_q oldOff;
    vu0_q k;
    f32 hi;
    vu0_q off;
    vu0_q way;
    f32 lo;
    u64 zero;

    zero = vu0_pair_const(0, 0);
    up[0] = vu0_join(zero, vu0_pair_const(0x3F800000, 0));
    k = vu0_join(zero, vu0_pair_const_q(0x3F4CCCCD, 0));
    hi = D_0021DDEC * 0.035f * p->f25C4;
    way = k;
    off = vu0_turn4(way, p->f20);
    oldOff = newOff[0] = off;
    lo = D_0021DDEC * 0.3f * p->f25C4;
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
    moby_align_to_up(p, up, mtx, hi, lo, 0.0f, 0);
    if (p->f1AE0 != 0) {
        p->f1A60 = vu0_turn(p->f1A60, mtx);
    }
    if (p->f2659 == 1 && p->f2FE != 0) {
        off = vu0_turn4(k, mtx);
        newOff[0] = off;
        p->fA0 = vu0_sub_xyz(p->fA0, off);
        way = oldOff;
        p->fA0 = vu0_add_xyz(p->fA0, way);
    }
}
