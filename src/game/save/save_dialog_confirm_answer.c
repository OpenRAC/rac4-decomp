#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern unsigned char D_0021EE18;
int save_dialog_answer_value = 1;
extern int sound_play_by_index(int, int, void *);
extern void save_dialog_show_message(int, int);
/* Answer to a yes/no question: yes starts the save flow (dialog state 2 when D_0021EE18 is set,
   else 15); no returns to the slot list. */
void save_dialog_confirm_answer(int accepted)
{
    if (accepted) {
        if (D_0021EE18) {
            save_dialog_answer_value = 1;
            sound_play_by_index(14, 0, 0);
            save_dialog_show_message(2, 0);
        } else
            save_dialog_show_message(15, 0);
    } else {
        sound_play_by_index(12, 0, 0);
        save_dialog_show_message(1, 0);
    }
}
