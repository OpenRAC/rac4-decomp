/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 scroll_glow_212c_interface[];

/* For callback kind 15, writes 16 through the size pointer and returns this class's table;
   returns 0 for any other kind. */
int scroll_glow_212c_get_interface(int a1, int kind, u32 *size) {
    if (kind != 15)
        return 0;
    *size = 16;
    return (u32)scroll_glow_212c_interface;
}
