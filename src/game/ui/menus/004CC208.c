/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_context_current();

/* Calls `gui_context_current` and ignores the result. */
void func_004CC208(void) {
    gui_context_current();
}
