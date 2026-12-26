#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 current_challenge_index;

void ui_menu_back(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
extern s8 D_0021F938;

/* Goes back a menu level when a challenge is active (`current_challenge_index` is not -1), clearing D_0021F938. */
void star_map_back(void) {
    s32 player;

    player = gui_context_current();
    if (current_challenge_index != -1) {
        D_0021F938 = 0;
        ui_menu_back(player);
    }
}
