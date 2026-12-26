#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 command;
    u8 pad8[0x10];
} CommandMenuEntry;

extern CommandMenuEntry command_menu_entries_short[][4];

// True when the entry's word at offset 4 is zero.
s32 command_menu_entry_is_empty(s32 arg0, s32 arg1) {
    return command_menu_entries_short[arg0][arg1].command == 0;
}
