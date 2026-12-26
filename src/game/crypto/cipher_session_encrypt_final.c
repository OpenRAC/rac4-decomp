/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 f0[0x10];
    u8 cipher_slot[0x38];
    s32 key_algorithm;
    u8 f4C[0xC];
    s32 key_state;
    u8 f5C[8];
    u32 padding_mode;
    u8 f68[4];
    u32 buffered_length;
    u8 *block_buffer;
    u32 block_size;
} CipherSession;

extern s32 alg_cipher_slot_update();
extern s32 alg_cipher_slot_finish(void *, s32, s32);

/* Finishes an encryption: with padding mode 1 pads the buffered block with bytes equal to the
   pad length and encrypts it, with mode 0 requires an empty buffer (0x20D). Then finishes the
   cipher slot. */
s32 cipher_session_encrypt_final(CipherSession *session, s32 output, s32 *output_length, u32 output_size, s32 a4, s32 a5) {
    u32 i;
    u32 pad_length;
    s32 r;

    switch (session->padding_mode) {
    case 0:
        if (session->buffered_length != 0) return 0x20D;
        *output_length = 0;
        break;
    case 1:
        if (output_size < session->block_size) return 0x20D;
        pad_length = session->block_size - session->buffered_length;
        for (i = session->buffered_length; i < session->block_size; i++) {
            session->block_buffer[i] = pad_length;
        }
        r = alg_cipher_slot_update(session->cipher_slot, session->key_algorithm, session->key_state, output, output_length, session->block_buffer, session->block_size, a5);
        if (r != 0) return r;
        session->buffered_length = 0;
        break;
    case 2:
        *output_length = 0;
        break;
    default:
        return 0x217;
    }
    return alg_cipher_slot_finish(session->cipher_slot, session->key_algorithm, session->key_state);
}
