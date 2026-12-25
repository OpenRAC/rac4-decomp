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

extern Type1 D_0016F830;
extern Type2 D_0016F860;
extern s32 D_0016F884;
extern u128 D_00119200[];
extern u128 D_0011A160[];
extern s32 D_0019F2A0;
extern void func_00126E20(s32);
extern void func_001476A0(void *);

/* Initialize both packets once and submit the selected one. */
void func_00147810__pal(s32 arg0)
{
    if (D_0016F884 == 0) {
        D_0016F830.f0 |= (s32)((u32)D_0011A160 - (u32)D_00119200) >> 4;
        D_0016F830.f4 = D_00119200;
        D_0016F830.f10 |= 0x7E;
        D_0016F830.f14 = &D_0019F2A0;
        D_0016F830.f1C = 0x6C7E0080;
        D_0016F860.f0 |= (s32)((u32)D_0011A160 - (u32)D_00119200) >> 4;
        D_0016F860.f4 = D_00119200;
        func_00126E20(0);
        D_0016F884 = 1;
    }
    if (arg0 != 0) {
        func_001476A0(&D_0016F860);
    } else {
        func_001476A0(&D_0016F830);
    }
}
