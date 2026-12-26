#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_menu_push_page(s32 arg0, s32 arg1);
extern void ui_menu_back(s32 arg0);
extern s32 gui_context_current(void);
extern s32 current_challenge_index;
extern u8 D_0021F938;
extern u8 D_0021F939;
extern u8 D_0021F93A;

/* Depending on `current_challenge_index` and the byte D_0021F939, update the flag bytes
 * D_0021F938 / D_0021F93A and call `ui_menu_push_page` or `ui_menu_back`. */
void arena_menu_back(void) {
    s32 index = gui_context_current();

    if (current_challenge_index == -1) {
        if (D_0021F939 == 0) {
            D_0021F938 = 1;
            ui_menu_push_page(index, 3);
            return;
        }
        goto set_flag;
    }
    if (D_0021F939 == 0) {
        D_0021F93A = 0;
        D_0021F938 = 0;
        ui_menu_back(index);
        return;
    }
set_flag:
    D_0021F93A = 1;
    ui_menu_back(index);
}
