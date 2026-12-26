/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 field_mask; s32 slot_index; s32 f8; s32 fC; u16 f10; char event_mask; } SlotOpenRecord;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } Type1;
typedef struct {
    u16 f0;
    u16 pad0[3];
    s32 pending_sequence;
    s32 slot_index;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 schema;
    s32 event_mask;
} NetSlot;

extern s32 (*net_schema_id_ops[])();
extern s32 (*net_rpc_function_table[])();
extern s32 net_slot_open_serialize(s32, s32, SlotOpenRecord *);
extern Type1 net_make_message_address(s32, s32, s32, s32, s32, s32);

/* Builds a class 4, type 0x20 message describing the slot and sends it to the peer of the slot's
   index; writes the message's sequence id to the slot and to out_id. Returns 0 or an error. */
s32 net_slot_send_open(NetSlot *slot, s32 *out_id)
{
    SlotOpenRecord rec;
    Type1 local;
    s32 (*fn)();
    void *message;
    s32 error;
    s32 nib;

    local = net_make_message_address(0, 0, 4, 0x20, -1, 1 << slot->slot_index);
    fn = net_rpc_function_table[7];
    message = __builtin_alloca(fn(0x14));
    net_rpc_function_table[1](message, fn(0x14));

    rec.f10 = slot->f0;
    nib = slot->event_mask;
    rec.event_mask = nib & 0xF;
    rec.fC = slot->f14;
    rec.field_mask = net_schema_id_ops[0](slot->schema);
    rec.f8 = slot->f10;
    rec.slot_index = slot->slot_index;

    if (rec.field_mask == 0)
        return -0x15;
    error = net_slot_open_serialize(1, (s32)message, &rec);
    if (error != 0)
        return error;
    error = net_rpc_function_table[3](message, &local);
    if (error != 0)
        return error;
    if (out_id != 0) {
        *out_id = *(s32 *)((char *)message + 0x34);
        slot->pending_sequence = *(s32 *)((char *)message + 0x34);
    }
    return 0;
}
