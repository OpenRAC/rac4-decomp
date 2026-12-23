/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515E18. */
#include "common.h"

extern void *func_004033B0(s32);
extern void func_00403330(void *, void *, s32);
extern void func_00403440(void *);
typedef struct { s32 n; u32 cap; u32 d; } S;

s32 func_00413998__pal(S *s, s32 b, s32 a, s32 c) {
    s32 n = s->n;
    s32 cap = n + 10;
    s32 t = cap * 3;
    if (s->cap < n + 1) {
        u32 d = (u32)func_004033B0(t << 2);
        if (d == 0) {
            return 600;
        }
        func_00403330((void *)d, (void *)s->d, (s->n * 3) << 2);
        func_00403440((void *)s->d);
        s->d = d;
        s->cap = cap;
        n = s->n;
    }
    *(s32 *)(((n * 3) << 2) + s->d) = a;
    *(s32 *)(((s->n * 3) << 2) + s->d + 4) = b;
    *(s32 *)(((s->n++ * 3) << 2) + s->d + 8) = c;
    return 0;
}
