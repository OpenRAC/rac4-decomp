/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Shaped like src/overlays/l00_multiplayer_menu/dnas/dnas_init_des_encrypt.c. */

extern u8 D_004A1E98[];
extern u8 D_004A1F88[];
extern u8 dnas_identifier_mask_mp_menu[];
extern u8 D_00532FF0[];
extern u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern s32 dnas_init_decrypt_menu(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);

/* Builds two 8-byte keys XORed with `dnas_identifier_mask_mp_menu` and hands them, a table pair and a length of 8 to `dnas_init_decrypt_menu`. */
s32 dnas_init_des_decrypt_menu(void *arg0, void *arg1)
{
    void *tables[3] = {D_004A1E98, D_004A1F88, 0};
    u8 key1[8] = {0x14, 0x90, 0x05, 0xDF, 0x74, 0x18, 0xE5, 0x06};
    u8 key2[8] = {0x15, 0x96, 0x14, 0xDF, 0x2D, 0xA5, 0x35, 0x21};
    s32 len = 8;

    return dnas_init_decrypt_menu(arg0, tables, dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, key1), dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, key2), &len, D_00532FF0, arg1);
}
