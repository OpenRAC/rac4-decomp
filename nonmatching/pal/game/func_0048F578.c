/* PAL SCES_532.85 near miss. SIZE ours 80 / disc 72. BYTES 8/80 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0048F578 nonmatching/pal/game/func_0048F578.c --diff
 */
#include "common.h"
typedef struct {
    u16 type;
    u8 pad[10];
    s32 index;
    u8 rest[16];
} Entry;
typedef struct {
    u8 pad[0x3014];
    s32 count;
    Entry *entries;
} Table;
extern Table *D_002215D8;
s32 func_0048F578(u16 id) {
    Table *t = D_002215D8;
    Entry *e;
    if (!t || t->count < id)
        return -1;
    e = &t->entries[id];
    if (e->type != 5)
        return -1;
    return e->index;
}
