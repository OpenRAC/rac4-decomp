/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F4D20. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u32 count;
    u32 value;
    s32 length;
} PalRecordOptions;

extern s32 crypto_pool_alloc(void *context, PalRecordOptions **output, s32 size);
extern s32 entry_list_append(void *context, void *target, PalRecordOptions *options);

s32 alg_register_params_32(void *target, void *context, const PalRecordOptions *options)
{
    PalRecordOptions *prepared;
    s32 status;

    if (options->count > 0x10 || options->value > 0xFF || options->length != 0x20) {
        return 0x21D;
    }
    status = crypto_pool_alloc(context, &prepared, 0x10);
    if (status != 0) {
        return status;
    }
    prepared->count = options->count;
    prepared->value = options->value;
    prepared->length = options->length;
    return entry_list_append(context, target, prepared);
}
