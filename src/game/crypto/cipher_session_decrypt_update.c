/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00506D78 (src/levels/39_multiplayer_menu/L39_00506860.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 _p0[0x10];
    u8 cipher[0x38];
    void *key_algorithm;
    u8 _p4C[0xC];
    void *key_state;
    u8 _p5C[0x8];
    s32 mode;
    u8 _p68[0x4];
    u32 bufLen;
    u8 *buf;
    u32 blockSize;
} CipherSession;

extern s32 alg_cipher_slot_update(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
extern void mem_copy_checked(void *, void *, u32);

/* Decrypts input into out, keeping back the last block while padding is on so the final call can
   strip it, and stores the bytes written in *output_length. Returns 0x218 when the output is too small,
   else 0 or an error. */
s32 cipher_session_decrypt_update(CipherSession *ctx, u8 *out, u32 *output_length, u32 output_size, u8 *in, u32 input_length, s32 arg6, s32 arg7) {
    u32 bufLen;
    u32 block_size;
    u32 total;
    u32 n;
    u8 *src;
    u8 *op;
    s32 r;
    u32 done;
    u32 used;
    u32 pad;
    s32 mode;

    *output_length = 0;
    done = 0;
    bufLen = ctx->bufLen;
    total = bufLen + input_length;
    mode = ctx->mode;
    block_size = ctx->blockSize;
    if (mode == 2) {
        if (output_size < input_length) {
            return 0x218;
        }
        return alg_cipher_slot_update(ctx->cipher, ctx->key_algorithm, ctx->key_state, out, output_length, in, input_length, arg7);
    }
    pad = (mode == 0);
    if (total <= block_size - pad) {
        mem_copy_checked(ctx->buf + bufLen, in, input_length);
        ctx->bufLen += input_length;
        return 0;
    }
    n = total - (mode != 0);
    n = n / block_size * block_size;
    if (output_size < n) {
        return 0x218;
    }
    op = out;
    done = 0;
    src = in;
    if (bufLen != 0) {
        src = ctx->buf;
        mem_copy_checked(src + bufLen, in, block_size - bufLen);
        r = alg_cipher_slot_update(ctx->cipher, ctx->key_algorithm, ctx->key_state, op, &done, src, block_size, arg7);
        if (r != 0) {
            return r;
        }
        src = in + block_size - bufLen;
        used = done;
        op += used;
        *output_length = used;
    } else {
        used = 0;
    }
    if (used < n) {
        r = alg_cipher_slot_update(ctx->cipher, ctx->key_algorithm, ctx->key_state, op, &done, src, n - used, arg7);
        if (r != 0) {
            return r;
        }
        *output_length += done;
    }
    if (n < total) {
        bufLen = total - n;
        mem_copy_checked(ctx->buf, in + input_length - bufLen, bufLen);
        ctx->bufLen = bufLen;
    } else {
        ctx->bufLen = 0;
    }
    return 0;
}
