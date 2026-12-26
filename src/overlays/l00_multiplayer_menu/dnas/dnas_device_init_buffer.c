/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCBD8 (src/levels/39_multiplayer_menu/L39_004CCBD8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_validate_input(s32);
extern s32 dnas_driver_bind(void);
extern void dnas_seed_from_clock_menu(void);
extern s32 dnas_report_initialized;

/* Initialize the device layer with input, bind its driver and seed the random
 * generator. Return zero or a negative status. */
s32 dnas_device_init_buffer(s32 input) {
    s32 ret = -1;

    DNAS_BEGIN(func_L00_00508B18, 0, func_L00_005336A0);
    if (dnas_report_initialized != 0) {
        ret = 0;
    } else if (_sce_dnas_malloc_init() >= 0) {
        s32 initialized;

        ret = -0x193;
        initialized = dnas_validate_input(input);
        if (initialized == 1) {
            if (dnas_driver_bind() >= 0) {
                dnas_seed_from_clock_menu();
                ret = 0;
                dnas_report_initialized = initialized;
            }
        }
    }
    DNAS_END(func_L00_00508B18, 0, func_L00_005336A0);
    return ret;
}
