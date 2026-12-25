/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[8]; s32 *f8; } Inner;
typedef struct { u16 f0; char _p2[6]; } Ent;
typedef struct { Inner *f0; char _p4[8]; Ent e[32]; } Tab;
typedef struct { s32 a; s32 b; } Pair;

/* Returns the table word selected by entry i, paired with arg2. */
Pair func_01EDAF20(Tab *record, u16 i, s32 data) {
    Pair r;
    Pair tmp;
    tmp.a = record->f0->f8[record->e[i].f0];
    tmp.b = data;
    r = tmp;
    return r;
}
