/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[8]; s32 *f8; } Inner;
typedef struct { u16 f0; char _p2[4]; u16 f6; } Ent;
typedef struct { Inner *f0; char _p4[8]; Ent e[32]; } Tab;
typedef struct { s32 a; s32 b; } Pair;


Pair func_01EDACD8(Tab *t, u16 i, s32 a2) {
    Pair tmp = { t->f0->f8[t->e[i].f0], a2 + t->e[i].f6 };
    return tmp;
}
