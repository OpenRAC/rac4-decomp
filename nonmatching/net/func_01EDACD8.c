/* Not matching yet: BYTES 52/128 (21 words differ) (tools/try_func.py func_01EDACD8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[8]; s32 *f8; } Inner;
typedef struct { u16 f0; char _p2[4]; u16 f6; } Ent;
typedef struct { Inner *f0; char _p4[8]; Ent e[32]; } Tab;
typedef struct { s32 a; s32 b; } Pair;

static __inline__ Pair pair(s32 a, s32 b) {
    Pair p;

    p.a = a;
    p.b = b;
    return p;
}

/* Returns the table word selected by entry i, paired with arg2 moved by the entry's offset. */
Pair func_01EDACD8(Tab *t, u16 i, s32 a2) {
    Pair r;
    Pair tmp;
    s32 *word;
    s32 b;
    Ent *e;

    word = &t->f0->f8[t->e[i].f0];
    tmp.b = a2 + t->e[i].f6;
    tmp.a = *word;
    r = tmp;
    return r;
}
