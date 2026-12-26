/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CE4A0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern s32 dnas_read_device_record(u8 *);
extern s32 dnas_read_unit_record(u8 *);
extern s32 dnas_random_menu(void);

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Combine fields of the two device records in out. Return the packed size
 * or a negative error. */
s32 dnas_pack_device_fields(u8 *out) {
    u8 device[8];
    u8 unit[8];
    s32 ret;
    s32 i;

    DNAS_BEGIN(func_L00_0050A2A0, 0, func_L00_005336A0);
    if (dnas_report_initialized != 1) {
        ret = -8;
    } else if (dnas_read_device_record(device) == 0) {
        ret = -0x191;
    } else if (dnas_read_unit_record(unit) == 0) {
        ret = -0x191;
    } else {
        out[0] = unit[2];
        out[1] = unit[1];
        out[2] = unit[0];
        out[3] = device[0];
        out[4] = device[7];
        out[5] = device[6];
        out[6] = device[5];
        out[7] = device[4];
        for (i = 7; i >= 0; i--) {
            out[8 + i] = 0;
        }
        ret = 0x10;
    }
    randfill(device, 8);
    randfill(unit, 8);
    DNAS_END(func_L00_0050A2A0, 0, func_L00_005336A0);
    return ret;
}
