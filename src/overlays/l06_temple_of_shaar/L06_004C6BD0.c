/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_06.h"

extern void *selector8_interface_l06;

/* For selector 8, stores 36 in out and returns the address of the level's table; otherwise
   returns 0. */
int func_L06_004C6BD0(int unused, int selector, u32 *out)
{
    if (selector != 8)
        return 0;
    *out = 36;
    return (unsigned int)&selector8_interface_l06;
}
