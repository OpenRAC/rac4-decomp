/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 crypto_pool_alloc(s32, s32 *, s32);
extern s32 entry_list_append(s32, s32, s32);

s32 alg_register_size_20(s32 method, s32 object, const s32 *type)
{
    s32 buffer;
    s32 value = *type;
    s32 result;

    if (value != 0x14) {
        return 0x21D;
    }
    result = crypto_pool_alloc(object, &buffer, 8);
    if (result == 0) {
        *(s32 *)buffer = value;
        return entry_list_append(object, method, buffer);
    }
    return result;
}
