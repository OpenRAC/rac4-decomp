/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

extern u8 D_001711BD;
extern s32 level_asset_load_start(s32, s32);
extern void level_asset_load_request(void);
extern void level_asset_load_request_and_start(void);

/* When the byte at D_001711BD is set, either calls a routine with 1 (second argument nonzero) or
   the two-step routine; otherwise calls the load request routine. */
void mission_world_request_load(s32 key, s32 flag) {
    if (D_001711BD != 0) {
        if (flag != 0) {
            level_asset_load_start(key, 1);
            return;
        }
        level_asset_load_request_and_start();
        return;
    }
    level_asset_load_request();
}
