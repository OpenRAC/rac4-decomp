/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/crypto/pool_free_all.c, with the US names. */
#include "common.h"
#include "names/game.h"

typedef struct {
    void *block;
    s32 size;
    void (*release)(void *);
} Entry;

typedef struct {
    s32 count;
    s32 f4;
    Entry *entries;
} CryptoPool;

extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

// Releases every live entry of the table (through its own callback when it has one, else by
// clearing and freeing the block) and empties the table.
void pool_free_all(CryptoPool *pool) {
    s32 remaining = pool->count;
    s32 t;
    Entry *entry = pool->entries;

    for (; t = remaining, remaining--, t != 0; entry++) {
        if (entry->block != 0) {
            if (entry->release != 0) {
                entry->release(entry->block);
            } else {
                mem_set_checked(entry->block, 0, entry->size);
                lib_free(entry->block);
            }
            entry->block = 0;
        }
    }
    pool->count = 0;
}
