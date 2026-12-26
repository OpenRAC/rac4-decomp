/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B3408 (NTSC-U func_003B3268, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls_2(void *);
extern u8 gui_manager_level[];

/* Runs the deferred callbacks of the GUI manager at `gui_manager_level`, fetching the manager with
   `gui_manager_init` when its word at +4 is zero. */
void gui_manager_run_deferred_calls_2_level(void) {
    void *manager = gui_manager_level;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(manager);
}
