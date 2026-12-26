/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 crypto_pool_alloc(void *, u32 **, s32);
extern s32 entry_list_append(void *, s32, void *);

/* Checks a parameter triple (at most 0x10, at most 0xFF, exactly 0x20; else 0x21D) and adds a
   copy of it to the context under `key`. */
s32 alg_register_params_32(s32 key, void *context, u32 *params)
{
    u32 *record;
    s32 result;

    if (params[0] > 0x10 || params[1] > 0xFF || params[2] != 0x20) {
        return 0x21D;
    }
    result = crypto_pool_alloc(context, &record, 0x10);
    if (result == 0) {
        record[0] = params[0];
        record[1] = params[1];
        record[2] = params[2];
        result = entry_list_append(context, key, record);
    }
    return result;
}
