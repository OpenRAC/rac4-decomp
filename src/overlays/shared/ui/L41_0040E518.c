#include "common.h"
#include "names/level_41.h"

extern u8 command_menu_entries_short[];

// True when the entry's first byte is 1.
s32 func_L41_0040E518(s32 arg0, s32 arg1) {
    return *(u8 *)(command_menu_entries_short + arg1 * 0x18 + arg0 * 0x60) == 1;
}
