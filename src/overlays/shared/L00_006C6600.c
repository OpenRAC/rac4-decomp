#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    u8 _p0[0xB0];
    vu0_q fB0;
    f32 fC0;
    f32 fC4;
    u8 _pC8[0x3D6 - 0xC8];
    s16 f3D6;
    u8 _p3D8[0x25C4 - 0x3D8];
    f32 f25C4;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 _p25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 _p25D8[0x2659 - 0x25D8];
    u8 f2659;
    u8 _p265A[0x266D - 0x265A];
    u8 f266D;
    u8 _p266E[0x2F10 - 0x266E];
    s32 f2F10;
} Type1;

extern f32 D_0021DDEC;
extern f32 D_0021DDF4;
extern s32 D_0021DDB8;
extern u8 D_002204C9;

extern f32 func_00475D98(f32 *position, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit);
extern void func_0051B730(Type1 *, f32, f32, f32);
extern void func_L00_006C63D0(Type1 *);

// Picks the mode (1 while +0x3D6 is set, else +0x2659). Mode 0 returns early for some +0x25CC/+0x25D4
// values, or when +0x266D is clear, D_002204C9 is set and +0x2F10 & 7 differs from D_0021DDB8 & 7; else it
// eases +0xC0 and +0xC4 towards zero with func_00475D98 and applies them with func_0051B730.
// Modes 1 and 2 call func_L00_006C63D0.
void func_L00_006C6600(Type1 *p)
{
    s32 mode;
    s32 cc;
    vu0_q v;

    mode = p->f2659;
    if (p->f3D6 != 0) {
        mode = 1;
    }
    switch (mode) {
    case 0:
        cc = p->f25CC;
        if (cc == 0x24 || cc == 0x25) {
            return;
        }
        if (p->f25D4 == 0x11 || cc == 0x76 || cc == 0x30 || cc == 0x2C || cc == 0x2B) {
            return;
        }
        if (p->f266D == 0 && D_002204C9 != 0) {
            if ((p->f2F10 & 7) != (D_0021DDB8 & 7)) {
                return;
            }
        }
        v = p->fB0;
        func_00475D98((f32 *)&v, &p->fC0, 0, 0.0f, D_0021DDEC * 0.015f * p->f25C4,
                      D_0021DDEC * 0.3f * p->f25C4, D_0021DDF4 * 5.2359877f * p->f25C4);
        func_00475D98((f32 *)&v + 1, &p->fC4, 0, 0.0f, D_0021DDEC * 0.015f * p->f25C4,
                      D_0021DDEC * 0.3f * p->f25C4, D_0021DDF4 * 5.2359877f * p->f25C4);
        func_0051B730(p, p->fC0, p->fC4, 0.0f);
        break;
    case 1:
    case 2:
        func_L00_006C63D0(p);
        break;
    }
}
