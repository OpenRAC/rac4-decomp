/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C22B0 */

extern void *func_004FAD00(void *, s32, s32);
extern void *crypto_malloc(void);

typedef struct {
    u8 pad00[0x94];
    u8 *f94;
    s32 f98;
} Type1;

typedef struct {
    u8 pad00[0x48];
    u8 *f48;
    u8 pad4C[0x54 - 0x4C];
    Type1 *f54;
    u8 pad58[0x114 - 0x58];
    s32 f114;
} Type2;

/* Ensure the buffer has the requested capacity and preserve the cursor offset. */
s32 func_L00_004FE0B0(Type2 *context, s32 requested)
{
    s32 offset = 0;
    s32 relocate = 0;
    u8 *buffer;
    u8 *cursor;

    if (requested <= 0) {
        requested = 0x4805;
    }
    if (context->f114 < requested || context->f54->f94 == 0) {
        cursor = context->f48;
        buffer = context->f54->f94;
        if (cursor != 0 && buffer != 0) {
            offset = cursor - buffer;
            relocate = 1;
        }
        if (buffer != 0) {
            buffer = func_004FAD00(buffer, requested, context->f54->f98);
        } else {
            buffer = ((u8 *(*)(s32))crypto_malloc)(requested);
        }
        if (buffer == 0) {
            return 0;
        }
        context->f54->f94 = buffer;
        context->f114 = requested;
        context->f54->f98 = requested;
        if (relocate) {
            context->f48 = context->f54->f94 + offset;
        }
    }
    return 1;
}
