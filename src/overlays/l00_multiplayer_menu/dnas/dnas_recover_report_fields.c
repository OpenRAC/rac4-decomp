/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D40A8 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_prepare_public_key(u8 *);
extern s32 crypto_process_buffer_128_mp_menu(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_triple_cbc_decrypt_three_keys(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_random_menu(void);

/* Recover the 32-byte and 40-byte report fields from input into
 * short_field and long_field. Return zero or -1. */
s32 dnas_recover_report_fields(u8 *input, u8 *short_field, u8 *long_field) {
    u8 message[0x80];
    u8 data[0x400];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L00_0050FEA8, 0, func_L00_005336A0);
    {
        u8 *d = data;
        u8 *p = input;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            d[i] = p[i];
        }
    }
    ret = -1;
    if (dnas_prepare_public_key(key) >= 0
        && crypto_process_buffer_128_mp_menu(input + 0xFC00, 0x80, key, 0xA2, message, 0x80, &len) >= 0
        && len == 0x70) {
        {
            u8 *d = data;
            u8 *p = message + 0x20;
            s32 i;
            for (i = 0; i < 0x50; i++) {
                d[i] = p[i];
            }
        }
        ret = -1;
        if (dnas_triple_cbc_decrypt_three_keys((s32)data, (s32)message, (s32)(message + 8), (s32)(message + 0x10), (s32)data, (s32)(message + 0x18), 0x80) >= 0) {
            {
                u8 *d = long_field;
                u8 *p = data + 0x80;
                u32 i;
                for (i = 0; i < 0x28; i++) {
                    d[i] = p[i];
                }
            }
            {
                u8 *d = short_field;
                u8 *p = data + 0xA8;
                u32 i;
                for (i = 0; i < 0x20; i++) {
                    d[i] = p[i];
                }
            }
            ret = 0;
        }
    }
    {
        u8 *d = message;
        u32 i;
        for (i = 0; i < 0x80; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = data;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050FEA8, 0, func_L00_005336A0);
    return ret;
}
