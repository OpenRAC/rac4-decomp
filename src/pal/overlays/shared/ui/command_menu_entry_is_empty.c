#include "common.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Type1;
extern Type1 command_menu_entries_short[][4];
s32 command_menu_entry_is_empty(s32 arg0, s32 arg1) {
    return command_menu_entries_short[arg0][arg1].f4 == 0;
}
