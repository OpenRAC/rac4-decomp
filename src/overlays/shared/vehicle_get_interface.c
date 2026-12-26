/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern void *vehicle_kind_6_interface_l05;

/* For selector 6, stores the size 208 and returns the address of `vehicle_kind_6_interface_l05`; otherwise returns
   0. */
int vehicle_get_interface(int a1, int selector, u32 *size)
{
    if (selector != 6)
        return 0;
    *size = 208;
    return (unsigned int)&vehicle_kind_6_interface_l05;
}
