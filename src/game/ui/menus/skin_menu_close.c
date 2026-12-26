#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* extern declarations from the packet, then the function: mark the `skin_menu_short` block active, run the init calls, and call `streamed_class_request` when the flag is set. */
extern void streamed_texture_bank_switch(int arg0);
extern void streamed_class_request(int arg0);
extern void hud_moby_delete_all(void);
extern void ui_play_sound(s32 arg0);
extern void sound_stop_by_index(s32 arg0, s32 arg1);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 skin_menu_short[];

/* Puts the skin screen into state 1, stops its counting sound, requests the saved skins again
   and clears the menu window. */
void skin_menu_close(void) {
    *(s32 *)skin_menu_short = 1;
    ui_play_sound(6);
    sound_stop_by_index(0x1E, 0);
    streamed_texture_bank_switch(*(s32 *)(skin_menu_short + 0x13B4));
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        streamed_class_request(*(s32 *)(skin_menu_short + 0x13B8));
    }
    hud_moby_delete_all();
}
