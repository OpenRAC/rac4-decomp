#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 D_0021EE18;
extern s32 *hero_count_ptr;
extern char *first_player_pad;
extern s32 ui_player_can_use_menu(s32 playerIndex, u32 previousState);
extern char *local_hero_get(s32 playerIndex);
extern s32 ui_menu_button_from_mask(u32 mask);

/* When the player may use the menu, takes the pressed-button bits from the controller, clears
   them and returns the menu button code; else returns 0. */
s32 ui_player_take_menu_button(s32 player, u32 owner)
{
    char *pad = NULL;

    if (ui_player_can_use_menu(player, owner)) {
        if (D_0021EE18) {
            pad = first_player_pad;
        } else if (player < *hero_count_ptr) {
            pad = *(char **)(local_hero_get(player) + 0x2F00);
        }
    }
    if (pad != NULL) {
        s32 result = ui_menu_button_from_mask(*(u32 *)(pad + 0x1C4));
        *(u32 *)(pad + 0x1C4) = 0;
        return result;
    }
    return 0;
}
