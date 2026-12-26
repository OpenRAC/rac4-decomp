#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_player_try_equip_weapon(s32, s32);
extern s32 *weapon_current_slot(s32);
extern void quick_select_request_split_redraw(void);
extern void dpad_hud_request_redraw(void);
extern s32 quick_select_short[];

/* When hold is set, stores the current weapon as the player's override; otherwise clears the
   override and equips the current weapon. */
void quick_select_set_weapon_override(s32 player, s32 hold) {
    void *menu;
    s32 *temp_v0;
    s32 idx;

    idx = player;
    menu = (void *)((u8 *)quick_select_short + (idx * 0xB8));

    if (hold != 0) {
        temp_v0 = weapon_current_slot(player);
        *(s32 *)((u32)menu + 0x24) = *temp_v0;
    } else {
        *(s32 *)((u32)menu + 0x24) = 0;
        temp_v0 = weapon_current_slot(player);
        ui_player_try_equip_weapon(player, *temp_v0);
    }

    quick_select_request_split_redraw();
    dpad_hud_request_redraw();
}
