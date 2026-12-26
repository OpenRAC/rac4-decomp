#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void model_viewer_menu_handle_input();
extern void model_viewer_menu_fill_list();
extern void model_viewer_menu_show_selected();
extern void model_viewer_menu_animate_model();
extern void model_viewer_menu_spin_models();
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_current(void);
extern u8 model_viewer_menus[];

/* Step the state of the current slot, then run its flag-selected updates. */
void model_viewer_menu_update(s32 *arg0) {
    u8 *p;
    s32 state;

    p = model_viewer_menus + gui_context_current() * 0x168;
    state = *(s32 *)p;
    switch (state) {
    case 0:
        *(s32 *)p = 2;
        break;
    case 2:
        model_viewer_menu_handle_input();
        break;
    case 1:
        gui_id_base_clear(arg0);
        break;
    }
    if (*(s32 *)(p + 4) & 1) {
        model_viewer_menu_fill_list();
    }
    if (*(s32 *)(p + 4) & 2) {
        model_viewer_menu_show_selected();
    }
    model_viewer_menu_spin_models();
    model_viewer_menu_animate_model();
}
