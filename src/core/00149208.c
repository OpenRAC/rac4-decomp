#include "common.h"

s32 func_00149208(f32 *arg0, s32 arg1)
{
    f32 *p;
    f32 sum;
    f32 acc;
    f32 limit;
    s32 n;
    s32 i;

    n = arg1 - 1;
    sum = 0.0f;
    i = n;
    if (i >= 0) {
        p = (f32 *)((u32)(i * 4) + (u32)arg0);
        do {
            sum += *p;
            i--;
            p--;
        } while (i >= 0);
    }
    limit = sum * 0.05f;

    acc = 0.0f;
    i = n;
    if (i >= 0) {
        p = (f32 *)((u32)(i * 4) + (u32)arg0);
        acc = *p + acc;
        if (!(limit <= acc)) {
            i--;
            p--;
            while (i >= 0) {
                acc += *p;
                if (limit <= acc)
                    break;
                i--;
                p--;
            }
        }
    }
    i += 2;
    return i > 0x4B ? i : 0x4C;
}
