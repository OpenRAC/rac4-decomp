#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 difficulty_menu_get_screen(s32);
void gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
s32 difficulty_menu_initial_choice = 0;
typedef struct DifficultyMenu {char _p0[0x10];s32 on_choice;char _p14[8];} DifficultyMenu;
extern DifficultyMenu difficulty_menu_screens[];

/* Registers the difficulty screen under the player's context and stores the initial difficulty
   and the callback that receives the choice. */
void difficulty_menu_open(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    gui_id_base_reset(difficulty_menu_get_screen(arg0));
    gui_queue_screen(difficulty_menu_get_screen(arg0));
    gui_context_select(temp_s1);
    difficulty_menu_initial_choice = arg2;
    difficulty_menu_screens[arg0].on_choice=arg1;
}
