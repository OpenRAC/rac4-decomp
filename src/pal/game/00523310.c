#include "common.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct PlayerOps PlayerOps;
struct PlayerOps {
    char _p0[0x3C];
    s32 (*f3C)(void *, s32, s32, s32, s32);
};

typedef struct {
    u8 pad00[0x14];
    PlayerOps *ops;
    u8 pad18[0x188];
    u128 f1A0;
    u8 pad1B0[0x8];
    f32 f1B8;
    u8 pad1BC[0x1FE];
    s16 f3BA;
    u8 pad3BC[0x76];
    u8 f432;
    u8 pad433[0x215];
    s32 f648;
    u8 pad64C[0x14B8];
    s32 f1B04;
    u8 pad1B08[0x186];
    u8 f1C8E;
    u8 pad1C8F[0x7D];
    u8 f1D0C;
    u8 pad1D0D[0x60B];
    s32 f2318;
    u8 pad231C[0x2A8];
    f32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    s32 f25D0;
    u8 pad25D4[0x8D];
    u8 f2661;
    u8 pad2662[0x77A];
    s32 f2DDC;
    u8 pad2DE0[0x28];
    f32 f2E08;
} PlayerState;

extern u128 func_004FF0F0(u128, f32);
extern s32 func_00513728(void *, s32);
extern void func_0051C2E8(void *, s32, f32);
extern void func_00524030(void *, s32, s32, s32, f32);
extern f32 D_0021DE7C;
extern s32 D_00220C64;

/* Clears +0x2DDC and calls func_0051C2E8; then, depending on the f32s at +0x2E08 and +0x1B8, calls the f3C method of
 * p->ops with 2, 3 or 0 and on success calls func_00524030 with id 7 (and 0x56), 9, or func_00513728(p, 0). */
void func_00523310(PlayerState *p)
{
    s32 n;

    p->f2DDC = 0;
    func_0051C2E8(p, 0, 1.0f);
    if (p->f2E08 > 0.3f && p->f3BA == 0) {
        if (p->f432 != 0 || p->f2661 != 0) {
            p->ops->f3C(p, 2, 1, 0, 1);
            return;
        }
        if (p->ops->f3C(p, 2, 0, 0, 1) != 0) {
            p->f25D0 = 1;
            n = 7;
            if (p->f1D0C >= 5) {
                n = 12;
            }
            func_00524030(p, 7, D_00220C64, 0, n);
            if (p->f2318 == 2) {
                func_00524030(p, 0x56, D_00220C64, 0, n);
            }
            p->f1C8E = 1;
        }
        return;
    }
    if ((D_0021DE7C * 3.0f * p->f25C4 < p->f1B8 && p->f1D0C >= 3) || p->f25CC == 0x10) {
        if (p->ops->f3C(p, 3, 0, 0, 1) != 0) {
            func_00524030(p, 9, 0, 0, -1.0f);
            p->f1A0 = func_004FF0F0(p->f1A0, D_0021DE7C * 5.0f * p->f25C4);
        }
    } else if (p->f1D0C >= 11 || (p->f648 & 2)) {
        p->f1B04 = 0;
        if (p->ops->f3C(p, 0, 0, 0, 1) != 0) {
            func_00524030(p, func_00513728(p, 0), 0, 0, -2.0f);
        }
    }
}
