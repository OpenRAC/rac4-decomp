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

extern Type1 D_0016F7E0;
extern Type2 D_0016F810;
extern s32 D_0016F880;
extern u128 D_00118250[];
extern u128 D_00119200[];
extern s32 D_0019F2A0;
extern void func_00126E20(s32);
extern void func_001476A0(void *);

/* If D_0016F880 is 0: ORs the qword count of D_00118250..D_00119200 into D_0016F7E0 and D_0016F810, stores their
   fields, calls func_00126E20(0), sets D_0016F880; then passes D_0016F810 (arg0 != 0) or D_0016F7E0 to func_001476A0. */
void func_00147738__pal(s32 arg0) {
    if (D_0016F880 == 0) {
        D_0016F7E0.f0 |= D_00119200 - D_00118250;
        D_0016F7E0.f4 = D_00118250;
        D_0016F7E0.f10 |= 0x7E;
        D_0016F7E0.f14 = &D_0019F2A0;
        D_0016F7E0.f1C = 0x6C7E0080;
        D_0016F810.f0 |= D_00119200 - D_00118250;
        D_0016F810.f4 = D_00118250;
        func_00126E20(0);
        D_0016F880 = 1;
    }
    if (arg0 != 0) {
        func_001476A0(&D_0016F810);
    } else {
        func_001476A0(&D_0016F7E0);
    }
}
