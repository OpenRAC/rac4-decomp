/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9E710(void *arg0);
extern u32 func_01EA9BC8(void);

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x98];
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    u8 fD4[0x74];
    u32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
} Type1;

extern Type2 *D_00167F40;

/* Zeroes and initializes a 0x164-byte context struct, chooses an initial id/port, and calls func_01E9E710. */
s32 func_01EA2750(Type1 *arg0) {
    if (arg0 == NULL) {
        return 0x17;
    }
    func_0011A518(arg0, 0, 0x164);
    arg0->f4 = 0x100;
    arg0->f8 = 0;
    if (D_00167F40 != NULL) {
        arg0->f148 = D_00167F40->f84 + 1;
    } else {
        arg0->f148 = (func_01EA9BC8() % 1000U) + 6000;
    }
    arg0->fA4 = 0;
    arg0->fAC = 0;
    arg0->fB4 = 0;
    arg0->fBC = 0;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->f14C = 0;
    arg0->f150 = 0;
    arg0->f158 = 1;
    arg0->f154 = 0;
    arg0->f15C = 0x2000;
    arg0->f160 = 0x2000;
    func_01E9E710(arg0->fD4);
    arg0->f0 = 1;
    return 0;
}
