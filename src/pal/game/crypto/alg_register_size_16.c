/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 entry_list_append(void *, s32, void *);
extern s32 crypto_pool_alloc(void *, void *, s32);

/* Stores a 4-byte record holding 16 (probably a block or key size) in the context list under
   method. Returns 0 or an error. */
s32 alg_register_size_16(s32 method, void *context)
{
    s32 *size_record;
    s32 result;

    result = crypto_pool_alloc(context, &size_record, 4);
    if (result == 0) {
        *size_record = 0x10;
        result = entry_list_append(context, method, size_record);
    }
    return result;
}
