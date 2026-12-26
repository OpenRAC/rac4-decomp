#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 options_menu_tabs[];
extern u8 options_menu_states_short[];

typedef void (*fn_004B8B20)(u32, void *, s32);

/* Dispatches into a 0x14-byte record table: `options_menu_states_short`[`gui_context_current`()].f4 selects the
   record in `options_menu_tabs`, whose f10 is called with -1 or 1 depending on arg0. */
void options_menu_step_tab_value(s32 arg0)
{
    u8 *base;
    s32 *entry;

    base = options_menu_states_short + (gui_context_current() << 4);
    entry = (s32 *)(options_menu_tabs - (-(((s32 *)base)[1] * 0x14)));
    ((fn_004B8B20)entry[4])((arg0 != 0) ? 0xFFFFFFFFu : 1, entry, 0x14);
}
