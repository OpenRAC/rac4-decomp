#include "common.h"
#include "names/core.h"
#include "names/game.h"

void usb_input_init(s32, s32, s32, void *);
void usb_input_thread_suspend(void);
extern s32 timer_get_milliseconds[];

// Initializes something and returns 1
s32 service_usb_input_start(void) {
    usb_input_init(1, 0, 0x3B, timer_get_milliseconds);
    usb_input_thread_suspend();
    return 1;
}
