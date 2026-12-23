/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F6BF0. */
#include "common.h"

typedef struct S { u8 pad[0x30]; s32 *a; struct S *b; } S;
s32 func_003FD5F8(S *);
s32 func_003FD630__pal(void *);
s32 func_00407A68__pal(void *, void *, void *, void *, void *, void *);

s32 func_003FF668__pal(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    s32 r;

    r = func_003FD5F8(a0);
    if (r != 0) {
        return r;
    }
    r = func_003FD630__pal(a4);
    if (r != 0) {
        return r;
    }
    return func_00407A68__pal(a0, a1, a2, a3, a4, a5);
}
