/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 ui_form_handler_construct(s32);
s32 ui_form_handler_alloc(s32);
extern s32 ui_form_handler_instance[];

/* Returns the single form handler, creating it on first use. */
s32 ui_form_handler_get(void) {
    s32 handler;

    if (ui_form_handler_instance[0] == 0) {
        handler = ui_form_handler_alloc(0x214);
        ui_form_handler_construct(handler);
        ui_form_handler_instance[0] = handler;
    }
    return ui_form_handler_instance[0];
}
