/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004A2E48();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the shared popup screen in UI context 4. */
void func_004A4D48(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    func_00501498(func_004A2E48());
    func_00505C90(func_004A2E48());
    gui_context_select(previous);
}
