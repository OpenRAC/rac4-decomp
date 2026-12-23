/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3B58 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050DAA0(u8 *, u8 *, u8 *, s32);
extern void func_L00_0050E268(u8 *, s32, u8 *);
extern s32 func_L00_005346D8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L00_0050F820(u8 *, u8 *, u32);
extern s32 func_L00_0050CA78(void);
extern u8 D_0049E790[];
extern u8 D_0049E798[];

/* Check the signed digest of input. Return 1 for a match, zero for
 * a mismatch or -1 for a processing error. */
s32 func_L00_0050F958(u8 *input) {
    u8 hash[0x14];
    u8 sig[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;
    u8 *k;
    u8 *s;
    u8 *h;

    DNAS_BEGIN(func_L00_0050F958, 0, func_L00_005336A0);
    k = key;
    h = hash;
    {
        u8 *src = D_0049E798;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            k[i] = src[i];
        }
    }
    if (func_L00_0050DAA0(k, D_0049E790, k, 6) < 0) {
        ret = -1;
        s = sig;
        goto wipe;
    }
    func_L00_0050E268(input, 0xFCC0, h);
    ret = -1;
    s = sig;
    if (func_L00_005346D8(input + 0xFCC0, 0x80, k, 0xA2, s, 0x80, &len) < 0) {
        goto wipe;
    }
    if (len == 0x14) {
        ret = func_L00_0050F820(hash, s, 0x14) == 0;
    }
wipe:
    {
        u8 *q = hash;
        s32 j;
        for (j = 0; j < 0x14; j++) {
            q[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        s32 j;
        for (j = 0; j < 0x80; j++) {
            s[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u32 j;
        for (j = 0; j < 0xA2; j++) {
            k[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050F958, 0, func_L00_005336A0);
    return ret;
}
