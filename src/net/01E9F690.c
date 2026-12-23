/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; char _p8[0xAC]; s32 fB4; } Type1;
typedef struct { s32 f0; s32 f4; } Type2;
extern s32 func_01E9F728(s32 *, s32, s32);
extern s32 D_00167F20;
extern void (*D_00167F1C)(Type1 *, Type2 *, s32);

/* Records the argument and the global setting, runs the optional hook, then hands over to the next stage. */
s32 func_01E9F690(Type1 *a0, Type2 *a1, s32 a2) {
    s32 v;
    a0->f0 = a2;
    v = D_00167F20;
    a1->f0 = 1;
    a0->fB4 = v;
    if (D_00167F1C != 0) {
        D_00167F1C(a0, a1, v);
        if (a1->f0 == 0) {
            return 0;
        }
    }
    return func_01E9F728(&a1->f4, a0->f4, a2);
}
