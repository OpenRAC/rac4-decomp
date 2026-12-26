/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 callback; char _p4[0x2C]; } NetSlotCallbackView;
extern NetSlotCallbackView net_slot_dispatch_entries[];
/* Returns the index of the next slot at or after i that is in use and selected by mask, or 32. */
s32 net_slot_find_next(u32 mask, s32 start) {
    for (; start < 32; start++) {
        if (net_slot_dispatch_entries[start].callback != 0 && (mask & (1 << start))) {
            return start;
        }
    }
    return 32;
}
