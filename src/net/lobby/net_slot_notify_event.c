/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct NetSlot {
    char pad0[0x18];
    s32 (*callback)(s32, s32, s32, s32 *, s32, s32, s32, void *);
    void *context;
} NetSlot;

typedef struct NetMessage {
    char pad0[0x34];
    s32 sequence_id;
    char pad38[8];
    s32 f40;
    s32 f44;
    s32 f48;
} NetMessage;

/* Stores three words in the request at +0x40 and hands it to the object's callback with the object's context pointer. */
s32 net_slot_notify_event(NetSlot *slot, NetMessage *message, s32 arg2, s32 arg3, s32 arg4) {
    message->f44 = arg3;
    message->f48 = arg4;
    message->f40 = arg2;
    return slot->callback(1, arg2, message->sequence_id, &message->f40, 0, 0, 0, slot->context);
}
