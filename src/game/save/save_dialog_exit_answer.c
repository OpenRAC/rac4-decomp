/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 save_select_exit();

/* Calls `save_select_exit`. */
void save_dialog_exit_answer(void) {
    save_select_exit();
}
