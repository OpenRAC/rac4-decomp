#include "common.h"
#include "names/game.h"

extern s32 D_002216E0;

s32 func_004AF740(s32);                             /* extern */
void func_00501498(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void func_00505C90(s32);                               /* extern */
extern s32 D_002216E0;

/* Marks a player's bit in D_002216E0 and opens that overlay's descriptor under the player's gui
   context. */
void func_004AF8D0(s32 player) {
    s32 previous_context;

    D_002216E0 = D_002216E0 | (1 << player);
    previous_context = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004AF740(player));
    func_00505C90(func_004AF740(player));
    gui_context_select(previous_context);
}
