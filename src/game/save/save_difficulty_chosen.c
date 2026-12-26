#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

void save_select_start_game();                                  /* extern */
void save_select_exit();                                  /* extern */
void difficulty_menu_close();                                 /* extern */
extern s32 game_difficulty;

/* Calls `difficulty_menu_close`(0), then leaves the save screen when the value is -1; otherwise stores it
   in `game_difficulty` and calls `save_select_start_game`. */
void save_difficulty_chosen(s32 arg0) {
    difficulty_menu_close(0);
    if (arg0 == -1) {
        save_select_exit();
        return;
    }
    game_difficulty = arg0;
    save_select_start_game();
}
