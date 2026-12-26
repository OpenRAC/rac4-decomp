/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 class_2628_interface[];

/* Returns the address of a 20-byte block and stores its size, only for selector 0; otherwise
   returns 0. */
s32 class_2628_interface_data_get(s32 unused, s32 selector, u32 *size)
{
    if (selector)
        return 0;
    *size = 20;
    return (u32)class_2628_interface;
}
