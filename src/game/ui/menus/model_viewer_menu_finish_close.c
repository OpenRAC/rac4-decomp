#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_show(s32, s32);
extern void model_viewer_menu_release_gui(void);
extern s32 gui_context_current(void);
extern u8 model_viewer_menus_short[];

/* Clear the flag word of the slot selected by the current index, then run the reset calls. */
void model_viewer_menu_finish_close(void) {
    u8 *temp_v0;

    temp_v0 = model_viewer_menus_short + gui_context_current() * 0x168;
    *(s32 *)(temp_v0 + 4) = 0;
    model_viewer_menu_release_gui();
    ui_box_show(gui_context_current(), 0);
    ui_menu_enter_pending_page(0);
}
