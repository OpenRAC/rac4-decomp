/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCE58 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern s32 dnas_service_started;
extern s32 dnas_unload_driver(void);
extern void dnas_heap_shutdown(void);

/* Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 dnas_service_stop(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_003F4410, 0, func_00404B10);
    if (dnas_service_started == 1) {
        if (dnas_unload_driver() >= 0) {
            ret = 0;
            dnas_heap_shutdown();
            dnas_service_started = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_003F4410, 0, func_00404B10);
    return ret;
}
