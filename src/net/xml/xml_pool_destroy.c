/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct PoolBlock { char _p0[0x10]; struct PoolBlock *next; } PoolBlock;
extern void (*xml_free_func)(void *);
/* Frees every block of a pool chain. */
void xml_pool_destroy(PoolBlock *block) {
    while (block != 0) {
        PoolBlock *next = block->next;
        xml_free_func(block);
        block = next;
    }
}
