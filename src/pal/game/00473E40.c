/* cflags: @divpad */
#include "common.h"

extern void *func_00510BE8(s32 arg0);
extern s32 func_00527340(void *unused, s32 kind);
extern s32 func_005481A8(u8 *a0, s32 a1, s32 a2);

typedef struct {
    s32 unk0;
    f32 weights[20];
} Type1;

/* Splits total over 20 slots by weight / sum of weights, via func_005481A8, skipping slots func_00527340 flags. */
void func_00473E40(Type1 *a0, s32 total)
{
    f32 sum;
    f32 scale;
    u8 *hero;
    s32 i;
    s32 j;

    sum = 0.0f;
    for (j = 0; j < 20; j++) {
        sum += a0->weights[j];
    }
    scale = 1.0f / sum;
    hero = func_00510BE8(0);
    for (i = 0; i < 20; i++) {
        s32 amount = (f32)total * a0->weights[i] * scale;
        if (!func_00527340(hero, i)) {
            func_005481A8(*(u8 **)(hero + 0x26E4), i, amount);
        }
    }
}
