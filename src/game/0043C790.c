/* cflags: -O2 -G8 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 f0;
    u8 f2;
    u8 pad3[0xD];
    u8 f10[0x60];
    u8 f70[0x70];
} Type3;

typedef struct {
    u128 q0;
    u8 pad10[0x2A0];
    Type3 f2B0;
    u128 f390;
    u128 f3A0;
    u128 f3B0;
    u8 pad3C0[0xB0];
} Type1;

typedef struct {
    u128 q0;
    u128 q10;
    u128 q20;
    u128 q30;
    u8 pad40[0x54];
    s32 f94;
} Type2;

extern Type1 D_00229C80[];
extern s32 func_0043B9C0(Type2 *, void *);
extern s32 func_0043BB50(Type2 *, void *);

// Run one of two updates on the entry selected by arg0->f94; on success copy arg0's four quadwords into it and clear its flags.
void func_0043C790(Type2 *arg0) {
    Type3 *s = &D_00229C80[arg0->f94].f2B0;
    s32 r;

    if (s->f2 == 0) {
        r = func_0043B9C0(arg0, s->f10);
    } else {
        r = func_0043BB50(arg0, s->f70);
    }
    if (r != 0) {
        Type1 *d = &D_00229C80[arg0->f94];
        d->f390 = arg0->q0;
        d->f3A0 = arg0->q10;
        d->f3B0 = arg0->q20;
        d->q0 = arg0->q30;
        s->f0 = 0;
        s->f2 = 0;
    }
}
