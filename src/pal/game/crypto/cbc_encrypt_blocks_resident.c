/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F5100. */
#include "common.h"
#include "names/pal/game.h"

typedef struct CbcState { void *pad0; u32 *chain; u32 *scratch; u32 block_size; } CbcState;
typedef struct CipherMethods { void *pad0; void *pad4; void (*encrypt)(void *, u32 *, u32 *); void (*decrypt)(void *, u32 *, u32 *); } CipherMethods;

/* CBC-encrypts whole blocks: XORs each with the chaining value, runs the cipher's encrypt method
   and keeps the output as the next chaining value. Ignores a trailing partial block and returns
   0. */
s32 cbc_encrypt_blocks_resident(CbcState *state, CipherMethods *cipher, void *schedule, u8 *out, u32 *out_length, u8 *in, u32 length) {
    u32 block_size = state->block_size;
    u32 *block = state->scratch;
    u32 word_count = block_size / 4;
    u32 total = 0;
    u32 i;
    u32 j;
    u32 k;

    while (length >= block_size) {
        for (i = 0, j = 0; i < block_size; i += 8, j += 2) {
            block[j] = in[i] + (in[i + 1] << 8) + (in[i + 2] << 16) + (in[i + 3] << 24);
            block[j + 1] = in[i + 4] + (in[i + 5] << 8) + (in[i + 6] << 16) + (in[i + 7] << 24);
        }
        for (k = 0; k < word_count; k++) {
            block[k] ^= state->chain[k];
        }
        cipher->encrypt(schedule, block, block);
        for (k = 0; k < word_count; k++) {
            state->chain[k] = block[k];
        }
        for (i = 0, j = 0; i < block_size; i += 8, j += 2) {
            out[i] = block[j];
            out[i + 1] = block[j] >> 8;
            out[i + 2] = block[j] >> 16;
            out[i + 3] = block[j] >> 24;
            out[i + 4] = block[j + 1];
            out[i + 5] = block[j + 1] >> 8;
            out[i + 6] = block[j + 1] >> 16;
            out[i + 7] = block[j + 1] >> 24;
        }
        length -= block_size;
        in += block_size;
        out += block_size;
        total += block_size;
    }
    *out_length = total;
    return 0;
}
