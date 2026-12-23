/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050C9E8. */
#include "common.h"

typedef struct {
    char _p0[0x30];
    u8 *f30;
} S;

typedef struct {
    u8 *f0;
    u32 f4;
} O;

s32 func_0040A568__pal(S *s, O *out, u32 n) {
    u8 *p = s->f30;
    u32 i;

    if (p[0] != 0 || p[1] != 1) {
        return 0x20C;
    }
    for (i = 2; i < n; i++) {
        if (p[i] != 0xFF) {
            break;
        }
    }
    i++;
    if (i > n || p[i - 1] != 0) {
        return 0x20C;
    }
    out->f4 = n - i;
    out->f0 = s->f30 + i;
    return 0;
}
