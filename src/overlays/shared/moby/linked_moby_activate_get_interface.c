/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern void *D_003A4870;

/* For selector 8, stores 36 and returns the address of a data table; otherwise 0. */
int linked_moby_activate_get_interface(int a1, int selector, u32 *size)
{
    if (selector != 8)
        return 0;
    *size = 36;
    return (unsigned int)&D_003A4870;
}
