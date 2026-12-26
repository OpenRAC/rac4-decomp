/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern void dnas_sha1_init_mp(u32 *state);
extern void dnas_sha1_compress_mp(u32 *block, u32 *state);

/* Hash a buffer in one pass: 64-byte blocks, 0x80 pad, bit length, then the 20-byte digest written big-endian. */
void dnas_sha1_mp_menu_2(u8 *data, s32 len, u8 *out)
{
    u32 block[16];
    u32 state[5];
    u8 buf[64];
    s32 bits;
    s32 i;
    s32 k;
    s32 j;
    u8 *p;
    u8 *r;

    bits = len << 3;
    dnas_sha1_init_mp(state);
    while (len >= 0x30) {
        if (len < 0x40) {
            p = buf;
            for (k = 0; k < len; k++) {
                p[k] = data[k];
            }
            buf[len] = 0x80;
            if (0x3F - len > 0) {
                r = &buf[len + 1];
                for (j = 0; j < 0x3F - len; j++) {
                    r[j] = 0;
                }
            }
        } else {
            p = data;
        }
        for (i = 0; i < 16; i++) {
            block[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
        dnas_sha1_compress_mp(block, state);
        len -= 0x40;
        data += 0x40;
    }
    if (len > 0) {
        p = buf;
        for (k = 0; k < len; k++) {
            p[k] = data[k];
        }
        buf[len] = 0x80;
        if (0x37 - len > 0) {
            r = &buf[len + 1];
            for (j = 0; j < 0x37 - len; j++) {
                r[j] = 0;
            }
        }
        for (i = 0; i < 14; i++) {
            block[i] = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            p += 4;
        }
    } else {
        block[0] = (len == 0) ? 0x80000000 : 0;
        for (i = 1; i < 14; i++) {
            block[i] = 0;
        }
    }
    block[15] = bits;
    block[14] = 0;
    dnas_sha1_compress_mp(block, state);
    for (i = 0; i < 5; i++) {
        out[0] = state[i] >> 24;
        out[1] = state[i] >> 16;
        out[2] = state[i] >> 8;
        out[3] = state[i];
        out += 4;
    }
}
