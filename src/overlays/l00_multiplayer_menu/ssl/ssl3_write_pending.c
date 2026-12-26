/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Ssl3State {
    u8 pad0[0xA4];
    s32 write_left;
    s32 write_offset;
    s32 write_buffer;
    u8 padB0[0xE8 - 0xB0];
    s32 pending_total;
    s32 pending_type;
    s32 pending_return;
    s32 pending_buffer;
} Ssl3State;

typedef struct Ssl {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[0x4];
    s32 rwstate;
    u8 pad1C[0x54 - 0x1C];
    s32 s3;
} Ssl;

extern s32 *libc_errno_ptr(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write(s32, s32, s32);

/* Flushes the buffered SSL 3 record to the write BIO. The type and buffer must match the pending
   write; returns the saved byte count when done, else the write result. */
s32 ssl3_write_pending(Ssl *ssl, s32 type, s32 buf, s32 len) {
    Ssl3State *state;
    s32 written;

    state = ((Ssl3State *)ssl->s3);
    if (len < state->pending_total || state->pending_buffer != buf || state->pending_type != type) {
        ERR_put_error(0x14, 0xA0, 0x7F, 0, 0);
        return -1;
    }
    while (1) {
        *libc_errno_ptr() = 0;
        if (ssl->write_bio != 0) {
            ssl->rwstate = 2;
            written = bio_write(ssl->write_bio, ((Ssl3State *)ssl->s3)->write_buffer + ((Ssl3State *)ssl->s3)->write_offset, ((Ssl3State *)ssl->s3)->write_left);
        } else {
            ERR_put_error(0x14, 0xA0, 0x80, 0, 0);
            written = -1;
        }
        if (written == ((Ssl3State *)ssl->s3)->write_left) {
            ((Ssl3State *)ssl->s3)->write_left = 0;
            ssl->rwstate = 1;
            return ((Ssl3State *)ssl->s3)->pending_return;
        }
        if (written <= 0) {
            return written;
        }
        ((Ssl3State *)ssl->s3)->write_offset += written;
        ((Ssl3State *)ssl->s3)->write_left -= written;
    }
}
