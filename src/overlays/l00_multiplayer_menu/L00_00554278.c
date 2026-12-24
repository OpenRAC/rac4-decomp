/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Reads one tagged record header: class, tag and length, and where the data starts. */
#include "common.h"

typedef struct {
    u64 f0;
    u8 *f8;
    s32 fC;
    u32 f10;
    u8 f14;
    u8 f15;
    u8 f16;
} DecodedTag;

/* Reads the tag and length of an ASN.1 element: class, number, size, contents and the bytes that the header took.
 * Returns 2 when the data ends too early, 1 for a tag and 3 for a length that is too long. */
s32 func_L00_00554278(DecodedTag *o, u8 *p, u64 len)
{
    u32 i;
    u32 b, c;
    u32 tag;
    u64 v;
    u32 n;

    if (len < 2) {
        return 2;
    }
    b = p[0];
    i = 1;
    o->f14 = b & 0xE0;
    tag = b & 0x1F;
    if (tag == 0x1F) {
        tag = 0;
        n = 0;
        for (;;) {
            tag <<= 7;
            if (i >= len) {
                return 2;
            }
            c = p[i++];
            tag |= c & 0x7F;
            if (c & 0x80) {
                break;
            }
            n += 7;
            if (n > 32) {
                return 1;
            }
        }
    }
    o->f10 = tag;
    if (i >= len) {
        return 2;
    }
    v = p[i++];
    if (v & 0x80) {
        v &= 0x7F;
        if (!v) {
            o->f14 |= 2;
            o->f16 |= 8;
        } else {
            if (v > 8) {
                return 3;
            }
            if (i + v >= len) {
                return 2;
            }
            n = v;
            v = p[i++];
            n--;
            while (n != 0) {
                v = (v << 8) | p[i++];
                n--;
            }
        }
    }
    o->f0 = v;
    o->f8 = p + i;
    o->f15 = i;
    return 0;
}
