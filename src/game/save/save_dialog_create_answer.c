/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void save_dialog_show_message(int arg0, int arg1);
extern void save_select_exit(void);
extern unsigned char D_0021EE18[];
int save_dialog_answer_value = 0;

// Starts the gameplay action selected by the mode argument, or opens the pause menu when no mode is given.
void save_dialog_create_answer(int arg0) {
    int var_a0;

    if (arg0 != 0) {
        var_a0 = 0xA;
        goto block_4;
    }
    if (D_0021EE18[0] != 0) {
        var_a0 = 0x12;
        save_dialog_answer_value = 1;
block_4:
        save_dialog_show_message(var_a0, 0);
        return;
    }
    save_select_exit();
}
