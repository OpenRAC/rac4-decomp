/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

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
void pool_free_all(CryptoPool *o) {
    s32 n = o->count;
    s32 t;
    Entry *e = o->entries;

    for (; t = n, n--, t != 0; e++) {
        if (e->block != 0) {
            if (e->release != 0) {
                e->release(e->block);
            } else {
                mem_set_checked(e->block, 0, e->size);
                lib_free(e->block);
            }
            e->block = 0;
        }
    }
    o->count = 0;
}
