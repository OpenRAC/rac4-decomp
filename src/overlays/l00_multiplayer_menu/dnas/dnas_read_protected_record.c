/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3678 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_prepare_public_key(u8 *);
extern s32 crypto_process_buffer_128_mp_menu(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_triple_cbc_decrypt_three_keys(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_unpack_record(u8 *, u32, u32 *, s32, u32, s32, s32);
extern s32 dnas_random_menu(void);
extern u8 dnas_protected_record_buffer[];
extern u8 D_00476B68[];
extern u8 dnas_protected_record_key[];

/* Read the protected record from input using the supplied material.
 * Set output and output_size and return zero or -1. */
s32 dnas_read_protected_record(u8 *input, u8 *material, u8 *output, u32 *output_size) {
    u8 msg[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L00_0050F478, 0, func_L00_005336A0);
    {
        u8 *d = dnas_protected_record_buffer;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            d[i] = input[i];
        }
    }
    if (dnas_prepare_public_key(key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (crypto_process_buffer_128_mp_menu(D_00476B68, 0x80, key, 0xA2, msg, 0x80, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (len != 0x70) {
        ret = -1;
        goto wipe;
    }
    {
        u8 *d = dnas_protected_record_buffer;
        u8 *src = msg + 0x20;
        s32 i;
        for (i = 0; i < 0x50; i++) {
            d[i] = src[i];
        }
    }
    if (dnas_triple_cbc_decrypt_three_keys((s32)dnas_protected_record_buffer, (s32)msg, (s32)(msg + 8), (s32)(msg + 16), (s32)dnas_protected_record_buffer, (s32)(msg + 24), 0x1F80) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_unpack_record(output, 0x400, output_size, (s32)(dnas_protected_record_buffer + 0xF800), 0x400, (s32)material, (s32)dnas_protected_record_key) < 0) {
        ret = -1;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *q = dnas_protected_record_buffer;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = msg;
        s32 i;
        for (i = 0; i < 0x80; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            q[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050F478, 0, func_L00_005336A0);
    return ret;
}
