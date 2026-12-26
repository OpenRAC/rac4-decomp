/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 entry_list_append(void *, s32, void *);
extern s32 crypto_pool_alloc(void *, void *, s32);

s32 alg_register_params(s32 method, void *object, u32 *type)
{
    u32 *record;
    s32 result;

    if (type[0] > 0x10 || type[1] > 0xFF || type[2] != 0x40) {
        return 0x21D;
    }
    result = crypto_pool_alloc(object, &record, 0x10);
    if (result == 0) {
        record[0] = type[0];
        record[1] = type[1];
        record[2] = type[2];
        result = entry_list_append(object, method, record);
    }
    return result;
}
