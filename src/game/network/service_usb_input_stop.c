#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 usb_input_unload_module();                                /* extern */
void usb_input_thread_resume();                                  /* extern */

/* Calls `usb_input_thread_resume`, then returns 1 if `usb_input_unload_module` returns 0. */
s32 service_usb_input_stop(void) {
    usb_input_thread_resume();
    return usb_input_unload_module() == 0;
}
