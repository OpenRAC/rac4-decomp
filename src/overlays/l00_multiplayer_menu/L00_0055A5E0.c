/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_0050DCA0 (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern u8 D_004A1E68[];
extern u8 D_004A1EF8[];
extern u8 D_004A8258[];
extern u8 *func_L00_00559B50(u8 *, u8 *);
extern s32 func_L00_0055A120(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);
extern s32 func_L00_00532E50(s32 *);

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

/* Copies three 8-byte inputs into a stack buffer, calls func_L00_0055A120 with a table pair, two keys XORed with D_004A8258 and {d, 8}, then zeroes the buffer and returns the result. */
s32 func_L00_0055A5E0(u8 *a, u8 *b, u8 *c, s32 d, void *out)
{
    void *tables[3] = {D_004A1E68, D_004A1EF8, 0};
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
    r = func_L00_0055A120(buf, tables, func_L00_00559B50(D_004A8258, key1), func_L00_00559B50(D_004A8258, key2), info, (u8 *)func_L00_00532E50, out);
    wipe(buf, 24);
    return r;
}
