/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D2AF8 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050E628(s32, u8 *, u8 *, u8 *);
extern s32 func_L00_0050F208(u8 *, u8 *);
extern s32 func_L00_0050DDB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0050F478(u8 *, u8 *, u8 *, u32 *);
extern s32 func_L00_005346D8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L00_0050CA78(void);

/* Build the reply from input, report and challenge. Write the
 * response and its tag. Return zero or -1. */
s32 func_L00_0050E8F8(u8 *input, u8 *report, u8 *challenge, u8 *response, u8 *tag) {
    u8 iv[16];
    u8 msg[128];
    u8 data[1024];
    u8 key[32];
    u8 key2[32];
    u32 len;
    u32 len2;
    s32 ret = -1;
    u32 i;
    u32 j;
    u32 k;
    u8 *enc;
    u8 *kp;

    DNAS_BEGIN(func_L00_0050E8F8, 0, func_L00_005336A0);
    enc = challenge + 0x20;
    kp = challenge + 0xA0;
    if (func_L00_0050E628(0x10000, input, challenge, iv) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L00_0050F208(report, key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L00_0050DDB8((s32)kp, (s32)key, (s32)(key + 8), (s32)(key + 16), (s32)key2, (s32)(key + 24), 4) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L00_0050F478(input, key2, data, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L00_005346D8(enc, 0x80, data, len, msg, 0x80, &len2) < 0) {
        ret = -1;
        goto wipe;
    }
    for (k = 0; k < 0x90; k++) {
        response[k] = 0;
    }
    {
        u8 *s = iv;
        for (j = 0; j < 16; j++) {
            response[j] = s[j];
        }
    }
    {
        u8 *d = response + 16;
        u8 *s = msg;
        for (j = 0; j < len2; j++) {
            d[j] = s[j];
        }
    }
    {
        u8 *s = iv;
        for (j = 0; j < 16; j++) {
            tag[j] = s[j];
        }
    }
    ret = 0;
wipe:
    {
        u8 *q = iv;
        for (i = 0; i < 16; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = msg;
        for (i = 0; i < 128; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = data;
        for (i = 0; i < 1024; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key2;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050E8F8, 0, func_L00_005336A0);
    return ret;
}
