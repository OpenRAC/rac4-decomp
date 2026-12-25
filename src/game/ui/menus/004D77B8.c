/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049B208(s32);
s32 gui_context_current();

/* Goes back to the previous menu page of the current player. */
void func_004D77B8(void) {
    func_0049B208(gui_context_current());
}
