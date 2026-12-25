/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B3408 (NTSC-U func_003B3268, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

extern void *func_005010E0();
extern void gui_manager_run_deferred_calls_2(void *);
extern u8 gui_manager_level[];

/* Runs the deferred callbacks of the GUI manager at `gui_manager_level`, fetching the manager with
   func_005010E0 when its word at +4 is zero. */
void func_L00_0061E2D8(void) {
    void *manager = gui_manager_level;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = func_005010E0();
    }
    gui_manager_run_deferred_calls_2(manager);
}
