/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns 1 for kind 3, and for kinds 4 to 6 when arg1 is at least 2; else 0. */
s32 net_slot_kind_handler_wants_event(u32 arg0, u32 arg1)
{
    switch (arg0) {
    case 4:
    case 5:
    case 6:
        if (arg1 < 2) {
            break;
        }
    case 3:
        return 1;
    }
    return 0;
}
