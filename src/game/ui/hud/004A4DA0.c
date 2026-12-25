/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004A2E48();
s32 func_005014B0(s32);
s32 gui_context_select(s32);
s32 gui_context_current();

/* Closes the shared popup screen in UI context 4. */
void func_004A4DA0(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    func_005014B0(func_004A2E48());
    gui_context_select(previous);
}
