#include "common.h"
#include "names/levels.h"

extern s32 level_asset_load_start(s32, s32);
extern s32 level_asset_load_get_pending();

// Compares the current value with the argument: equal returns 1, otherwise the argument is forwarded with flag 1.
s32 mission_world_preload(s32 arg0) {
    if (level_asset_load_get_pending() == arg0) {
        return 1;
    }
    return level_asset_load_start(arg0, 1);
}
