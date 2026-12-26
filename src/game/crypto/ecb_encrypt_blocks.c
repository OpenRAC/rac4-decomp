/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F58D0 (src/levels/39_multiplayer_menu/L39_004F5880.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct EcbState { u32 *buf; u32 bs; } EcbState;
typedef struct BlockCipherMethods { void *pad0; void *pad4; void (*fn)(void *, u32 *, u32 *); void (*dec)(void *, u32 *, u32 *); } BlockCipherMethods;

/* ECB-encrypts whole blocks with the cipher object ci: each 8-byte half-block is loaded little-endian into a word buffer, passed to ci->enc (offset 8) in place and written back little-endian. A trailing partial block is ignored.
 * Parameters: ctx (work buffer and block size), ci, key schedule, out, outlen (bytes written), in, inlen. Returns 0. */
s32 ecb_encrypt_blocks(EcbState *state, BlockCipherMethods *cipher, void *schedule, u8 *dst, u32 *dst_len, u8 *src, u32 src_len) {
    u32 block_size = state->bs;
    u32 *work = state->buf;
    u32 done = 0;
    u32 byte_pos;
    u32 word_pos;

    while (src_len >= block_size) {
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            work[word_pos] = src[byte_pos] + (src[byte_pos + 1] << 8) + (src[byte_pos + 2] << 16) + (src[byte_pos + 3] << 24);
            work[word_pos + 1] = src[byte_pos + 4] + (src[byte_pos + 5] << 8) + (src[byte_pos + 6] << 16) + (src[byte_pos + 7] << 24);
        }
        cipher->fn(schedule, work, work);
        for (byte_pos = 0, word_pos = 0; byte_pos < block_size; byte_pos += 8, word_pos += 2) {
            dst[byte_pos] = work[word_pos];
            dst[byte_pos + 1] = work[word_pos] >> 8;
            dst[byte_pos + 2] = work[word_pos] >> 16;
            dst[byte_pos + 3] = work[word_pos] >> 24;
            dst[byte_pos + 4] = work[word_pos + 1];
            dst[byte_pos + 5] = work[word_pos + 1] >> 8;
            dst[byte_pos + 6] = work[word_pos + 1] >> 16;
            dst[byte_pos + 7] = work[word_pos + 1] >> 24;
        }
        src_len -= block_size;
        src += block_size;
        dst += block_size;
        done += block_size;
    }
    *dst_len = done;
    return 0;
}
