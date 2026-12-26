#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void difficulty_menu_close(s32);
extern s32 sound_play_by_index(s32, s32, void *);
extern void save_dialog_show_message(s32, s32);
extern s32 game_difficulty;
s32 save_menu_mode = -1;

/* Set up the menu transition for the requested selection. */
void save_new_game_difficulty_chosen(s32 selection)
{
    difficulty_menu_close(0);
    if (selection == -1) {
        sound_play_by_index(8, 0, 0);
        save_dialog_show_message(1, 0);
    } else {
        game_difficulty = selection;
        sound_play_by_index(14, 0, 0);
        if (!save_menu_mode)
            save_dialog_show_message(24, 0);
        else
            save_dialog_show_message(15, 0);
    }
}
