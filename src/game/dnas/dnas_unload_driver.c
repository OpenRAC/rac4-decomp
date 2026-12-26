/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0B08 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern s32 lf_search_module_by_name(char *);
extern s32 lf_stop_module(s32, s32, s32, void *);
extern s32 lf_unload_module(s32);
extern s32 dnas_driver_loaded;

/* Stop and unload the device driver and clear the binding flag. Return zero
 * or -1. */
s32 dnas_unload_driver(void) {
    s32 ret = -1;
    s32 module_id;
    u8 buf[16];

    DNAS_BEGIN(func_003F6018, 0, func_00404B10);
    module_id = lf_search_module_by_name(DNAS_STRING("Sys1_driver04"));
    if (module_id >= 0 && lf_stop_module(module_id, 0, 0, buf) >= 0 && lf_unload_module(module_id) >= 0) {
        ret = 0;
        dnas_driver_loaded = 0;
    }
    DNAS_END(func_003F6018, 0, func_00404B10);
    return ret;
}
