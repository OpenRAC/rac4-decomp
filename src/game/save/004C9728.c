#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_004C94F8(s32 index);
extern void func_00501498(s32 *arg0);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern void func_00505C90(s32);
s32 save_menu_mode = 0;
// Calls the `gui_context_current` / func_004C94F8 chain and the `gui_context_select` / func_00505C90 calls for arg0, then sets `save_menu_mode` to 1.
void func_004C9728(s32 arg0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    func_00501498((s32 *)func_004C94F8(arg0));
    func_00505C90(func_004C94F8(arg0));
    gui_context_select(temp_s1);
    save_menu_mode = 1;
}
