#include "common.h"

typedef struct {
    f32 lo;
    f32 hi;
} Range;

extern f32 func_004725D8(f32, f32);
extern Range D_00221960;
extern Range D_00221968;

void func_L01_00472AB8(u8 *arg0) {
    f32 *p;
    s32 i;

    p = (f32 *)(*(u8 **)(arg0 + 0xAC) + 0x60);
    i = 3;
    do {
        i--;
        p[-4] += p[0];
        if (p[-4] >= 1.0f) {
            p[-4] = 0.0f;
            p[0] = func_004725D8(D_00221960.lo, D_00221960.hi) * 0.016666668f;
            p[-8] = func_004725D8(D_00221968.lo, D_00221968.hi);
        }
        p++;
    } while (i >= 0);
}
