/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B3408 (NTSC-U func_003B3268, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *gui_manager_init();
extern void gui_manager_update_sources(void *);
extern u8 gui_manager[];

/* Runs the per-frame method of every source registered in the interface manager. */
void gui_sources_update(void) {
    void *manager = gui_manager;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_update_sources(manager);
}
