/* C adapted from OpenRAC/rac3-decomp func_L39_005185D0. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct N {
    long len;
    u8 *data;
    s32 fC;
    u32 tag;
    u8 flags;
} N;

s32 ber_get_header_size(N *p) {
    s32 n;
    u32 v = p->tag;
    s32 s;
    if (v < 0x1F) {
        n = 1;
    } else if (v < 0x80) {
        n = 2;
    } else {
        if (v <= 0x3FFF) n = 3; else n = 4;
    }
    s = (s32)p->len;
    if (p->flags & 2) {
        n += 1;
    } else if ((u32)s < 0x80) {
        n += 1;
    } else if ((u32)s < 0x100) {
        n += 2;
    } else if ((u32)s <= 0xFFFF) {
        n += 3;
    } else if ((u32)s <= 0xFFFFFF) {
        n += 4;
    } else {
        n += 5;
    }
    return n;
}
