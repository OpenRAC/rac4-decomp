/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

extern u8 D_003AA3E8[];

/* When the second argument is zero, stores 40 through the last argument and returns the address
   of a table; otherwise returns 0. The 40 is probably the table's size or entry count. */
s32 func_L01_00497770(s32 arg0, s32 arg1, u32 *size_out) {
    if (arg1)
        return 0;
    *size_out = 40;
    return (u32)D_003AA3E8;
}
