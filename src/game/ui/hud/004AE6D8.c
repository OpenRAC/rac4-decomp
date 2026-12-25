/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049A6B0(s32, s32);
s32 func_004AF710();
s32 gui_context_current();

/* Releases the d-pad panel and clears overlay bit 8 of the current player. */
void func_004AE6D8(void) {
    func_004AF710();
    func_0049A6B0(gui_context_current(), 8);
}
