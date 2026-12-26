/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 phase;
    u8 pad04[0xC];
    s32 index;
    u8 pad14[0x60];
} MenuState;

typedef struct {
    s32 first;
    s32 second;
} Resource;

extern MenuState weapon_mod_menus[];
extern Resource weapon_mod_menu_tab_elements[];
extern s32 D_00221880;
extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *group, s32 item);
extern s32 gui_element_set_color_ntsc(s32 handle, u32 color);

/* Gives the current tab's widget the normal color. */
void weapon_mod_menu_unhighlight_tab(void)
{
    u32 menu_address = (u32)weapon_mod_menus;
    u32 context = (u32)gui_context_current();
    s32 widget;

    menu_address -= 0u - context * sizeof(MenuState);
    widget = ui_id_offset(&D_00221880, weapon_mod_menu_tab_elements[((MenuState *)menu_address)->index].first);
    gui_element_set_color_ntsc(widget, 0x80808080u);
}
