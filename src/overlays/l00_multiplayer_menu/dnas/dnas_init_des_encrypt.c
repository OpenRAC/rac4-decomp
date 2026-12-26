/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_0055A770 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 D_004A1EC8[];
extern u8 D_004A1F58[];
extern u8 dnas_identifier_mask_mp_menu[];
extern u8 D_00532FF0[];
extern u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern void dnas_init_encrypt(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);

/* Builds two 8-byte keys XORed with `dnas_identifier_mask_mp_menu` and hands them, a table pair and a length of 8 to `dnas_init_encrypt`. */
void dnas_init_des_encrypt(void *arg0, void *arg1)
{
    void *tables[3] = {D_004A1EC8, D_004A1F58, 0};
    u8 key1[8] = {0x14, 0x90, 0x05, 0xDF, 0x74, 0x18, 0xE5, 0x06};
    u8 key2[8] = {0x15, 0x96, 0x14, 0xDF, 0x2D, 0xA5, 0x35, 0x21};
    s32 len = 8;

    dnas_init_encrypt(arg0, tables, dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, key1), dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, key2), &len, D_00532FF0, arg1);
}
