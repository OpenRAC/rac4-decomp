/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004DBA98();
s32 func_004DC880();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the model viewer screen in menu context 0, plays a sound and sets up the model window. */
void func_004DBB20(void) {
    s32 previous_player;

    previous_player = gui_context_current();
    gui_context_select(0);
    func_00501498(func_004DBA98());
    func_00505C90(func_004DBA98());
    gui_context_select(previous_player);
    func_00497980(5);
    func_004DC880();
}
