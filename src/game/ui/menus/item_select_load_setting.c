#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s16 D_00171B76[];
extern u8 item_select_screens_short[];

// Store the owner's data value at offset 0x38 and clear offset 0x3C.
void item_select_load_setting(void) {
    u8 *entry = item_select_screens_short + gui_context_current() * 0x64;
    *(s32 *)(entry + 0x38) = D_00171B76[0];
    *(u8 *)(entry + 0x3C) = 0;
}
