/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_menu_back(s32);
s32 save_select_start_game();
extern s32 D_0021EEB4_[];
#define D_0021EEB4 (D_0021EEB4_[0])

/* Leaves the save screen: through `save_select_start_game` when D_0021EEB4 is set, otherwise through
   `ui_menu_back`(0). */
void save_select_exit(void) {
    if (D_0021EEB4 != 0) {
        save_select_start_game();
        return;
    }
    ui_menu_back(0);
}
