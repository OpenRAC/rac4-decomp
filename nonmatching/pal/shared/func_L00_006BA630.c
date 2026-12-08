/* Not matched: PAL SCES_532.85.
 * BYTES 2/416 (2 words differ).
 * Only the scratch register of the vec_z pextuw/mtc1 at +0x110/+0x114 differs ($v0 here, $v1 in retail):
 * it is the only integer value in its block, so local-alloc always picks $v0.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_006BA630 nonmatching/pal/shared/func_L00_006BA630.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    u8 _p0[0xA0];
    union {
        vu0_q q;
        f32 f[4];
    } fA0;
    u8 _pB0[0x3FE - 0xB0];
    s16 f3FE;
    s16 f400;
    u8 _p402[0x440 - 0x402];
    vu0_q f440;
    u8 _p450[0x4A0 - 0x450];
    s32 f4A0;
    s32 f4A4;
    f32 f4A8;
    s32 f4AC;
    s32 f4B0;
    u8 _p4B4[0x4C4 - 0x4B4];
    s32 f4C4;
    u8 _p4C8[0x504 - 0x4C8];
    s32 f504;
    u8 _p508[0x1D0E - 0x508];
    u8 f1D0E;
    u8 _p1D0F[0x25CC - 0x1D0F];
    s32 f25CC;
    u8 _p25D0[0x25D4 - 0x25D0];
    s32 f25D4;
} Type1;

extern s32 func_005164E0(Type1 *, vu0_q, s32 *, vu0_q *, s32 *, f32 *, s32 *, s32, s32, s32);
extern void func_L00_006BA3F0(Type1 *);

// Clears +0x4AC; in the states that allow it, probes with func_005164E0 from the position at +0xA0
// and, when the hit is not too far above or below, records it at +0x440..+0x4C4 and sets +0x4AC.
// Then runs func_L00_006BA3F0.
void func_L00_006BA630(Type1 *p)
{
    s32 hit;
    vu0_q pos;
    s32 a;
    f32 b;
    s32 c;
    s32 st;
    s32 cc;
    f32 dz;

    p->f4AC = 0;
    if (p->f3FE != 0) {
        return;
    }
    st = p->f25D4;
    if (st == 2 || st == 0 || st == 1 || st == 6 || (cc = p->f25CC) == 1 ||
        ((cc == 0x28 || cc == 0x29 || cc == 0x3F) && (p->f4B0 != 0 || p->f504 != 0)) ||
        (st == 4 && (p->f1D0E != 0 || p->f400 != 0))) {
        if (func_005164E0(p, p->fA0.q, &hit, &pos, &a, &b, &c, 0, 0, 0)) {
            cc = p->f25CC;
            if (cc == 0x28) {
                return;
            }
            if (cc == 0x3F && p->f504 != 0 && hit == p->f4A0) {
                return;
            }
            dz = p->fA0.f[2] - vec_z(pos);
            if (dz > -0.5f && (dz < 0.57f || p->f400 != 0)) {
                p->f440 = pos;
                p->f4A0 = hit;
                p->f4A4 = a;
                p->f4A8 = b;
                p->f4C4 = c;
                p->f4AC = 1;
            }
        }
        func_L00_006BA3F0(p);
    }
}
