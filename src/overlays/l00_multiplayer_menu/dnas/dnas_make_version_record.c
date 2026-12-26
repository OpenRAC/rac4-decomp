/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CEFC0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_get_clock(u8 *);
extern s32 dnas_read_version_fields(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random_menu(void);
extern u8 dnas_version_record_key[];
extern u8 D_0049E5E0[];
extern u8 D_0049E600[];

/* Build the 32-byte report record from the device version and clock.
 * Return zero or -1. */
s32 dnas_make_version_record(u8 *record) {
    u8 version[16];
    u8 nonce_iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 status = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L00_0050ADC0, 0, func_L00_005336A0);
    if (dnas_get_clock(clock) == 1) {
        u8 *s = clock;
        u8 *d = nonce_iv;

        for (i = 0; i < 8; i++) {
            d[i] = s[i];
        }
        status = -1;
        if (dnas_read_version_fields(version) >= 0) {
            if (dnas_pack_record(record, 0x20, scratch, version, 5, dnas_version_record_key, nonce_iv, D_0049E5E0,
                                  D_0049E600, 2) >= 0) {
                status = 0;
            }
        }
    }
    {
        u8 *p = version;

        for (j = 0; j < 5; j++) {
            p[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L00_0050ADC0, 0, func_L00_005336A0);
    return status;
}
