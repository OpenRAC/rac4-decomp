/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 guber_pools_update_level();
s32 guber_proxy_pools_update();
s32 guber_events_deliver_pending();
s32 vehicles_update();
s32 shots_update();
s32 func_L00_006F9558();
extern s32 is_multiplayer_view[];
#define D_0021E6B4 (D_0021E6B4_[0])

/* Runs the per-frame updates in turn, including the two sets of object lists, and one more
   update when `is_multiplayer` is 1. */
void level_objects_update(void) {
    guber_events_deliver_pending();
    vehicles_update();
    shots_update();
    guber_proxy_pools_update();
    guber_pools_update_level();
    if (is_multiplayer == 1) {
        func_L00_006F9558();
    }
}
