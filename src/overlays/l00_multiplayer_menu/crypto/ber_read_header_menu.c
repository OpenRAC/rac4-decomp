/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Reads one tagged record header: class, tag and length, and where the data starts. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 f0;
    u8 *f8;
    s32 fC;
    u32 f10;
    u8 f14;
    u8 f15;
    u8 f16;
} DecodedTag;

/* Reads the tag and length of an ASN.1 element into a node: class, tag, length, content pointer
   and header size. Returns 2 if the data ends early, 1 for a bad tag and 3 for a length that is
   too long. */
s32 ber_read_header_menu(DecodedTag *node, u8 *data, u64 available)
{
    u32 i;
    u32 b, c;
    u32 tag;
    u64 v;
    u32 n;

    if (available < 2) {
        return 2;
    }
    b = data[0];
    i = 1;
    node->f14 = b & 0xE0;
    tag = b & 0x1F;
    if (tag == 0x1F) {
        tag = 0;
        n = 0;
        for (;;) {
            tag <<= 7;
            if (i >= available) {
                return 2;
            }
            c = data[i++];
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
    node->f10 = tag;
    if (i >= available) {
        return 2;
    }
    v = data[i++];
    if (v & 0x80) {
        v &= 0x7F;
        if (!v) {
            node->f14 |= 2;
            node->f16 |= 8;
        } else {
            if (v > 8) {
                return 3;
            }
            if (i + v >= available) {
                return 2;
            }
            n = v;
            v = data[i++];
            n--;
            while (n != 0) {
                v = (v << 8) | data[i++];
                n--;
            }
        }
    }
    node->f0 = v;
    node->f8 = data + i;
    node->f15 = i;
    return 0;
}
