#include "common.h"

typedef struct {
    f32 lo;
    f32 hi;
} Range;

extern f32 func_00472EB8(f32, f32);
extern Range D_00221608;
extern Range D_00221610;

void func_L01_00441A08(u8 *arg0) {
    f32 *p;
    s32 i;

    p = (f32 *)(*(u8 **)(arg0 + 0xAC) + 0x80);
    i = 3;
    do {
        i--;
        p[-4] += p[0];
        if (p[-4] >= 1.0f) {
            p[-4] = 0.0f;
            p[0] = func_00472EB8(D_00221608.lo, D_00221608.hi) * 0.020000001f;
            p[-8] = func_00472EB8(D_00221610.lo, D_00221610.hi);
        }
        p++;
    } while (i >= 0);
}
