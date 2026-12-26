/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern const MenuTransferTableEntry D_003CBD20;
extern const MenuTransferTableEntry D_003CBDB0;
extern u8 dnas_provider_id_mask[];
s32 des3_key_type_get(const MenuTransferDescriptor **);

static inline void copy8(u8 *dst, u8 *src)
{
    s32 i;

    for (i = 0; i < 8; i++)
        dst[i] = src[i];
}

static inline void wipe(u8 *dst, s32 n)
{
    /* The final decrement updates the address without forming a pointer before dst. */
    u32 address = (u32)(dst + n - 1);

    for (n--; n >= 0; n--) {
        *(u8 *)address = 0;
        --address;
    }
}

/* Copies three 8-byte inputs into a stack buffer, XORs two 8-byte keys with `dnas_provider_id_mask`, calls `dnas_init_decrypt` with
 * the buffer, a table pair and {d, 8}, then zeroes the buffer and returns the worker's result. */
s32 dnas_init_three_key_cbc_decrypt(u8 *a, u8 *b, u8 *c, s32 d, Request **out)
{
    MenuTransferTables tables = {{&D_003CBD20, &D_003CBDB0, 0}};
    u8 buf[24];
    s32 info[2];
    u8 key1[8] = {0x14, 0x90, 0x05, 0x80, 0x4C, 0xFF, 0x73, 0xEC};
    u8 key2[8] = {0x13, 0x97, 0x15, 0xDF, 0xD6, 0xAC, 0x95, 0x3A};
    s32 r;

    copy8(buf, a);
    copy8(buf + 8, b);
    copy8(buf + 16, c);
    info[0] = d;
    info[1] = 8;
    r = dnas_init_decrypt(buf, tables.entries, dnas_mix_identifier(dnas_provider_id_mask, key1), (s32)dnas_mix_identifier(dnas_provider_id_mask, key2), info, des3_key_type_get, out);
    wipe(buf, 24);
    return r;
}
