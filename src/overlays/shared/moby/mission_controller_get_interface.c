/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 mission_controller_interface[];

/* For selector 16, stores 28 in `size` and returns the table at `mission_controller_interface`; otherwise returns 0. */
void *mission_controller_get_interface(s32 arg0, s32 selector, u32 *size)
{
    if (selector != 16)
        return 0;
    *size = 28;
    return mission_controller_interface;
}
