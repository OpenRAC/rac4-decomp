/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CEFC0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050BD30(u8 *);
extern s32 func_L00_0050AC68(u8 *);
extern s32 func_L00_00510530(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L00_0050CA78(void);
extern u8 D_0049E608[];
extern u8 D_0049E5E0[];
extern u8 D_0049E600[];

/* Build the 32-byte report record from the device version and clock.
 * Return zero or -1. */
s32 func_L00_0050ADC0(u8 *record) {
    u8 version[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L00_0050ADC0, 0, func_L00_005336A0);
    if (func_L00_0050BD30(clock) == 1) {
        u8 *s = clock;
        u8 *d = iv;

        for (i = 0; i < 8; i++) {
            d[i] = s[i];
        }
        ret = -1;
        if (func_L00_0050AC68(version) >= 0) {
            if (func_L00_00510530(record, 0x20, scratch, version, 5, D_0049E608, iv, D_0049E5E0,
                                  D_0049E600, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *p = version;

        for (j = 0; j < 5; j++) {
            p[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050ADC0, 0, func_L00_005336A0);
    return ret;
}
