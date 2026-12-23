/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4730 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050DBC8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00510500(s32 output, s32 input, s32 material);
extern s32 func_L00_0050CA78(void);
extern s32 func_L00_0050DA18(s32, s32, s32, s32);
extern s32 func_L00_0050DCF8(s32, s32, s32, s32, s32, s32);
extern u8 D_0049E840[];
extern u8 D_0049E860[];

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Frame len input bytes and the identifier with the supplied key material and
 * type. Set outlen and return zero if the record fits and encodes in out, otherwise -1. */
s32 func_L00_00510530(u8 *out, u32 capacity, u32 *outlen, u8 *input, u32 len, s32 key, s32 identifier, s32 material, s32 wrapping_key, u8 type)
{
    u8 scratch[capacity];
    u8 k1[32];
    u8 k2[32];
    s32 ret;
    u32 padded;
    u8 *p;
    u8 *q;
    u8 *d;
    u8 *e;
    u8 *k2p;
    s32 i;
    u32 j;
    s32 k;
    u32 l;

    ret = -1;
    DNAS_BEGIN(func_L00_00510530, 0, func_L00_005336A0);
    padded = (len + 7) / 8 * 8;
    *outlen = padded + 0x18;
    if (capacity < padded + 0x18) {
        *outlen = 0;
        goto wipe;
    }
    p = scratch;
    q = scratch;
    for (i = 0; i < 8; i++) {
        q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    p[0] = p[0] * 4 + type;
    p += 8;
    for (i = 0; i < 8; i++) {
        p[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    p += 8;
    if (func_L00_00510500((s32)p, identifier, material) < 0) {
        ret = -1;
        goto wipe;
    }
    d = p + 8;
    for (l = 0; l < len; l++) {
        d[l] = input[l];
    }
    if (func_L00_0050DA18(key, wrapping_key, (s32)k1, 4) < 0) {
        ret = -1;
        goto wipe;
    }
    e = scratch + 8;
    if (func_L00_0050DBC8((s32)e, (s32)(k1 + 0x18), (s32)(k1 + 8), (s32)(k1 + 0x10), (s32)e, (s32)k1, (*outlen - 8) / 8) < 0) {
        ret = -1;
        goto wipe;
    }
    for (k = 0; k < 8; k++) {
        out[k] = scratch[k];
    }
    p = out + 8;
    copy(p, scratch + 16, padded + 8);
    d = out + padded + 16;
    for (k = 0; k < 8; k++) {
        d[k] = e[k];
    }
    if (func_L00_0050DCF8((s32)(out + 0x18), (s32)out, (s32)(out + 0x10), (s32)(out + 0x18), (s32)p, (*outlen - 0x18) / 8) < 0) {
        ret = -1;
        goto wipe;
    }
    k2p = k2;
    ret = -1;
    if (func_L00_0050DA18((s32)D_0049E840, (s32)D_0049E860, (s32)k2p, 4) < 0) {
        goto wipe;
    }
    if (func_L00_0050DBC8((s32)p, (s32)k2p, (s32)(k2p + 0x10), (s32)(k2p + 8), (s32)p, (s32)(k2p + 0x18), (*outlen - 8) / 8) >= 0) {
        ret = 0;
    }
wipe:
    for (j = 0; j < capacity; j++) {
        scratch[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    q = k1;
    for (i = 0; i < 32; i++) {
        q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    k2p = k2;
    for (j = 0; j < 32; j++) {
        k2p[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L00_00510530, 0, func_L00_005336A0);
    return ret;
}
