/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D9058 (L39); names from relocations vs retail. */
#include "common.h"


extern u8 D_004885B0[];
extern s32 func_L00_004F0600(u8 *);
extern s32 func_L00_004F06E0(u8 *);
extern s32 func_L00_00509A00(void);
extern s32 func_L00_00509918(u8 *);
extern s32 func_L00_00509AF0(u8 *, u8 *);

s32 func_L00_00514E58(u8 *buf, s32 expected) {
    u8 *p;
    u8 *tail;
    s32 total;
    s32 r;
    u8 *base;
    s32 flags;

    p = buf;
    p += func_L00_004F0600(buf);
    p += func_L00_004F06E0(p);
    tail = p;
    p += 0x80;
    total = p - buf;
    if (expected != total) {
        return -0x6A;
    }
    base = D_004885B0;
    if (*(s32 *)(base + 0x10738) >= 0) {
        r = func_L00_00509A00();
        if (r < 0) {
            return r;
        }
        if (r != 0) {
            r = func_L00_00509918(base + 0x10534);
            if (r < 0) {
                return r;
            }
        } else {
            p = base + 0x10534;
            r = func_L00_00509AF0(tail, p);
            if (r < 0) {
                return r;
            }
        }
    }
    {
        u8 *b2 = D_004885B0;
        flags = *(s32 *)(b2 + 0x106B8);
        if (flags & 1) {
            *(s32 *)(b2 + 0x106B8) = flags & ~1;
        }
    }
    return total;
}
