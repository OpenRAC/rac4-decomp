#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Type1;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern u8 options_menu_tabs[];
extern s32 options_menu_page;
extern Type1 options_menu_states[];

/* Colors the two elements of the current player's selected options tab: bright when the tab is
   enabled, dimmer otherwise. */
void options_menu_highlight_tab(void) {
    s32 k;
    u32 color;

    color = (ee_rgb(0x40, 0x40, 0x40) | ee_alpha(0x80));
    k = options_menu_states[gui_context_current()].f4;
    if (*((k * 0x14) + options_menu_tabs) != 0) {
        color = (ee_rgb(0x80, 0x80, 0x80) | ee_alpha(0x80));
    }
    gui_element_set_color(ui_id_offset(&options_menu_page, *(s32 *)(options_menu_tabs + k * 0x14 + 8)), color);
    gui_element_set_color(ui_id_offset(&options_menu_page, *(s32 *)(options_menu_tabs + k * 0x14 + 0xC)), color);
}
