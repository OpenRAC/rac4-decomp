/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u32 D_001B2420[];

s32 func_01EABDA0(s32 *out) {
    u32 arr[100];
    u32 *src;
    u32 a;
    u32 b;
    s32 i;
    s32 j;
    s32 q;
    s32 idx;

    i = 0;
    src = D_001B2420;
    do {
        arr[i] = *(u32 *)(((i) << 2) + (u32)src);
        i++;
    } while (i < 100);
    for (i = D_001B2420[100] - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            a = arr[j];
            b = arr[j + 1];
            if (b < a) {
                arr[j] = b;
                arr[j + 1] = a;
            }
        }
    }
    idx = 1;
    q = D_001B2420[100] / 20;
    if (q > 0)
        idx = q;
    *out = arr[idx];
    return 0;
}
