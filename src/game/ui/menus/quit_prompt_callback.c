#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void rumble_clear_hero_slots(u8 *arg0);
extern void rumble_stop_hero(s32 arg0, void *arg1);
extern void level_change_request(s32 arg0, s32 arg1, s32 arg2);
extern void player_options_apply_to_controllers(void);
extern void pad_update(s32);
extern void *local_hero_get(s32 arg0);
extern u8 D_00172435[];
extern s32 *hero_count_ptr;
extern s32 saved_local_player_count;
extern s32 frontend_return_screen;

/* Message box callback: when accepted, resets every player's profile data, drops to a single
   player and requests level 0 (probably quitting to the title screen). */
void quit_prompt_callback(s32 accepted)
{
    s32 i;
    u8 *hero;

    if (accepted == 0)
        return;
    if (D_00172435[0] != 0) {
        frontend_return_screen = 1;
    } else {
        frontend_return_screen = 0;
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        hero = local_hero_get(i);
        if (hero != NULL) {
            if (*(u8 **)(hero + 0x2F00) != NULL) {
                rumble_stop_hero(0, *(u8 **)(hero + 0x2F00));
                (*(u8 **)(hero + 0x2F00))[0x188] = 0;
                (*(u8 **)(hero + 0x2F00))[0x189] = 0;
                pad_update(*(s32 *)(hero + 0x2F00));
            }
            rumble_clear_hero_slots(*(u8 **)(hero + 0x2F00));
        }
    }
    saved_local_player_count = *hero_count_ptr;
    *hero_count_ptr = 1;
    player_options_apply_to_controllers();
    level_change_request(0, 1, -1);
}
