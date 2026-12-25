#include "common.h"
#include "names/game.h"
extern void func_00497980(s32); extern s32 func_004CD740(s32); extern void func_00501498(s32); extern void gui_context_select(s32); extern s32 gui_context_current(void); extern void func_00505C90(s32);
typedef struct { u8 pad[0x27C]; s32 pending_tip; } Entry;
extern Entry D_30ECC0[];
/* Selects the player's GUI context, hands the screen from func_004CD740 to func_00501498 and
   func_00505C90, restores the context, calls func_00497980 and forgets the pending tip id. */
void func_004CD8B8(s32 arg0) {
    s32 saved = gui_context_current();
    gui_context_select(arg0);
    func_00501498(func_004CD740(arg0));
    func_00505C90(func_004CD740(arg0));
    gui_context_select(saved);
    func_00497980(0xB);
    D_30ECC0[arg0].pending_tip = -1;
}
