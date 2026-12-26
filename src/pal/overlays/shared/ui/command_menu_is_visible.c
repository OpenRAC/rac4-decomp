#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

/* The level 41 instance is a getter; other overlay instances have different callees. */
extern s32 func_L00_005C8380(s32);
extern s32 gui_element_get_visible_level(s32, u8 *);
extern void gui_context_select(s32);
extern s32 gui_context_current_pal(void);
extern s32 command_menu_root_ids[];

s32 command_menu_is_visible(s32 arg0)
{
    s32 previous;
    s32 index;
    u8 value[16];

    value[0] = 0;
    previous = gui_context_current_pal();
    gui_context_select(arg0);
    index = func_L00_005C8380(arg0);
    gui_element_get_visible_level(command_menu_root_ids[index], value);
    gui_context_select(previous);
    return value[0];
}
