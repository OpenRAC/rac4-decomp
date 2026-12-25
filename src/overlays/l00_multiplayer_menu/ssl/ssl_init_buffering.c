/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C4D48 */

typedef struct {
    char _p0[0x10];
    void *f10;
    void *f14;
} Type1;

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *func_00515CD8(void);
extern void *bio_new(s32);
extern void *bio_pop(void *);
extern void *bio_push(void *, void *);
extern s32 bio_ctrl(void *, s32, s32, s32);
extern s32 func_L00_00516C28(void *, s32, s32, s32);

/* Creates or reuses the connection's write buffer BIO, resets it and sizes it, then pushes it in
   front of the write BIO or pops it off. Returns 1, or 0 on failure. */
s32 ssl_init_buffering(Type1 *ssl, s32 push) {
    void *buffer_bio;

    if (ssl->f14 == 0) {
        buffer_bio = bio_new((s32)func_00515CD8());
        if (buffer_bio == 0) {
            return 0;
        }
        ssl->f14 = buffer_bio;
    } else {
        buffer_bio = ssl->f14;
        if (buffer_bio == ssl->f10) {
            ssl->f10 = bio_pop(buffer_bio);
        }
    }
    bio_ctrl(buffer_bio, 1, 0, 0);
    if (func_L00_00516C28(buffer_bio, 0x75, 0x800, 1) == 0 && func_L00_00516C28(buffer_bio, 0x75, 1, 0) == 0) {
        ERR_put_error(0x14, 0xB8, 0x807, 0, 0);
        return 0;
    }
    if (push != 0) {
        if (ssl->f10 != buffer_bio) {
            ssl->f10 = bio_push(buffer_bio, ssl->f10);
        }
    } else if (ssl->f10 == buffer_bio) {
        ssl->f10 = bio_pop(buffer_bio);
    }
    return 1;
}
