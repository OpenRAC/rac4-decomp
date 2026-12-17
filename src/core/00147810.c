/* cflags: -G0 -fno-opt-stack */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    void *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void *f14;
    s32 f18;
    s32 f1C;
} Type1;

typedef struct {
    s32 f0;
    void *f4;
} Type2;

extern Type1 D_0016F7B0;
extern Type2 D_0016F7E0;
extern s32 D_0016F804;
extern u128 D_00119200[];
extern u128 D_0011A160[];
extern s32 D_0019F220;
extern void func_00126E20(s32);
extern void func_001476A0(void *);

/* Initialize both packets once and submit the selected one. */
void func_00147810(s32 arg0)
{
    if (D_0016F804 == 0) {
        D_0016F7B0.f0 |= (s32)((u32)D_0011A160 - (u32)D_00119200) >> 4;
        D_0016F7B0.f4 = D_00119200;
        D_0016F7B0.f10 |= 0x7E;
        D_0016F7B0.f14 = &D_0019F220;
        D_0016F7B0.f1C = 0x6C7E0080;
        D_0016F7E0.f0 |= (s32)((u32)D_0011A160 - (u32)D_00119200) >> 4;
        D_0016F7E0.f4 = D_00119200;
        func_00126E20(0);
        D_0016F804 = 1;
    }
    if (arg0 != 0) {
        func_001476A0(&D_0016F7E0);
    } else {
        func_001476A0(&D_0016F7B0);
    }
}
