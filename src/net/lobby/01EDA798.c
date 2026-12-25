/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[4]; u16 f4; char _p6[2]; s32 *f8; } TabUs;
typedef struct { s32 a; s32 b; } PairUs;

extern PairUs D_00199038;

/* Returns the pair of the table's i-th entry and the given word, or a default pair when the
   table is null or i is out of range. */
PairUs func_01EDA798(TabUs *table, u16 i, s32 data) {
    PairUs r;
    if (table == 0) {
        return D_00199038;
    }
    if (i >= table->f4) {
        return D_00199038;
    }
    r.a = table->f8[i];
    r.b = data;
    return r;
}
