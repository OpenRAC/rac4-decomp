#include "common.h"

s32 func_00149208(f32 *arg0, s32 arg1) {
    s32 last = arg1 - 1;
    s32 i;
    f32 limit = 0.0f;
    f32 sum;

    i = last;
    while (i >= 0) {
        limit += arg0[i--];
    }
    limit *= 0.05f;
    sum = 0.0f;
    i = last;
    while (i >= 0) {
        sum += arg0[i];
        if (limit <= sum) {
            break;
        }
        i--;
    }
    i += 2;
    if (i < 76) {
        i = 76;
    }
    return i;
}
