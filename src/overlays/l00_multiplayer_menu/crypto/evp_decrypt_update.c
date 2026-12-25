/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void evp_cipher_update(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Decrypts input through the cipher update, holding back the last block in the context until
   more data or the final call. */
void evp_decrypt_update(s32 *ctx, s32 out, s32 *out_length, u8 *input, s32 length) {
    s32 hold_block = 0;
    s32 block_size;

    *out_length = 0;
    if (length != 0) {
        block_size = ((s32 *)ctx[0])[1];
        if (block_size >= 2 && (length + ctx[2]) % block_size == 0) {
            if (length < block_size) {
                libc_memcpy((u8 *)(ctx[2] + (s32)ctx + 0x4C), input, length);
                ctx[2] = block_size;
                *out_length = 0;
                return;
            }
            hold_block = 1;
            length -= block_size;
        }
        evp_cipher_update((s32)ctx, out, (s32)out_length, (s32)input, length);
        if (hold_block != 0) {
            libc_memcpy((u8 *)ctx + 0x4C, input + length, block_size);
            ctx[2] = block_size;
        }
    }
}
