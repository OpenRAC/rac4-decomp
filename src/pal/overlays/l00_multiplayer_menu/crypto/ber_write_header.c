/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00518020. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct PalEncodedTag {
    u64 value;
    u8 pad8[0x10 - 0x8];
    u32 tag;
    u8 flags;
} PalEncodedTag;

/* Writes the BER header of a node: class bits, tag (in multiple bytes if large) and length, or
   0x50 when flag 2 is set. Returns the number of bytes written. */
s32 ber_write_header(u8 *buf, PalEncodedTag *s)
{
    u32 tag = s->tag;
    u8 cls = s->flags & 0xE0;
    u8 *p;
    u8 *lp;
    u64 v;
    s32 n;

    if (tag < 0x1F) {
        *buf = cls | tag;
        p = buf + 1;
    } else {
        cls |= 0x1F;
        *buf = cls;
        p = buf + 1;
        if (tag >= 0x4000) {
            *p++ = (tag >> 14) & 0x7F;
        }
        if (tag >= 0x80) {
            *p++ = (tag >> 7) & 0x7F;
        }
        *p++ = tag & 0x7F;
    }
    v = s->value;
    if (s->flags & 2) {
        *p = 0x50;
    } else if (v < 0x80) {
        *p = v;
    } else {
        lp = p++;
        n = 1;
        if (v > 0xFFFFFF) {
            *p++ = v >> 24;
            n = 2;
        }
        if (v > 0xFFFF) {
            *p++ = v >> 16;
            n++;
        }
        if (v >= 0x100) {
            *p++ = v >> 8;
            n++;
        }
        *p = v;
        *lp = n | 0x80;
    }
    p++;
    return p - buf;
}
