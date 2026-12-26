#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 current_challenge_index, is_online_game, D_0021EE58, current_level;
extern s32 D_00241C00[];
extern u8 D_0021F9DA, D_0021F9D9, D_0021F9D8;
extern s32 gui_context_current_pal(void);
extern void ui_play_sound(s32);
extern const char *text_get(s32);
extern void challenge_menu_exit_confirmed(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_00499A30(void);
extern void ui_player_leave_menu(s32, s32);
/* Exit event: asks for confirmation when a challenge is current in this level, otherwise clears
   the three flag bytes and leaves the menus. Does nothing when `current_challenge_index` is -1. */
void challenge_menu_exit(void)
{
    s32 selected = current_challenge_index;
    if (selected != -1) {
        s32 index = gui_context_current_pal();
        s32 world = 1;
        if (!is_online_game)
            world = D_0021EE58 == 1 ? 21 : 1;
        if (current_level == world && selected < 8 && D_00241C00[0] == 1) {
            ui_play_sound(7);
            ui_message_box_open(4, text_get(0x362E), challenge_menu_exit_confirmed, 3, 0, 0, 0, -1.0f);
            return;
        }
        func_00499A30();
        D_0021F9DA = 0;
        D_0021F9D9 = 0;
        D_0021F9D8 = 0;
        ui_player_leave_menu(index, -1);
    }
}
