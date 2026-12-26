#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 command_menu_entries_short[];

// True when the entry's first byte is 1.
s32 command_menu_entry_is_enabled(s32 arg0, s32 arg1) {
    return *(u8 *)(command_menu_entries_short + arg1 * 0x18 + arg0 * 0x60) == 1;
}
