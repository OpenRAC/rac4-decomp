/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4E68 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_des_decrypt_menu(void *, void *, void *, s32);
extern s32 dnas_des_cbc_decrypt(void *, void *, void *, void *, s32);
extern s32 dnas_random_menu(void);
extern u8 D_0049E870[];
extern u8 D_0049E868[];

/* Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 dnas_decode_file_field_menu(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *p;

    DNAS_BEGIN(func_L00_00510C68, 0, func_L00_005336A0);
    if (dnas_des_decrypt_menu(D_0049E870, D_0049E868, key, 1) >= 0) {
        if (dnas_des_cbc_decrypt(field, key, field, D_0049E868, 4) >= 0) {
            ret = 0;
        }
    }
    p = key;
    for (i = 0; i < 8; i++) {
        p[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L00_00510C68, 0, func_L00_005336A0);
    return ret;
}
