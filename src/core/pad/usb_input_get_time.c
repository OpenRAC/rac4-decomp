#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s64 usb_input_timer_overflows_view[];
#define D_0016FBF8 (D_0016FBF8_[0])
extern s64 func_0012FEB0(s64 arg0, s64 arg1);

// Passes the 64-bit global shifted up 16 bits, OR'd with the low halfword of the hardware register at 0x10000000, and 0x240 to func_0012FEB0.
void usb_input_get_time(void) {
    func_0012FEB0((usb_input_timer_overflows << 16) | (*(volatile int *)0x10000000 & 0xFFFF), 0x240);
}
