/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CEA80 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern u8 dnas_empty_device_record_key[];
extern u8 D_0049E5B8[];
extern u8 D_0049E5D8[];
extern s32 dnas_get_clock(u8 *);
extern s32 dnas_write_empty_device_data(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random_menu(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Format the placeholder and clock into a 56-byte record at out.
 * Return zero or -1. */
s32 dnas_write_empty_device_record(u8 *out) {
    u8 key[32];
    u8 id[8];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;

    DNAS_BEGIN(func_L00_0050A880, 0, func_L00_005336A0);
    if (dnas_get_clock(clock) == 1) {
        copy(id, clock, 8);
        if (dnas_write_empty_device_data(key) < 0) {
            ret = -1;
        } else if (dnas_pack_record(out, 0x38, scratch, key, 0x20, dnas_empty_device_record_key, id,
                                     D_0049E5B8, D_0049E5D8, 2) < 0) {
            ret = -1;
        } else {
            ret = 0;
        }
    }
    randfill(key, 32);
    DNAS_END(func_L00_0050A880, 0, func_L00_005336A0);
    return ret;
}
