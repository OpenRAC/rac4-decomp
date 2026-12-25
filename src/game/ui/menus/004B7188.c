/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0045C6E8();
s32 func_00497980(s32);
s32 func_00497EB8(s32, s32);
s32 gui_context_current();

/* Prompt callback: with a nonzero argument it sets the player's UI mode to 0 and calls
   func_0045C6E8, otherwise it plays UI sound 12. */
void func_004B7188(void *confirmed) {
    if (confirmed != NULL) {
        func_00497EB8(gui_context_current(), 0);
        func_0045C6E8();
        return;
    }
    func_00497980(0xC);
}
