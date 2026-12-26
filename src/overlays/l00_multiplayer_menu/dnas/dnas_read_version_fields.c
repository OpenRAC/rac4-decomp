/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CEE68 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern s32 dnas_read_version_record(u8 *);

/* Expand the packed version fields into out in display order. Return five
 * bytes or a negative status. */
s32 dnas_read_version_fields(u8 *out) {
    u8 record[8];
    s32 ret;
    s32 i;
    u8 *p;

    DNAS_BEGIN(func_L00_0050AC68, 0, func_L00_005336A0);
    if (dnas_report_initialized != 1) {
        ret = -8;
    } else {
        ret = -0x192;
        if (dnas_read_version_record(record) != 0) {
            ret = 5;
            out[0] = record[3] >> 4;
            out[1] = record[3] & 0xF;
            out[2] = record[2];
            out[3] = record[1];
            out[4] = record[0];
        }
    }
    i = 4;
    p = &record[4];
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    DNAS_END(func_L00_0050AC68, 0, func_L00_005336A0);
    return ret;
}
