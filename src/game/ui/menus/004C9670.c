#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
s32 func_004C94F8(s32);
void func_00501498(s32);
void gui_context_select(s32);
s32 gui_context_current(void);
void func_00505C90(s32);
s32 save_menu_mode = 0;
/* Opens the screen from func_004C94F8 for context `context`, restores the previous context and clears
   `save_menu_mode`. */
void func_004C9670(s32 context) {
    s32 previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_004C94F8(context));
    func_00505C90(func_004C94F8(context));
    gui_context_select(previous_context);
    save_menu_mode = 0;
}
