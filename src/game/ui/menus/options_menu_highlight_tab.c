#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct OptionsMenuState {
    u8 pad0[4];
    s32 selected_tab;
    u8 pad8[8];
} OptionsMenuState;

typedef struct OptionsTab {
    u8 enabled;
    u8 pad1[7];
    s32 title_element_id;
    s32 unkC;
    u8 pad10[4];
} OptionsTab;

extern OptionsMenuState options_menu_states[];
extern OptionsTab options_menu_tabs[];
extern s32 options_menu_page;
extern s32 gui_context_current(void);
extern s32 ui_id_offset(void *, s32);
extern s32 gui_element_set_color(s32, s32);

/* Colors the two elements of the current player's selected options tab: bright when the tab is
   enabled, dimmer otherwise. */
void options_menu_highlight_tab(void) {
    s32 tab = options_menu_states[gui_context_current()].selected_tab;
    s32 color = (options_menu_tabs[tab].enabled != 0) ? 0x80808080 : 0x80404040;

    gui_element_set_color(ui_id_offset(&options_menu_page, options_menu_tabs[tab].title_element_id), color);
    gui_element_set_color(ui_id_offset(&options_menu_page, options_menu_tabs[tab].unkC), color);
}
