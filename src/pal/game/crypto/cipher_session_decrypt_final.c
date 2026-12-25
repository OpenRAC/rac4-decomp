/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00506F90. */
#include "common.h"
#include "names/pal/game.h"

extern s32 alg_cipher_slot_update(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
s32 alg_cipher_slot_finish(void *, void *, void *);

/* Finishes a decryption: with padding mode 1 decrypts the held block, checks that the last pad
   bytes all hold the pad length (0x20C otherwise) and drops them. Then finishes the cipher slot. */
s32 cipher_session_decrypt_final(u8 *session, u8 *output, u32 *output_length, u32 output_size, s32 arg4, s32 arg5, s32 arg6) {
    u32 decrypted_length;
    u32 pad_length;
    u32 block_size;
    u32 i;
    s32 r;

    switch (*(u32 *)(session + 0x64)) {
    case 0:
        if (*(s32 *)(session + 0x6C) != 0) {
            return 0x20D;
        }
        *output_length = 0;
        break;
    case 1:
        if (*(u32 *)(session + 0x6C) != *(u32 *)(session + 0x74)) {
            return 0x20D;
        }
        if (output_size < *(u32 *)(session + 0x6C)) {
            return 0x218;
        }
        r = alg_cipher_slot_update(session + 0x10, *(void **)(session + 0x48), *(void **)(session + 0x58), output, output_length,
                              *(u8 **)(session + 0x70), *(u32 *)(session + 0x6C), arg5);
        if (r != 0) {
            return r;
        }
        decrypted_length = *output_length;
        pad_length = output[decrypted_length - 1];
        if (pad_length == 0 || (block_size = *(u32 *)(session + 0x74)) < pad_length) {
            return 0x20C;
        }
        for (i = block_size - pad_length; i < block_size; ) {
            if (output[i++] != pad_length) {
                return 0x20C;
            }
        }
        *output_length = decrypted_length - pad_length;
        *(s32 *)(session + 0x6C) = 0;
        break;
    case 2:
        *output_length = 0;
        break;
    default:
        return 0x217;
    }
    if ((r = alg_cipher_slot_finish(session + 0x10, *(void **)(session + 0x48), *(void **)(session + 0x58))) != 0) {
        return r;
    }
    return 0;
}
