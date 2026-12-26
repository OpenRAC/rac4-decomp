/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_0050D568 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 D_004A1E38[];
extern u8 D_004A1F28[];
extern u8 dnas_identifier_mask_mp_menu[];
u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern s32 dnas_init_encrypt(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);
s32 crypto_get_triple_key_param_methods(s32 *);

static inline void copy8(u8 *dst, u8 *src)
{
    s32 i;

    for (i = 0; i < 8; i++)
        dst[i] = src[i];
}

static inline void wipe(u8 *dst, s32 n)
{
    u8 *p = dst + n - 1;

    for (n--; n >= 0; n--)
        *p-- = 0;
}

/* Joins three 8-byte keys, sets up a three-key encryption request with unmasked method data,
   then wipes the joined key. Returns the status. */
s32 dnas_init_triple_cbc_encrypt(u8 *key1_in, u8 *key2_in, u8 *key3_in, s32 mode, void *request_out)
{
    void *tables[3] = {D_004A1E38, D_004A1F28, 0};
    u8 keys[24];
    s32 info[2];
    u8 first_label[8] = {0x14, 0x90, 0x05, 0x80, 0x4C, 0xFF, 0x73, 0xEC};
    u8 second_label[8] = {0x13, 0x97, 0x15, 0xDF, 0xD6, 0xAC, 0x95, 0x3A};
    s32 status;

    copy8(keys, key1_in);
    copy8(keys + 8, key2_in);
    copy8(keys + 16, key3_in);
    info[0] = mode;
    info[1] = 8;
    status = dnas_init_encrypt(keys, tables, dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, first_label), dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, second_label), info, (u8 *)crypto_get_triple_key_param_methods, request_out);
    wipe(keys, 24);
    return status;
}
