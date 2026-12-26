/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void save_dialog_show_message(int arg0, int arg1);
extern void save_select_exit(void);
extern u8 D_0021EE18[];

/* Starts action mode 6 when arg0 is set, mode 0x13 when the flag is set, otherwise opens the pause menu. */
void save_dialog_format_answer(int arg0) {
    if (arg0 != 0) {
        save_dialog_show_message(6, 0);
    } else if (D_0021EE18[0] != 0) {
        save_dialog_show_message(0x13, 0);
    } else {
        save_select_exit();
    }
}
