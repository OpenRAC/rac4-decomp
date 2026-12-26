/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C21E0 */

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(void);
extern s32 ssl3_grow_read_buffer(void *, s32);

typedef struct {
    u8 pad0[0x94];
    u8 *read_buffer;
    u8 pad98[0xAC - 0x98];
    void *write_buffer;
    u32 write_buffer_size;
} Ssl3State;

typedef struct {
    u8 pad0[0x48];
    u8 *packet;
    u8 pad4C[0x54 - 0x4C];
    Ssl3State *s3;
    u8 pad58[0x110 - 0x58];
    u32 max_write;
    s32 max_read;
} SslConnection;

/* Prepare the connection buffers and set the current receive pointer. */
s32 ssl3_setup_buffers(SslConnection *self)
{
    void *buffer;
    u32 length;
    u32 size;

    if (self->s3->read_buffer == 0 && ssl3_grow_read_buffer(self, self->max_read) == 0) {
        goto failure;
    }
    if (self->s3->write_buffer == 0) {
        length = self->max_write;
        if (length - 1 >= 0x4000) {
            self->max_write = 0x4000;
            length = 0x4000;
        }
        size = length + 0x39;
        buffer = ((void *(*)(u32))crypto_malloc)(size);
        if (buffer == 0) {
            goto failure;
        }
        self->s3->write_buffer = buffer;
        self->s3->write_buffer_size = size;
    }
    self->packet = self->s3->read_buffer;
    return 1;

failure:
    ERR_put_error(20, 157, 33, 0, 0);
    return 0;
}
