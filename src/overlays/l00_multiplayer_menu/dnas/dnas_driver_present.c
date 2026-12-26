/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFE20 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 lf_search_module_by_name(char *);

/* Return 1 if the IOP module search finds the device driver or zero. */
s32 dnas_driver_present(void) {
    s32 ret;

    DNAS_BEGIN(func_L00_0050BC20, 0, func_L00_005336A0);
    ret = lf_search_module_by_name(DNAS_STRING("Sys1_driver04")) >= 0;
    DNAS_END(func_L00_0050BC20, 0, func_L00_005336A0);
    return ret;
}
