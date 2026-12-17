/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 *buf; u32 len; u8 bits; } Bits;
s32 func_0040A780(s32 *h, s32 a, s32 b, s32 c, s32 d);

/* Writes a bit string: a header byte holding the number of unused bits of the
   last byte, the whole bytes, then the last byte with its unused bits cleared. */
s32 func_0040B808__pal(s32 *h, s32 a1, s32 a2, Bits *p)
{
    u8 unused;
    u8 last;
    s32 tag;
    s32 e;

    unused = p->bits;
    if (p->bits != 0 && (unused >= 8 || p->len == 0)) {
        return 0x804;
    }
    tag = a1 | 0x800;
    e = func_0040A780(h, tag, a2, (s32)&unused, 1);
    if (e != 0) {
        return e;
    }
    if (unused != 0) {
        if (p->len >= 2) {
            e = func_0040A780(h, tag, a2, (s32)p->buf, p->len - 1);
            if (e != 0) {
                return e;
            }
        }
        last = p->buf[p->len - 1] & (-1 << unused);
        return func_0040A780(h, a1, a2, (s32)&last, 1);
    }
    return func_0040A780(h, a1, a2, (s32)p->buf, p->len);
}
