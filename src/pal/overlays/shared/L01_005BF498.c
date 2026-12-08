#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u128 f10;
    u128 f20;
    s32 f30;
    s32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    f32 f44;
} Type1;

extern void func_0048EBC0(u8 *arg0, u8 *arg1);
extern s32 func_0048EC60(void *arg0);

// Initialise the record: fill f10 from arg1, keep a copy in f20, store arg1 in f0, and set the scalars from the arguments.
void func_L01_005BF498(Type1 *arg0, u128 *arg1, s32 arg2, f32 arg3, f32 arg4) {
    u8 *temp = (u8 *)&arg0->f10;

    func_0048EBC0(temp, (u8 *)arg1);
    arg0->f34 = arg2;
    arg0->f44 = arg4;
    arg0->f38 = arg3 * arg3;
    arg0->f0 = *arg1;
    arg0->f20 = arg0->f10;
    arg0->f30 = 0;
    arg0->f3C = 0;
    arg0->f3E = func_0048EC60(temp);
    arg0->f42 = -1;
    arg0->f40 = -1;
}
