/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049A760(s32);
s32 func_0049C290(s32, s32);
s32 func_0049D280(s32, s32);
s32 gui_context_current();

/* Enter handler of the screen: empties the current context's boxes and windows and calls
   func_0049A760. */
void func_0049A320(s32 a0) {
    s32 context;

    context = gui_context_current();
    func_0049C290(context, 0);
    func_0049D280(context, 0);
    func_0049A760(context);
}
