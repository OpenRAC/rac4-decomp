/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4E68 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 func_003F7180(void *, void *, void *, s32);
extern s32 func_003F73E0(void *, void *, void *, void *, s32);
extern s32 dnas_random(void);
extern u8 D_003CB8B0[];
extern u8 D_003CB8A8[];

/* Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 func_003F8D00(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *p;

    DNAS_BEGIN(func_003F8D00, 0, func_00404B10);
    if (func_003F7180(D_003CB8B0, D_003CB8A8, key, 1) >= 0) {
        if (func_003F73E0(field, key, field, D_003CB8A8, 4) >= 0) {
            ret = 0;
        }
    }
    p = key;
    for (i = 0; i < 8; i++) {
        p[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_003F8D00, 0, func_00404B10);
    return ret;
}
