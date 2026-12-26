/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct NetSlot {
    u8 pad0[0x4];
    s32 state;
} NetSlot;

s32 net_slot_is_open(void);
s32 net_slot_send_state(NetSlot *, s32, s32);

/* Sends operation 2 for an open slot and sets its state to 2. Returns 0, -21 or the send error. */
s32 net_slot_close(NetSlot *slot, s32 out_id)
{
    s32 r;

    if (net_slot_is_open() == 0) {
        return -0x15;
    }
    r = net_slot_send_state(slot, 2, out_id);
    if (r == 0) {
        slot->state = 2;
    }
    return r;
}
