/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

void dnas_sha1_init_game(unsigned int *p);
void dnas_sha1_compress(unsigned int *w, unsigned int *h);

static inline void copy_bytes(u8 *dst, u8 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* SHA-1 over length bytes of data; the five state words live big-endian in digest.
 * flags 1: start from the initial state, 2: refuse a length that is not a whole
 * number of blocks, 4: finish with the bit length total * 8. */
void dnas_sha1_update(u8 *data, s32 length, u8 *digest, s32 total_length, s32 flags) {
    unsigned int w[16];
    unsigned int state[5];
    u8 tail_block[64];
    u8 *p;
    s32 i;
    s32 bit_length = total_length << 3;

    if (flags & 1) {
        dnas_sha1_init_game(state);
    } else {
        p = digest;
        for (i = 0; i < 5; i++) {
            state[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
    }
    if ((flags & 2) && length % 64 > 0) {
        return;
    }
    while (length >= 48) {
        if (length < 64) {
            p = tail_block;
            copy_bytes(p, data, length);
            p[length] = 0x80;
            if (63 - length > 0) {
                u8 *q = p + length + 1;
                s32 j;

                for (j = 0; j < 63 - length; j++) {
                    q[j] = 0;
                }
            }
        } else {
            p = data;
        }
        for (i = 0; i < 16; i++) {
            w[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
        dnas_sha1_compress(w, state);
        length -= 64;
        data += 64;
    }
    if (length > 0) {
        p = tail_block;
        copy_bytes(p, data, length);
        p[length] = 0x80;
        if (55 - length > 0) {
            u8 *q = p + length + 1;
            s32 j;

            for (j = 0; j < 55 - length; j++) {
                q[j] = 0;
            }
        }
        for (i = 0; i < 14; i++) {
            w[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
    } else {
        w[0] = length == 0 ? 0x80000000 : 0;
        for (i = 1; i < 14; i++) {
            w[i] = 0;
        }
    }
    if (flags & 4) {
        w[14] = 0;
        w[15] = bit_length;
        dnas_sha1_compress(w, state);
    }
    for (i = 0; i < 5; i++) {
        digest[0] = state[i] >> 24;
        digest[1] = state[i] >> 16;
        digest[2] = state[i] >> 8;
        digest[3] = state[i];
        digest += 4;
    }
}
