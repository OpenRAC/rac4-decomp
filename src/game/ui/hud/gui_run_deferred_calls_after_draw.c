/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B3408 (NTSC-U func_003B3268, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls_2(void *);
extern u8 gui_manager[];

/* Fetches the GUI manager (building it when it has no table yet) and passes it to `gui_manager_run_deferred_calls_2`. */
void gui_run_deferred_calls_after_draw(void) {
    void *x = gui_manager;
    if (*(s32 *)((u8 *)x + 0x4) == 0) {
        x = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(x);
}
