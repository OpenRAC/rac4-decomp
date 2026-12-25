/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00499F38(s32);
s32 func_005014B0(s32);
s32 gui_context_current();
s32 func_00505C08(s32);

/* Exit handler of the screen: activates the context's screen from func_00499F38 and stops this
   one. */
void func_0049A368(s32 screen) {
    func_00505C08(func_00499F38(gui_context_current()));
    func_005014B0(screen);
}
