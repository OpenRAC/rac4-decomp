/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 crypto_pool_alloc(void *, u32 **, s32);
extern s32 entry_list_append(void *, s32, void *);

/* Adds a copy of a number of at most 0x400 to the context under `key`; returns 0x201 when it
   is larger. */
s32 func_003FD2B8__pal(s32 key, void *context, u32 *value)
{
    u32 *record;
    s32 result;

    if (*value > 0x400) {
        return 0x201;
    }
    result = crypto_pool_alloc(context, &record, 4);
    if (result != 0) {
        return result;
    }
    *record = *value;
    return entry_list_append(context, key, record);
}
