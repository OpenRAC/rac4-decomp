/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E86B0 (NTSC-U func_003E8550, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 x0; s32 state; s32 x8; s32 xC; } GuiManager;
extern GuiManager gui_manager;
extern void *gui_manager_init();
extern s32 gui_manager_select_page(s32 *, s32);
/* Selects which page of the current GUI manager is active; returns 1 on success. */
s32 gui_context_select(s32 index) {
    GuiManager *manager;
    if (gui_manager.state) manager = &gui_manager;
    else manager = gui_manager_init(&gui_manager);
    return gui_manager_select_page((s32 *)manager, index);
}
