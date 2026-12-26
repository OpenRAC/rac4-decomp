/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 destructible_turret_interface[];

/* Returns the opaque table and its size for selector zero. */
void *destructible_turret_get_interface(s32 arg0, s32 selector, u32 *count_out)
{
    if (selector)
        return 0;
    *count_out = 72;
    return destructible_turret_interface;
}
