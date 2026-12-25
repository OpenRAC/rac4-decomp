/* cflags: @ee29 -O2 -G0 -mcheck-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memcpy(u8 *, u8 *, s32);

/* Feeds input to a block cipher, holding back a partial block in the context and writing whole
   blocks out; out_len receives the number of bytes written. */
void evp_cipher_update(u8 *ctx, s32 out, s32 *out_len, u8 *in, s32 in_len) {
    s32 block_size;
    s32 buffered;
    s32 src;
    u8 *dst;
    s32 remaining;
    s32 sub;
    s32 rem;

    src = out;
    dst = in;
    remaining = in_len;
    block_size = *(s32 *)(*(s32 *)ctx + 4);
    buffered = *(s32 *)(ctx + 8);
    *out_len = 0;
    if (remaining != 0 || buffered == block_size) {
        if (buffered != 0 && buffered + remaining < block_size) {
            libc_memcpy((u8 *)(buffered + (s32)ctx) + 0x4C, dst, remaining);
            *(s32 *)(ctx + 8) += remaining;
        } else {
            if (buffered != 0) {
                sub = block_size - buffered;
                if (sub != 0) {
                    libc_memcpy((u8 *)(buffered + (s32)ctx) + 0x4C, dst, sub);
                }
                remaining -= sub;
                dst += sub;
                ((void (*)(void *, s32, void *, s32))(*(s32 *)(*(s32 *)ctx + 0x14)))(ctx, src, ctx + 0x4C, block_size);
                src += block_size;
                *out_len += block_size;
            }
            rem = remaining % block_size;
            remaining -= rem;
            if (remaining > 0) {
                ((void (*)(void *, s32, void *, s32))(*(s32 *)(*(s32 *)ctx + 0x14)))(ctx, src, dst, remaining);
                *out_len += remaining;
            }
            if (rem != 0) {
                libc_memcpy(ctx + 0x4C, dst + remaining, rem);
            }
            *(s32 *)(ctx + 8) = rem;
        }
    }
}
