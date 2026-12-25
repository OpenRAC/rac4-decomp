/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_007758F8(u8 *);
s32 func_L00_00775FF0();

/* When the object is active, calls func_L00_00775FF0 and steps its command state machine. Always
   returns 1. */
s32 func_L00_007758B8(u8 *mail) {
    if (*mail != 0) {
        func_L00_00775FF0();
        func_L00_007758F8(mail);
    }
    return 1;
}
