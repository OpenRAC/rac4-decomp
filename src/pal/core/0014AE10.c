#include "common.h"

/* Fills arg3/arg4 (at most arg6 entries) with arg0[i]/arg1[i], then products and differences of entries 1 and 2 apart; with 10 or more, keeps only entries whose arg3 is above 0.05. */
void func_0014AE10__pal(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3, f32 *arg4, s32 *arg5, s32 arg6, f32 unused) {
    s32 count = 0;
    s32 n;
    s32 i;
    s32 kept;

    n = (arg6 < arg2) ? arg6 : arg2;
    for (i = 0; i < n; i++) {
        arg3[count] = arg0[i];
        arg4[count] = arg1[i];
        count++;
    }
    n = (arg6 - count < arg2 - 1) ? arg6 - count : arg2 - 1;
    for (i = 0; i < n; i++) {
        arg3[count] = arg0[i + 1] * arg0[i];
        arg4[count] = arg1[i + 1] - arg1[i];
        count++;
    }
    n = (arg6 - count < arg2 - 2) ? arg6 - count : arg2 - 2;
    for (i = 0; i < n; i++) {
        arg3[count] = arg0[i + 2] * arg0[i];
        arg4[count] = arg1[i + 2] - arg1[i];
        count++;
    }
    *arg5 = count;
    if (count >= 10) {
        kept = 0;
        for (i = 0; i < count; i++) {
            if (0.05f < arg3[i]) {
                arg3[kept] = arg3[i];
                arg4[kept] = arg4[i];
                kept++;
            }
        }
        *arg5 = kept;
    }
}
