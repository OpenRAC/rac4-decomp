#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void save_select_exit(void);
extern void save_dialog_show_message(s32 param_a, s32 param_b);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern s32 save_dialog_answer_value;

/* Sets the level/state flag and requests states 3 and 7, or resets the state via `save_select_exit` when arg0 is 0. */
void save_dialog_new_game_answer(s32 arg0) {
    if (arg0 != 0) {
        save_dialog_answer_value = 1;
        save_dialog_show_message(3, 0);
        sound_play_by_index(7, 0, 0);
    } else {
        save_select_exit();
    }
}
