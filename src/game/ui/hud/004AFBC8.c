#include "common.h"
#include "names/game.h"

extern s32 D_00221708;

s32 func_004AFA38(s32);                             /* extern */
void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
extern s32 D_00221708;

/* Marks a player's bit in D_00221708 and opens that overlay's descriptor under the player's gui
   context. */
void func_004AFBC8(s32 player) {
    s32 previous_context;

    D_00221708 = D_00221708 | (1 << player);
    previous_context = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(func_004AFA38(player));
    gui_queue_screen(func_004AFA38(player));
    gui_context_select(previous_context);
}
