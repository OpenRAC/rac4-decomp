/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 crypto_pool_alloc(void *, void **, s32);
extern void mem_copy_checked(void *, void *, s32);
extern s32 entry_list_append(void *, s32, void *);

/* Allocates a 4-byte pool record, copies `source` into it and adds it to the context under
   `key`. Returns 0 or an error code. */
s32 param_u32_create(s32 key, void *context, void *source)
{
    void *record;
    s32 result;

    result = crypto_pool_alloc(context, &record, 4);
    if (result == 0) {
        mem_copy_checked(record, source, 4);
        result = entry_list_append(context, key, record);
    }
    return result;
}
