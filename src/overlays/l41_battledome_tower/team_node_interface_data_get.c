/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 team_node_interface[];

/* When selector is 0, stores 24 in size and returns the address of a data block; otherwise
   returns 0. */
s32 team_node_interface_data_get(s32 unused, s32 selector, u32 *size)
{
    if (selector)
        return 0;
    *size = 24;
    return (u32)team_node_interface;
}
