/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    s32 f38;
} Ssl2State;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    u8 pad1C[0x34];
    s32 f50;
} Ssl;

extern s32 *func_0011A1A0(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write(s32, s32, s32);

/* Flushes the pending SSL 2 record to the write BIO. The caller must pass the same buffer and at
   least the same length as before; returns the saved byte count once everything is written, else
   the write result. */
s32 ssl2_write_pending(Ssl *ssl, s32 buf, s32 len) {
    s32 written;

    if (len < ((Ssl2State *)ssl->f50)->f14 || ((Ssl2State *)ssl->f50)->f18 != buf) {
        ERR_put_error(0x14, 0xD5, 0x7F, 0, 0);
        return -1;
    }
    while (1) {
        *func_0011A1A0() = 0;
        if (ssl->f10 != 0) {
            ssl->f18 = 2;
            written = bio_write(ssl->f10, ((Ssl2State *)ssl->f50)->f38 + ((Ssl2State *)ssl->f50)->f1C, ((Ssl2State *)ssl->f50)->f20);
        } else {
            ERR_put_error(0x14, 0xD5, 0x104, 0, 0);
            written = -1;
        }
        if (written == ((Ssl2State *)ssl->f50)->f20) {
            ((Ssl2State *)ssl->f50)->f20 = 0;
            ssl->f18 = 1;
            return ((Ssl2State *)ssl->f50)->f24;
        }
        if (written <= 0) {
            return written;
        }
        ((Ssl2State *)ssl->f50)->f1C += written;
        ((Ssl2State *)ssl->f50)->f20 -= written;
    }
}
