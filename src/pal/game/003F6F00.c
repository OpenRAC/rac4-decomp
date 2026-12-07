/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern u8 D_003CBD20[];
extern u8 D_003CBDB0[];
extern u8 D_003CA128[];
u8 *func_003F6470(u8 *, u8 *);
s32 func_003F6A40(s32 a0, void *a1, u8 *a2, s32 a3, s32 *t0, s32 t1, s32 *t2);
s32 func_003FF8A0(s32 *);

static inline void copy8(u8 *dst, u8 *src)
{
    s32 i;

    for (i = 0; i < 8; i++)
        dst[i] = src[i];
}

static inline void wipe(u8 *dst, s32 n)
{
    u8 *p = dst + n - 1;

    for (n--; n >= 0; n--)
        *p-- = 0;
}

/* Copies three 8-byte inputs into a stack buffer, XORs two 8-byte keys with D_003CA128, calls func_003F6A40 with
 * the buffer, a table pair and {d, 8}, then zeroes the buffer and returns the worker's result. */
s32 func_003F6F00(u8 *a, u8 *b, u8 *c, s32 d, s32 *out)
{
    void *tables[3] = {D_003CBD20, D_003CBDB0, 0};
    u8 buf[24];
    s32 info[2];
    u8 key1[8] = {0x14, 0x90, 0x05, 0x80, 0x4C, 0xFF, 0x73, 0xEC};
    u8 key2[8] = {0x13, 0x97, 0x15, 0xDF, 0xD6, 0xAC, 0x95, 0x3A};
    s32 r;

    copy8(buf, a);
    copy8(buf + 8, b);
    copy8(buf + 16, c);
    info[0] = d;
    info[1] = 8;
    r = func_003F6A40((s32)buf, tables, func_003F6470(D_003CA128, key1), (s32)func_003F6470(D_003CA128, key2), info, (s32)func_003FF8A0, out);
    wipe(buf, 24);
    return r;
}
