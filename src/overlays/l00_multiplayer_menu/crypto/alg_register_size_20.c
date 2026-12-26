/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 crypto_pool_alloc(s32, s32 *, s32);
extern s32 entry_list_append(s32, s32, s32);

/* Accepts only the number 0x14 (else 0x21D) and adds it to the context under `key` as a pool
   record. */
s32 alg_register_size_20(s32 key, s32 context, const s32 *size)
{
    s32 buffer;
    s32 value = *size;
    s32 result;

    if (value != 0x14) {
        return 0x21D;
    }
    result = crypto_pool_alloc(context, &buffer, 8);
    if (result == 0) {
        *(s32 *)buffer = value;
        return entry_list_append(context, key, buffer);
    }
    return result;
}
