#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct SkinMenu {
    s32 state;
    s32 flags;
    u8 pad8[0x130C - 0x8];
    u8 list[0x13A4 - 0x130C];
    u8 is_swapping;
} SkinMenu;

extern SkinMenu skin_menu;

extern s32 ui_list_update(void *);
extern void skin_menu_fill_list(void);
extern void skin_menu_show_selected(void);
extern void skin_menu_update_points_counter(void);
extern void skin_menu_handle_input(void);
extern void skin_menu_slide_models(void);
extern void skin_menu_animate_models(void);
extern s32 gui_id_base_clear(s32 a0);

/* Per-frame update of the skin screen: runs its state, updates the list and refreshes what the
   dirty bits ask for, then animates the models and slides them when a swap is in progress. */
void skin_menu_update(s32 screen) {
    switch (skin_menu.state) {
    case 0:
        skin_menu.state = 2;
        break;
    case 2:
        skin_menu_handle_input();
        break;
    case 1:
        gui_id_base_clear(screen);
        break;
    }
    if (skin_menu.flags & 1) {
        skin_menu_fill_list();
    }
    ui_list_update(skin_menu.list);
    if (skin_menu.flags & 2) {
        skin_menu_show_selected();
    }
    if (skin_menu.flags & 4) {
        skin_menu_update_points_counter();
    }
    skin_menu_animate_models();
    if (skin_menu.is_swapping != 0) {
        skin_menu_slide_models();
    }
}
