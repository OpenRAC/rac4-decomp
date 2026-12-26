/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 state; char _p4[0x14]; s32 callback; } NetSlot;
extern u8 net_slot_table[];
/* Returns whether the slot is in use and its kind is below 2. The range test can never reject a
   pointer, as it needs both bounds to fail. */
s32 net_slot_is_open(NetSlot *slot) {
    if (slot == NULL) {
        return 0;
    }
    if ((u8 *)slot < net_slot_table && (u8 *)slot > net_slot_table + 0x600) {
        return 0;
    }
    if (slot->callback == 0) {
        return 0;
    }
    return slot->state < 2U;
}
