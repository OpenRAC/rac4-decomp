/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C22B0 */

extern void *func_004FAD00(void *, s32, s32);
extern void *crypto_malloc(void);

typedef struct {
    u8 pad00[0x94];
    u8 *read_buffer;
    s32 read_buffer_size;
} Ssl3State;

typedef struct {
    u8 pad00[0x48];
    u8 *packet;
    u8 pad4C[0x54 - 0x4C];
    Ssl3State *s3;
    u8 pad58[0x114 - 0x58];
    s32 max_read;
} SslConnection;

/* Ensure the buffer has the requested capacity and preserve the cursor offset. */
s32 ssl3_grow_read_buffer(SslConnection *context, s32 requested)
{
    s32 offset = 0;
    s32 relocate = 0;
    u8 *buffer;
    u8 *cursor;

    if (requested <= 0) {
        requested = 0x4805;
    }
    if (context->max_read < requested || context->s3->read_buffer == 0) {
        cursor = context->packet;
        buffer = context->s3->read_buffer;
        if (cursor != 0 && buffer != 0) {
            offset = cursor - buffer;
            relocate = 1;
        }
        if (buffer != 0) {
            buffer = func_004FAD00(buffer, requested, context->s3->read_buffer_size);
        } else {
            buffer = ((u8 *(*)(s32))crypto_malloc)(requested);
        }
        if (buffer == 0) {
            return 0;
        }
        context->s3->read_buffer = buffer;
        context->max_read = requested;
        context->s3->read_buffer_size = requested;
        if (relocate) {
            context->packet = context->s3->read_buffer + offset;
        }
    }
    return 1;
}
