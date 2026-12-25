/* cflags: @ee296 -O2 -G0 */
/* PAL near miss. BYTES 32/128 (16 words differ).
 * Check: python3 tools/check_func.py --version pal func_01EDACD8 nonmatching/pal/net/func_01EDACD8.c --diff */
#include "common.h"

typedef struct { u16 f0; char _p2[4]; u16 f6; } Ent;
typedef struct { s32 f0; u32 f4; s32 *f8; } Table;
typedef struct { Table *f0; u32 f4; char _p8[4]; Ent e[32]; } Map;
typedef struct { s32 a; s32 b; } Pair;

Pair func_01EDACD8(Map *m, u16 i, s32 a2) {
    Pair r;
    Pair p;

    p.a = m->f0->f8[m->e[i].f0];
    p.b = a2 + m->e[i].f6;
    r = p;
    return r;
}
