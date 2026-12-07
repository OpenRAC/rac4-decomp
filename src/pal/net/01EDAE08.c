/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 f0; char _p2[6]; } Ent;
typedef struct { s32 f0; u32 f4; char _p8[4]; Ent e[32]; } Map;
typedef struct { s32 a; s32 b; } Pair;

extern u16 func_01EDAD58(Map *m, u16 id);
extern Pair func_01EDACD8(Map *m, u16 i, s32 a2);
extern Pair D_001990B8;

/* Looks up the entry of id in the map and returns its pair with arg2, or the default pair. */
Pair func_01EDAE08(Map *m, u16 id, s32 a2) {
    u16 i;

    if (m == 0 || a2 == 0) {
        return D_001990B8;
    }
    i = func_01EDAD58(m, id);
    if (i != 0xFFFF) {
        return func_01EDACD8(m, i, a2);
    }
    return D_001990B8;
}
