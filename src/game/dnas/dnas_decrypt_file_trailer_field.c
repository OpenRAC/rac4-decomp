/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4E68 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern s32 dnas_des_decrypt(void *, void *, void *, s32);
extern s32 dnas_des_cbc_decrypt_blocks(void *, void *, void *, void *, s32);
extern s32 dnas_random(void);
extern u8 dnas_trailer_field_wrapped_key[];
extern u8 dnas_trailer_field_iv[];

/* Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 dnas_decrypt_file_trailer_field(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *p;

    DNAS_BEGIN(func_003F8D00, 0, func_00404B10);
    if (dnas_des_decrypt(dnas_trailer_field_wrapped_key, dnas_trailer_field_iv, key, 1) >= 0) {
        if (dnas_des_cbc_decrypt_blocks(field, key, field, dnas_trailer_field_iv, 4) >= 0) {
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
