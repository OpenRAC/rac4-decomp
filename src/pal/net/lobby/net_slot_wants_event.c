/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
/* Returns whether event code a applies to a slot in mode `mode`: always for 3 and 6, for 4 and 5 only
   when the mode is above 1, never otherwise. */
s32 net_slot_wants_event(u32 event, u32 mode)
{
    switch (event) {
    case 4:
    case 5:
        if (mode <= 1) goto failed;
    case 3:
    case 6:
        return 1;
    default:
failed:
        return 0;
    }
}
