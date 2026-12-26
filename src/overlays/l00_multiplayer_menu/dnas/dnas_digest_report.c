/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3408 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern void dnas_sha1_mp_menu(u8 *, s32, u8 *);
extern s32 dnas_random_menu(void);

/* Combine the report and suffix digests in output for challenge processing.
 * Return zero. */
s32 dnas_digest_report(u8 *report, u8 *output) {
    u8 full_digest[0x14];
    u8 suffix_digest[0x14];
    u8 *cursor;

    DNAS_BEGIN(func_L00_0050F208, 0, func_L00_005336A0);
    dnas_sha1_mp_menu(report, 0x100, full_digest);
    cursor = suffix_digest;
    dnas_sha1_mp_menu(report + 0x14, 0xEC, cursor);
    {
        s32 i;
        for (i = 0; i < 0x14; i++) {
            output[i] = cursor[i];
        }
    }
    {
        u8 *d = output + 0x14;
        u8 *p = full_digest;
        s32 i;
        for (i = 0; i < 0xC; i++) {
            d[i] = p[i];
        }
    }
    {
        u8 *d = full_digest;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = cursor;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050F208, 0, func_L00_005336A0);
    return 0;
}
