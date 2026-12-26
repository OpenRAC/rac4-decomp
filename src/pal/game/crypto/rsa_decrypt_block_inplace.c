/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00517408. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 data;
    u32 length;
} ByteString;

typedef struct {
    s32 f0;
    s32 (*unpad)(void *, ByteString *, s32);
} RsaMethods;

typedef struct {
    u8 _p0[0x30];
    s32 buffer;
    u32 block_size;
    s32 used;
    s32 f3C;
    RsaMethods *methods;
} RsaObject;

extern s32 alg_vt8_call_checked_b(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 alg_vtC_call_checked_b(void *, s32, s32 *, s32, s32, s32);
extern void *mem_copy_checked(void *, void *, u32);

/* Like rsa_decrypt_block, but takes the last input from buf and writes the recovered message
   back to it. */
s32 rsa_decrypt_block_inplace(RsaObject *rsa, void *buf, u32 *length, u32 max_length, s32 a4, s32 a5) {
    ByteString message;
    s32 block_length;
    s32 m;
    s32 error;

    block_length = *length;
    error = alg_vt8_call_checked_b(rsa, (s32)buf, &block_length, rsa->block_size, rsa->buffer, rsa->used, 0, a5);
    if (error != 0) {
        return error;
    }
    mem_copy_checked((void *)rsa->buffer, buf, block_length);
    error = alg_vtC_call_checked_b(rsa, 0, &m, 0, 0, a5);
    if (error != 0) {
        return error;
    }
    rsa->used = 0;
    error = rsa->methods->unpad(rsa, &message, block_length);
    if (error != 0) {
        return error;
    }
    if (message.length > rsa->block_size - 11) {
        return 0x20C;
    }
    *length = message.length;
    if (message.length > max_length) {
        return 0x218;
    }
    mem_copy_checked(buf, (void *)message.data, message.length);
    return 0;
}
