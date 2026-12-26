#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_asset_load_start(s32, s32);
extern s32 func_L00_00696588(s32);
extern u8 level_asset_load_short[];

/* When the flag at `level_asset_load_short`+0x16 is set, passes the value at +0xC to `level_asset_load_start`, calls
   func_L00_00696588 with 0, then clears the flag and the byte at +0x11 and sets the value at
   +0xC to -1. */
void level_asset_load_finish_pending(void) {
    if (level_asset_load_short[0x16] != 0) {
        level_asset_load_start(*(s32 *)(level_asset_load_short + 0xC), 0);
        func_L00_00696588(0);
        level_asset_load_short[0x16] = 0;
        *(s32 *)(level_asset_load_short + 0xC) = -1;
        level_asset_load_short[0x11] = 0;
    }
}
