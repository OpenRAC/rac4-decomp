/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"


/* Waits until the serial port has room, then sends one character. */
s32 func_00128310(s32 ch) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = ch;
    return ch;
}
