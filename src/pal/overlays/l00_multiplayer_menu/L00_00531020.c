/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F4D20. */
#include "common.h"

typedef struct {
    u32 count;
    u32 value;
    s32 length;
} PalRecordOptions;

extern s32 func_003FE8B0(void *context, PalRecordOptions **output, s32 size);
extern s32 func_003FE6F0(void *context, void *target, PalRecordOptions *options);

s32 func_L00_00531020(void *target, void *context, const PalRecordOptions *options)
{
    PalRecordOptions *prepared;
    s32 status;

    if (options->count > 0x10 || options->value > 0xFF || options->length != 0x20) {
        return 0x21D;
    }
    status = func_003FE8B0(context, &prepared, 0x10);
    if (status != 0) {
        return status;
    }
    prepared->count = options->count;
    prepared->value = options->value;
    prepared->length = options->length;
    return func_003FE6F0(context, target, prepared);
}
