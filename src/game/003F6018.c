/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0B08 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 func_0012CB20(char *);
extern s32 func_0012C888(s32, s32, s32, void *);
extern s32 func_0012CA90(s32);
extern s32 D_003C5A14;

/* Stop and unload the device driver and clear the binding flag. Return zero
 * or -1. */
s32 func_003F6018(void) {
    s32 ret = -1;
    s32 module_id;
    u8 buf[16];

    DNAS_BEGIN(func_003F6018, 0, func_00404B10);
    module_id = func_0012CB20(DNAS_STRING("Sys1_driver04"));
    if (module_id >= 0 && func_0012C888(module_id, 0, 0, buf) >= 0 && func_0012CA90(module_id) >= 0) {
        ret = 0;
        D_003C5A14 = 0;
    }
    DNAS_END(func_003F6018, 0, func_00404B10);
    return ret;
}
