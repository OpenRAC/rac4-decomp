/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 minimum_length;
    s32 caller_buffer;
    s32 pending_offset;
    s32 pending_length;
    s32 pending_return;
    u8 pad28[0x10];
    s32 pending_buffer;
} Ssl2State;

typedef struct {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x34];
    s32 s2;
} Ssl;

extern s32 *libc_errno_ptr(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write(s32, s32, s32);

/* Flushes the pending SSL 2 record to the write BIO. The caller must pass the same buffer and at
   least the same length as before; returns the saved byte count once everything is written, else
   the write result. */
s32 ssl2_write_pending(Ssl *ssl, s32 buf, s32 len) {
    s32 written;

    if (len < ((Ssl2State *)ssl->s2)->minimum_length || ((Ssl2State *)ssl->s2)->caller_buffer != buf) {
        ERR_put_error(0x14, 0xD5, 0x7F, 0, 0);
        return -1;
    }
    while (1) {
        *libc_errno_ptr() = 0;
        if (ssl->write_bio != 0) {
            ssl->rwstate = 2;
            written = bio_write(ssl->write_bio, ((Ssl2State *)ssl->s2)->pending_buffer + ((Ssl2State *)ssl->s2)->pending_offset, ((Ssl2State *)ssl->s2)->pending_length);
        } else {
            ERR_put_error(0x14, 0xD5, 0x104, 0, 0);
            written = -1;
        }
        if (written == ((Ssl2State *)ssl->s2)->pending_length) {
            ((Ssl2State *)ssl->s2)->pending_length = 0;
            ssl->rwstate = 1;
            return ((Ssl2State *)ssl->s2)->pending_return;
        }
        if (written <= 0) {
            return written;
        }
        ((Ssl2State *)ssl->s2)->pending_offset += written;
        ((Ssl2State *)ssl->s2)->pending_length -= written;
    }
}
