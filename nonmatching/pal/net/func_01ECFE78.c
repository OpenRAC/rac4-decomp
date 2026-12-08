/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/* PAL SCES_532.85 near draft.
 * BYTES 2/148 (2 words differ).
 * The callback pointer base uses v1 instead of v0 at +0x58 and +0x5C. A valid session must
 * provide a live callback table; slot +0x70 consumes an index byte and writes a word. The PAL
 * installer publishes D_00167F3C at 0x00167FBC; confirm that placement in the data table.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ECFE78__pal nonmatching/pal/net/func_01ECFE78.c --diff
 */
#include "common.h"

typedef struct Type1 { char pad[0x474]; s32 f474; } Sess;
typedef struct Type2 Chan;
typedef struct { Sess *f0; u32 f4; u32 f8; } Out;
typedef struct { char pad[0x70]; s32 (*f70)(s32, u8, u32 *); } Api;
extern Api *D_00167F3C;
extern s32 func_01EA42D8(s32);
extern Chan *func_01ED2458(Sess *);

// Queries the session endpoint and writes the result to the output record.
s32 func_01ECFE78__pal(Sess *s, u32 v, Out *o)
{
    s32 r = 0x17;
    u32 count = 0;

    if (o == NULL) {
        return r;
    }
    o->f0 = s;
    o->f4 = v;
    o->f8 = 0;
    if (s == NULL) {
        return r;
    }
    if (func_01ED2458(s) == NULL) {
        return 0x17;
    }
    r = func_01EA42D8(D_00167F3C->f70(s->f474, v, &count));
    o->f8 = count;
    return r;
}
