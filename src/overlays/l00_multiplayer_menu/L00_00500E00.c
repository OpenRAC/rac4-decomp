/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C5000). */
typedef struct S_004C4F48B { s32 pad[0x28]; void *fA0; } S_004C4F48B;
typedef struct Type2 {
    s32 pad0[0x21];
    void *f84;
    s32 pad1[0x15];
    S_004C4F48B *fDC;
} Type2;

extern s32 func_L00_00528670(void *, void *);

s32 func_L00_00500E00(Type2 *arg0, void *arg1) {
    void *v;
    if (arg1 == 0) {
        func_L00_004F84C8(0x14, 0xCA, 0x23, 0, 0);
        return 0;
    }
    if (arg0->f84 == 0 || arg0->f84 == arg0->fDC->fA0) {
        v = func_L00_004FF228();
        if (v == 0) {
            func_L00_004F84C8(0x14, 0xCA, 0x21, 0, 0);
            return 0;
        }
        if (arg0->f84 != 0) {
            func_L00_004FF298(arg0->f84);
        }
        arg0->f84 = v;
        return func_L00_00528670(v, arg1);
    }
    return func_L00_00528670(arg0->f84, arg1);
}
