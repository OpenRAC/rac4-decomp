/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/pal/game.h"
s32 dnas_random(void);

static inline void fill_random(u8 *p) {
    s32 i;

    for (i = 0; i < 20; i++) {
        p[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* Decodes length bytes of buffer in place by XORing them with the 20-byte key; from the second 20-byte
   block on, each byte is also XORed with the byte at the same place in the previous block as it
   was before decoding. */
void dnas_decode_rpc_data(u8 *buffer, u8 *key, u32 length) {
    u8 cipher_history[2][20];
    u32 i;

    for (i = 0; i < length; i++) {
        if (i < 20) {
            cipher_history[(i / 20) & 1][i % 20] = buffer[i];
            buffer[i] ^= key[i % 20];
        } else {
            cipher_history[(i / 20) & 1][i % 20] = buffer[i];
            buffer[i] ^= key[i % 20];
            buffer[i] ^= cipher_history[((i / 20) + 1) & 1][i % 20];
        }
    }
    fill_random(cipher_history[0]);
    fill_random(cipher_history[1]);
}
