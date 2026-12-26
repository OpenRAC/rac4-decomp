/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 crypto_pool_alloc(void *, s32 **, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 entry_list_append(void *, s32, void *);

/* Allocates an 8-byte pool record holding a copy of a buffer (pointer and length pair) and adds
   it to the context under `key`. Returns 0 or an error code. */
s32 alg_register_buffer(s32 key, void *context, s32 *source)
{
    s32 *record;
    s32 result;

    result = crypto_pool_alloc(context, &record, 8);
    if (result == 0) {
        result = pool_alloc_copy(context, record, source[0], source[1]);
        if (result == 0) {
            record[1] = source[1];
            result = entry_list_append(context, key, record);
        }
    }
    return result;
}
