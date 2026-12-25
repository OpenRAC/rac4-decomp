/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 func_01F0A2FC(s32);
s32 func_01F0A63C(s32);
extern s32 ui_form_handler_instance[];

/* Returns the single form handler, creating it on first use. */
s32 func_01F0A5F0(void) {
    s32 handler;

    if (ui_form_handler_instance[0] == 0) {
        handler = func_01F0A63C(0x214);
        func_01F0A2FC(handler);
        ui_form_handler_instance[0] = handler;
    }
    return ui_form_handler_instance[0];
}
