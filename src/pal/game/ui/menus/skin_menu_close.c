#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void ui_play_sound(s32);
extern void sound_stop_by_index(s32, s32);
extern void streamed_texture_bank_switch(s32);
extern void streamed_class_request(s32);
extern void hud_moby_delete_all_pal(void);
extern u8 D_00321B98[];
extern s32 is_online_game;
extern s32 D_0021EE58;

// Sets the first word of D_00321B98 to 1, runs `ui_play_sound`(6), `sound_stop_by_index`(30, 0) and
// `streamed_texture_bank_switch` on its +0x13B4 word (and `streamed_class_request` on +0x13B8 when `is_online_game` is 0 and
// D_0021EE58 is 1), clears its byte at +0x13A4 and runs `hud_moby_delete_all_pal`.
void skin_menu_close(void) {
    *(s32 *)D_00321B98 = 1;
    ui_play_sound(6);
    sound_stop_by_index(0x1E, 0);
    streamed_texture_bank_switch(*(s32 *)(D_00321B98 + 0x13B4));
    if (is_online_game == 0 && D_0021EE58 == 1) {
        streamed_class_request(*(s32 *)(D_00321B98 + 0x13B8));
    }
    D_00321B98[0x13A4] = 0;
    hud_moby_delete_all_pal();
}
