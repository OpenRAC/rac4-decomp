/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 usb_input_state[];
extern s32 suspend_thread(s32);

/* If the slot at +0x30 is set and `suspend_thread` echoes it, set the flag at +0x3C and return 0; otherwise return 0x80000000. */
s32 usb_input_thread_suspend(void) {
    if (usb_input_state[12] == 0) {
        return 0x80000000;
    }
    if (suspend_thread(usb_input_state[12]) == usb_input_state[12]) {
        usb_input_state[15] = 1;
        return 0;
    }
    return 0x80000000;
}
