/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[4]; u16 f4; char _p6[2]; s32 *f8; } Tab;
typedef struct { s32 a; s32 b; } Pair;

extern Pair D_001990B8;

/* Returns word i of the table paired with arg2, or the default pair when the table is null or i is out of range. */
Pair func_01EDA798__pal(Tab *t, u16 i, s32 a2) {
    Pair r;
    if (t == 0) {
        return D_001990B8;
    }
    if (i >= t->f4) {
        return D_001990B8;
    }
    r.a = t->f8[i];
    r.b = a2;
    return r;
}
