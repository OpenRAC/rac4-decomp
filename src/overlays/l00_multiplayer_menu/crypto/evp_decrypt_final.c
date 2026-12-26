/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void evp_cipher_update(u8 *arg0, s32 arg1, s32 *arg2, u8 *arg3, s32 arg4);

typedef struct {
    s32 f0;
    s32 block_size;
} EvpCipher;

typedef struct {
    EvpCipher *f0;
    s32 f4;
    s32 buffered_length;
    u8 pad0C[0x4C - 0xC];
    u8 block_buffer[1];
} CipherContext;

/* Decrypts the held last block, checks the padding and copies the remaining bytes to the output.
   Returns 0 on a bad length or padding. C adapted from rac3-decomp func_L39_00504C80. */
s32 evp_decrypt_final(CipherContext *ctx, u8 *out, s32 *out_length) {
    s32 i, count;
    s32 block_size;

    *out_length = 0;
    block_size = ((s32 *)(*(s32 *)ctx))[1];
    if (block_size > 1) {
        if (ctx->buffered_length != block_size) {
            ERR_put_error(6, 0x6F, 0x79, 0, 0);
            return 0;
        }
        evp_cipher_update((u8 *)ctx, (s32)ctx->block_buffer, &count, ctx->block_buffer, 0);
        if (count != block_size) {
            return 0;
        }
        count = ctx->block_buffer[block_size - 1];
        if (count > block_size) {
            ERR_put_error(6, 0x6F, 0x74, 0, 0);
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (ctx->block_buffer[--block_size] != count) {
                ERR_put_error(6, 0x6F, 0x74, 0, 0);
                return 0;
            }
        }
        count = ctx->f0->block_size - count;
        for (i = 0; i < count; i++) {
            out[i] = ctx->block_buffer[i];
        }
        *out_length = count;
    } else {
        *out_length = 0;
    }
    return 1;
}
