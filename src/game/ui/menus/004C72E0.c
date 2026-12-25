#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern int current_challenge_index, is_online_game, D_0021EDD8, current_level;
extern int D_00241B00[];
extern void func_00497980(int), challenge_menu_cancel_confirmed(int), func_0049B208(int);
extern const char *text_get(int);
extern int gui_context_current(void);
extern void func_0049E790(int, const char *, void (*)(int), int, int, int, int, float);
/* When a challenge is current in this level, asks for confirmation (string 0x362E) before
   leaving; otherwise closes the screen. Does nothing when `current_challenge_index` is -1. */
void func_004C72E0(void)
{
    if (current_challenge_index != -1) {
        int state = 1;
        if (!is_online_game && D_0021EDD8 == 1)
            state = 21;
        if (current_level == state && current_challenge_index < 8 && D_00241B00[0] == 1) {
            func_00497980(7);
            func_0049E790(4, text_get(0x362E), challenge_menu_cancel_confirmed, 3, 0, 0, 0, -1.0f);
        } else
            func_0049B208(gui_context_current());
    }
}
