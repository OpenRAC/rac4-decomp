/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCE58 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 D_003C5A10;
extern s32 func_003F6018(void);
extern void dnas_heap_shutdown(void);

/* Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 func_003F4410(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_003F4410, 0, func_00404B10);
    if (D_003C5A10 == 1) {
        if (func_003F6018() >= 0) {
            ret = 0;
            dnas_heap_shutdown();
            D_003C5A10 = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_003F4410, 0, func_00404B10);
    return ret;
}
