#include "common.h"
#include "names/resident_data.h"

extern u8 level_asset_load_short[];

// Starts or resumes the operation if idle, ready, and offset 8 is clear.
s32 func_L00_00696588(s32 arg0) {
    if (level_asset_load_short[0x12] != 0) {
        return 0;
    }
    if (level_asset_load_short[0x10] == 0 || *(s32 *)(level_asset_load_short + 8) != 0) {
        return 0;
    }
    level_asset_load_short[0x11] = 1;
    if (arg0 != 0) {
        level_asset_load_short[0x13] = 1;
    } else {
        level_asset_load_short[0x14] = 1;
    }
    return 1;
}
