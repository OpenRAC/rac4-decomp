/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004983E8(s32);
s32 func_0049B208(s32);
s32 gui_context_current();

/* Goes back in the menu when menu input 6 returns 1 or 13. */
void func_004B9560(void) {
    s32 input;

    input = func_004983E8(6);
    if ((input == 1) || (input == 0xD)) {
        func_0049B208(gui_context_current());
    }
}
