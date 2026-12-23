/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CD638 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 D_00499E48;
extern u8 D_0049E660[];
extern u8 D_0049E680[];
extern s32 func_L00_0050DA18(s32, s32, s32, s32);
extern s32 func_L00_0050DDB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0050E8F8(u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 func_L00_0050CA78(void);

/* Process challenge with input and report. Fill response and tag and
 * return zero or a negative status. */
s32 func_L00_00509438(void *input, void *report, void *challenge, void *response, void *tag) {
    u8 decoded[0x120];
    u8 key[32];
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L00_00509438, 0, func_L00_005336A0);
    if (D_00499E48 != 1) {
        ret = -8;
        goto wipe;
    }
    if (func_L00_0050DA18((s32)D_0049E660, (s32)D_0049E680, (s32)key, 4) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (func_L00_0050DDB8((s32)challenge, (s32)key, (s32)(key + 16), (s32)(key + 8), (s32)decoded, (s32)(key + 24), 0x24) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (func_L00_0050E8F8(input, report, decoded, response, tag) < 0) {
        ret = -0x1F5;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *q = decoded;
        for (i = 0; i < 0x120; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_00509438, 0, func_L00_005336A0);
    return ret;
}
