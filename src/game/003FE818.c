/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/003FE818.c, with the US names. */
#include "common.h"

typedef struct {
    void *f0;
    s32 f4;
    void (*f8)(void *);
} Entry;

typedef struct {
    s32 f0;
    s32 f4;
    Entry *f8;
} Type1;

extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);

// Releases every live entry of the table (through its own callback when it has one, else by
// clearing and freeing the block) and empties the table.
void func_003FE818(Type1 *o) {
    s32 n = o->f0;
    s32 t;
    Entry *e = o->f8;

    for (; t = n, n--, t != 0; e++) {
        if (e->f0 != 0) {
            if (e->f8 != 0) {
                e->f8(e->f0);
            } else {
                func_00403308(e->f0, 0, e->f4);
                func_00403440(e->f0);
            }
            e->f0 = 0;
        }
    }
    o->f0 = 0;
}
