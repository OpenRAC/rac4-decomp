/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCE58 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern s32 dnas_driver_unload(void);
extern void dnas_release_shared(void);

/* Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 dnas_device_shutdown(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_L00_00508C58, 0, func_L00_005336A0);
    if (dnas_report_initialized == 1) {
        if (dnas_driver_unload() >= 0) {
            ret = 0;
            dnas_release_shared();
            dnas_report_initialized = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_L00_00508C58, 0, func_L00_005336A0);
    return ret;
}
