/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s64 usb_input_timer_overflows[];
extern s32 usb_input_timer_handler_id[];
extern s32 add_intc_handler(s32 cause, s32 (*handler)(s32), s32 next);
extern s32 enable_intc_safe(s32 cause);
s32 usb_input_timer_interrupt(s32 cause);

/* Starts timer 0 from zero with its overflow interrupt on, and keeps the handler's number. */
void usb_input_timer_start(void) {
    usb_input_timer_handler_id[0] = add_intc_handler(9, usb_input_timer_interrupt, 0);
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0x282;
    enable_intc_safe(9);
}

/* The interrupt handler of timer 0: counts the overflow and clears its flag. */
s32 usb_input_timer_interrupt(s32 cause) {
    usb_input_timer_overflows[0]++;
    *(volatile u32 *)0x10000010 = *(volatile u32 *)0x10000010;
    CpuSync();
    CpuEnableInt();
    return 0;
}
