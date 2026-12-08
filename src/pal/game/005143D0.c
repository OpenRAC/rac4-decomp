#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    u8 _p0[0xF4];
    f32 fF4;
};

typedef struct Type2 {
    u8 _p0[0x4D0];
    s32 f4D0;
    u8 _p4D4[0x520 - 0x4D4];
    f32 f520;
    u8 _p524[0x52C - 0x524];
    s16 f52C;
    u8 _p52E[0x1C60 - 0x52E];
    f32 f1C60;
    f32 f1C64;
    u8 _p1C68[0x25C4 - 0x1C68];
    f32 f25C4;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 _p25D0[0x25D8 - 0x25D0];
    s32 f25D8;
    u8 _p25DC[0x2EF0 - 0x25DC];
    Type1 *f2EF0;
} Type2;

extern f32 D_0021DE7C;

extern void func_004796C8(Type1 *arg0, f32 *arg1, f32 *arg2, f32 fparg0, f32 fparg1, f32 fparg2);

void func_005143D0(Type2 *p)
{
    if (p->f25CC == 0x7E || (p->f25CC == 0x99 && p->f25D8 == 0x7E)) {
        func_004796C8(p->f2EF0, &p->f1C60, &p->f1C64, 0.17453292f,
                      D_0021DE7C * 1.5707964f * p->f25C4, D_0021DE7C * 2.0943952f * p->f25C4);
    }
    if (p->f52C != 0 && p->f4D0 == 0) {
        p->f2EF0->fF4 = p->f520;
    }
}
