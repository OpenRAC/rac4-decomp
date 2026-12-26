/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x18]; s32 callback; char _p1c[0x14]; } NetSlot;
extern NetSlot net_slot_table[];
/* Returns the index of the first of the 32 slots that has no callback, or 32. */
s32 net_slot_find_free(void) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (net_slot_table[i].callback == 0) {
            return i;
        }
    }
    return 32;
}
