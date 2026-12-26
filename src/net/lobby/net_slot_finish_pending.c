/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct NetMessage NetMessage;
typedef struct NetSlot NetSlot;
struct NetMessage {
    char _p0[0x34];
    s32 sequence_id;
};
struct NetSlot {
    char _p0[0x4];
    s32 pending_operation;
    s32 pending_sequence;
};

s32 net_slot_clear(void *);

/* When the message's sequence id matches the slot's pending one, finishes the pending operation
   (calling `net_slot_clear` for state 2) and clears both words. */
void net_slot_finish_pending(NetMessage *message, NetSlot *slot) {
    s32 temp_v1;

    temp_v1 = message->sequence_id;
    if ((temp_v1 != 0) && (temp_v1 == slot->pending_sequence)) {
        if (slot->pending_operation == 2) {
            net_slot_clear(slot);
        }
        slot->pending_sequence = 0;
        slot->pending_operation = 0;
    }
}
