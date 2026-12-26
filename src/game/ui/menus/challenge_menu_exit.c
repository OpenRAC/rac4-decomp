#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern int current_challenge_index, is_online_game, D_0021EDD8, current_level;
extern int D_00241B00[];
extern s8 D_0021F93A;
extern s8 D_0021F939;
extern s8 D_0021F938;
extern void ui_play_sound(int), challenge_menu_exit_confirmed(int), pause_menu_request_open_sound(void);
extern void ui_player_leave_menu(int, int);
extern const char *text_get(int);
extern int gui_context_current(void);
extern void ui_message_box_open(int, const char *, void (*)(int), int, int, int, int, float);
/* Exit event: asks for confirmation when a challenge is current in this level, otherwise clears
   the three flag bytes and leaves the menus. Does nothing when `current_challenge_index` is -1. */
void challenge_menu_exit(void)
{
    int s = current_challenge_index;
    if (s != -1) {
        int id = gui_context_current();
        int state = 1;
        if (!is_online_game && D_0021EDD8 == 1)
            state = 21;
        if (current_level == state && s < 8 && D_00241B00[0] == 1) {
            ui_play_sound(7);
            ui_message_box_open(4, text_get(0x362E), challenge_menu_exit_confirmed, 3, 0, 0, 0, -1.0f);
        } else {
            pause_menu_request_open_sound();
            D_0021F93A = 0;
            D_0021F939 = 0;
            D_0021F938 = 0;
            ui_player_leave_menu(id, -1);
        }
    }
}
