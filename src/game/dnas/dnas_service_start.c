/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern s32 dnas_service_started;
extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_load_driver_and_bind(void);
extern s32 dnas_seed_from_clock(void);

/* Start the device service once: the heap, then the device. Return zero, -1 when the heap does not
 * start or -0x193 when the device does not. */
s32 dnas_service_start(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_003F42F0, 0, func_00404B10);
    if (dnas_service_started == 0) {
        if (_sce_dnas_malloc_init() >= 0) {
            ret = -0x193;
            if (dnas_load_driver_and_bind() >= 0) {
                ret = 0;
                dnas_seed_from_clock();
                dnas_service_started = 1;
            }
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_003F42F0, 0, func_00404B10);
    return ret;
}
