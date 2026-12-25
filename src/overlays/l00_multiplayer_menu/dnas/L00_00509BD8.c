/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDDD8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;

/* Return 1 when the device service is available or -8 otherwise. */
s32 func_L00_00509BD8(void) {
    s32 ret;

    DNAS_BEGIN(func_L00_00509BD8, 0, func_L00_005336A0);
    ret = -8;
    if (dnas_report_initialized == 1) {
        ret = 1;
    }
    DNAS_END(func_L00_00509BD8, 0, func_L00_005336A0);
    return ret;
}
