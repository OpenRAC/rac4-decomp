/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0B08 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 func_0012CB20(char *);
extern s32 func_0012C888(s32, s32, s32, void *);
extern s32 func_0012CA90(s32);
extern s32 D_00499E4C;

/* Stop and unload the device driver and clear the binding flag. Return zero
 * or -1. */
s32 func_L00_0050C908(void) {
    s32 ret = -1;
    s32 module_id;
    u8 buf[16];

    DNAS_BEGIN(func_L00_0050C908, 0, func_L00_005336A0);
    module_id = func_0012CB20(DNAS_STRING("Sys1_driver04"));
    if (module_id >= 0 && func_0012C888(module_id, 0, 0, buf) >= 0 && func_0012CA90(module_id) >= 0) {
        ret = 0;
        D_00499E4C = 0;
    }
    DNAS_END(func_L00_0050C908, 0, func_L00_005336A0);
    return ret;
}
