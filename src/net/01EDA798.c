/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[4]; u16 f4; char _p6[2]; s32 *f8; } TabUs;
typedef struct { s32 a; s32 b; } PairUs;

extern PairUs D_00199038;

PairUs func_01EDA798(TabUs *t, u16 i, s32 a2) {
    PairUs r;
    if (t == 0) {
        return D_00199038;
    }
    if (i >= t->f4) {
        return D_00199038;
    }
    r.a = t->f8[i];
    r.b = a2;
    return r;
}
