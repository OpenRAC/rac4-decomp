/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CF508 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050BD30(u8 *);
extern s32 func_L00_0050AFD8(u8 *);
extern s32 func_L00_00510530(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L00_0050CA78(void);
extern u8 D_0049E628[];
extern u8 D_0049E5E0[];
extern u8 D_0049E600[];

/* Format the title ID and clock into the 40-byte report record. Return
 * zero or -1. */
s32 func_L00_0050B308(u8 *record) {
    u8 title[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L00_0050B308, 0, func_L00_005336A0);
    if (func_L00_0050BD30(clock) == 1) {
        u8 *s = clock;
        u8 *d = iv;

        for (i = 0; i < 8; i++) {
            d[i] = s[i];
        }
        ret = -1;
        if (func_L00_0050AFD8(title) >= 0) {
            if (func_L00_00510530(record, 0x28, scratch, title, 9, D_0049E628, iv, D_0049E5E0,
                                  D_0049E600, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *p = title;

        for (j = 0; j < 5; j++) {
            p[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050B308, 0, func_L00_005336A0);
    return ret;
}
