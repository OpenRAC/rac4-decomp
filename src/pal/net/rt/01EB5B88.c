/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/resident_data.h"

extern s32 rt_network_started[];
extern s32 D_001B26C0[];
extern s32 func_01E9D378(void *);

/* Checks global state and returns a status. */
s32 func_01EB5B88__pal(void)
{
    if (!rt_network_started[0]) {
        return 5;
    }
    return func_01E9D378(D_001B26C0) ? 0xC350 : 0;
}
