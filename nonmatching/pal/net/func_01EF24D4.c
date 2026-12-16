/* cflags: @ee296 -Os -G0 */
/* PAL SCES_532.85 near miss. BYTES 24/180 (8 words differ).
 * First differing words at +0x4, +0x8, +0xC, +0x10.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EF24D4 nonmatching/pal/net/func_01EF24D4.c --diff
 */
#include "common.h"
typedef struct { s32 a, b; } Pair;
typedef struct { Pair items[128]; s32 count; } Table;
extern s32 func_01EEE13C(void);
extern s32 func_01EF0550(s32, s32);
void func_01EF24D4(Table *p, s32 arg) {
    s32 i;
    s32 pool, n;
    if (arg) {
        pool = arg;
        goto ready;
    }
    pool = func_01EEE13C();
ready:
    n = p->count;
    for (i = 0; i < n; i++) {
        func_01EF0550(pool, p->items[i].a);
        p->items[i].a = 0;
        func_01EF0550(pool, p->items[i].b);
        p->items[i].b = 0;
        n = p->count;
        p->items[i].a = 0;
        p->items[i].b = 0;
    }
    p->count = 0;
}
