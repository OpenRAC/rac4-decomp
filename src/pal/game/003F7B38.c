/* cflags: @ee296 -O2 -G0 */
#include "common.h"

void func_003F7478(unsigned int *p);
void func_003F74B8__pal(unsigned int *w, unsigned int *h);

static inline void copy_bytes(u8 *dst, u8 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* SHA-1 over len bytes of data; the five state words live big-endian in digest.
 * flags 1: start from the initial state, 2: refuse a length that is not a whole
 * number of blocks, 4: finish with the bit length total * 8. */
void func_003F7B38__pal(u8 *data, s32 len, u8 *digest, s32 total, s32 flags) {
    unsigned int w[16];
    unsigned int h[5];
    u8 buf[64];
    u8 *p;
    s32 i;
    s32 bits = total << 3;

    if (flags & 1) {
        func_003F7478(h);
    } else {
        p = digest;
        for (i = 0; i < 5; i++) {
            h[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
    }
    if ((flags & 2) && len % 64 > 0) {
        return;
    }
    while (len >= 48) {
        if (len < 64) {
            p = buf;
            copy_bytes(p, data, len);
            p[len] = 0x80;
            if (63 - len > 0) {
                u8 *q = p + len + 1;
                s32 j;

                for (j = 0; j < 63 - len; j++) {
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
        func_003F74B8__pal(w, h);
        len -= 64;
        data += 64;
    }
    if (len > 0) {
        p = buf;
        copy_bytes(p, data, len);
        p[len] = 0x80;
        if (55 - len > 0) {
            u8 *q = p + len + 1;
            s32 j;

            for (j = 0; j < 55 - len; j++) {
                q[j] = 0;
            }
        }
        for (i = 0; i < 14; i++) {
            w[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
    } else {
        w[0] = len == 0 ? 0x80000000 : 0;
        for (i = 1; i < 14; i++) {
            w[i] = 0;
        }
    }
    if (flags & 4) {
        w[14] = 0;
        w[15] = bits;
        func_003F74B8__pal(w, h);
    }
    for (i = 0; i < 5; i++) {
        digest[0] = h[i] >> 24;
        digest[1] = h[i] >> 16;
        digest[2] = h[i] >> 8;
        digest[3] = h[i];
        digest += 4;
    }
}
