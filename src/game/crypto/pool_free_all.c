/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/crypto/pool_free_all.c, with the US names. */
#include "common.h"
#include "names/game.h"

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
extern void lib_free(void *);

// Releases every live entry of the table (through its own callback when it has one, else by
// clearing and freeing the block) and empties the table.
void pool_free_all(Type1 *pool) {
    s32 remaining = pool->f0;
    s32 t;
    Entry *entry = pool->f8;

    for (; t = remaining, remaining--, t != 0; entry++) {
        if (entry->f0 != 0) {
            if (entry->f8 != 0) {
                entry->f8(entry->f0);
            } else {
                func_00403308(entry->f0, 0, entry->f4);
                lib_free(entry->f0);
            }
            entry->f0 = 0;
        }
    }
    pool->f0 = 0;
}
