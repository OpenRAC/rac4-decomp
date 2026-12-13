/* PAL SCES_532.85 near miss. SIZE ours 80 / disc 72. BYTES 8/80 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0048F600 nonmatching/pal/game/func_0048F600.c --diff
 */
#include "common.h"
typedef struct {
    u16 kind, pad;
    int value;
} Entry;
typedef struct {
    u8 pad[0x3024];
    int count;
    Entry *items;
} Table;
extern Table *D_002215D8;
int func_0048F600(u16 index) {
    Table *t = D_002215D8;
    Entry *e;
    if (!t || t->count < index)
        return -1;
    e = (Entry *)((u32)(index * 8) + (u32)t->items);
    if (e->kind != 0x100)
        return -1;
    return e->value;
}
