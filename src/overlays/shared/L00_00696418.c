#include "common.h"
#include "names/resident_data.h"

extern unsigned char level_asset_load_short[];

// Check byte at offset 0x16 and set byte at 0x11 if non-zero
void func_L00_00696418(void) {
    if (level_asset_load_short[0x16] != 0) {
        level_asset_load_short[0x11] = 1;
    }
}
