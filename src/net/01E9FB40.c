/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s8 D_00195CF8[];

typedef struct { s32 v[4]; } Blk16;
typedef struct { s32 v[18]; } Blk48;
typedef struct { s32 v[8]; } Blk32;

/* Copies the record at arg1 into arg0: header words, and blocks from +0x14, +0x28 and +0x70. */
s32 func_01E9FB40(void *arg0, void *arg1) {
    s8 *dst;
    s8 *src;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    dst = arg0;
    src = arg1;
    e = *(s32 *)(src + 0x0);
    f = *(s32 *)(src + 0x4);
    *(s32 *)(dst + 0x20) = e;
    *(s32 *)(dst + 0x1C) = f;
    if (*(s32 *)(src + 0x8) != 0) {
        *(s32 *)(dst + 0x8) = *(s32 *)(src + 0xC);
        func_0011D920(dst + 0xC, D_00195CF8, (u32)*(s32 *)(src + 0xC) >> 24, *(u8 *)(src + 0xE), (u32)*(s32 *)(src + 0xC) & 0xFFFF);
        a = *(s32 *)(src + 0x10);
        b = *(s32 *)(src + 0x1C);
        *(s32 *)(dst + 0x24) = a;
        *(s32 *)(dst + 0x38) = b;
        *(Blk16 *)(dst + 0x28) = *(Blk16 *)(src + 0x14);
        c = *(s32 *)(src + 0x20);
        d = *(s32 *)(src + 0x24);
        *(s32 *)(dst + 0x3C) = c;
        *(s32 *)(dst + 0x40) = d;
        *(Blk48 *)(dst + 0x44) = *(Blk48 *)(src + 0x28);
        *(Blk32 *)(dst + 0x8C) = *(Blk32 *)(src + 0x70);
        *(s32 *)(dst + 0x4) = *(s32 *)(src + 0x90);
    }
    return 0;
}
