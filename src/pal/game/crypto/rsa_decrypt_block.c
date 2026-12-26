/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00517308. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    s32 buffer;
    u32 block_size;
    s32 used;
    char _p3C[4];
    s32 (**methods)(void *, s32 *, s32);
} RsaObject;

extern s32 alg_vt8_call_checked_b(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked_b(void *, s32, s32 *, s32, s32, s32);
extern void *mem_copy_checked(void *, void *, u32);

/* Decrypts the buffered block, removes the padding and copies the message to dst with its
   length. Returns 0x20C for a bad length and 0x218 when dst is too small. */
s32 rsa_decrypt_block(RsaObject *rsa, void *dst, u32 *length, u32 max_length, s32 a4, s32 a5) {
    s32 message[2];
    s32 block_length;
    s32 y;
    s32 error;

    error = alg_vt8_call_checked_b(rsa, rsa->buffer, &block_length, rsa->block_size, rsa->buffer, rsa->used, 0, a5);
    if (error != 0) {
        return error;
    }
    error = alg_vtC_call_checked_b(rsa, 0, &y, 0, 0, a5);
    if (error != 0) {
        return error;
    }
    rsa->used = 0;
    error = rsa->methods[1](rsa, message, block_length);
    if (error != 0) {
        return error;
    }
    if ((u32)message[1] > rsa->block_size - 11) {
        return 0x20C;
    }
    *length = message[1];
    if ((u32)message[1] > max_length) {
        return 0x218;
    }
    mem_copy_checked(dst, (void *)message[0], message[1]);
    return 0;
}
