/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct S_004F62B0 { void *p; s32 n; } S_004F62B0;
typedef struct E_003FEBB8 { void *h; s32 n; void *fn; } E_003FEBB8;
typedef struct T_003FEBB8 { u32 n; s32 pad; E_003FEBB8 *e; } T_003FEBB8;

/* Finds the pool record that tracks pointer a1.
 * Parameters: a0 is the pool (count at +0, records at +8), a1 the buffer. Returns the record, or 0 when a1 is null or not tracked. */
S_004F62B0 *pool_find_tracked_buffer(void *pool, void *buf)
{
    T_003FEBB8 *list = pool;
    u32 remaining;
    E_003FEBB8 *entry;

    if (buf == 0) {
        return 0;
    }
    remaining = list->n;
    entry = list->e;
    while (remaining-- > 0) {
        if (entry->h == buf) {
            return (S_004F62B0 *)entry;
        }
        entry++;
    }
    return 0;
}
