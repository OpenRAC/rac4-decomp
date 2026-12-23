/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4E68 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050DAA0(void *, void *, void *, s32);
extern s32 func_L00_0050DD30(void *, void *, void *, void *, s32);
extern s32 func_L00_0050CA78(void);
extern u8 D_0049E870[];
extern u8 D_0049E868[];

/* Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 func_L00_00510C68(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *p;

    DNAS_BEGIN(func_L00_00510C68, 0, func_L00_005336A0);
    if (func_L00_0050DAA0(D_0049E870, D_0049E868, key, 1) >= 0) {
        if (func_L00_0050DD30(field, key, field, D_0049E868, 4) >= 0) {
            ret = 0;
        }
    }
    p = key;
    for (i = 0; i < 8; i++) {
        p[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L00_00510C68, 0, func_L00_005336A0);
    return ret;
}
