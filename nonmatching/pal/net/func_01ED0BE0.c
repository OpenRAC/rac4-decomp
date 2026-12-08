/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 104 / disc 108.
 * A separate null-base exit avoids forming a pointer from a null table and restores the
 * unsigned full-width index contract. The retail branch-likely and pointer-result register
 * remain different. Requires a live channel and an in-bounds unsigned row offset. Shared
 * callers still need the wider index declaration.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED0BE0__pal nonmatching/pal/net/func_01ED0BE0.c --diff
 */
#include "common.h"

typedef struct Type1 Sess;
typedef struct Type2 {
    char pad0[0x10];
    u32 f10;
    u32 f14;
    char pad18[0x60];
    u8 f78;
    char pad79[0xF];
    u16 *f88;
} Chan;
extern Chan *func_01ED2458(Sess *);

// Returns the indexed row in the active channel's table.
u16 *func_01ED0BE0__pal(Sess *s, u32 index)
{
    Chan *c = func_01ED2458(s);
    u16 *p;

    if (c == NULL) {
        return NULL;
    }
    if (c->f78 == 0xFF) {
        return NULL;
    }
    if (index >= c->f10) {
        return NULL;
    }
    p = c->f88;
    if (p == NULL) {
        return NULL;
    }
    return p + index * c->f14;
}
