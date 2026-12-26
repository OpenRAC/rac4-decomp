/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050C8E8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct RsaPadder { s32 p0, p4, p8, pC, p10, p14, p18, p1C, p20, p24, p28, p2C; u8 *buf; u32 len; u32 tail; } RsaPadder;
extern void mem_move_checked(u8 *, u8 *, s32);
extern s32 rng_read(void *, u8 *, s32, s32);

/* Applies PKCS#1 type 2 padding in place: 00 02, random non-zero bytes, 00, then the data.
   Returns 0x20D when the buffer is too short, or the random source's error. */
s32 rsa_pad_type2(RsaPadder *padder, void *random_source, s32 random_argument) {
    u32 block_size = padder->len;
    u32 data_length = padder->tail;
    u32 k;
    u32 padding_length;
    s32 r;
    u8 random_byte;

    if (block_size < data_length + 3) {
        return 0x20D;
    }
    padding_length = block_size - data_length - 3;
    mem_move_checked(padder->buf + padding_length + 3, padder->buf, data_length);
    padder->buf[0] = 0;
    padder->buf[1] = 2;
    for (k = 2; k < padding_length + 2; k++) {
        do {
            r = rng_read(random_source, &random_byte, 1, random_argument);
            if (r != 0) {
                return r;
            }
        } while (random_byte == 0);
        padder->buf[k] = random_byte;
    }
    padder->buf[padding_length + 2] = 0;
    return 0;
}
