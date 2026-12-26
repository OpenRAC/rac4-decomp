/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 field_mask; u16 f4; s32 slot_index; char operation; } SlotStateRecord;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } Local_1ED9820;
typedef struct {
    u16 f0;
    u16 pad0[3];
    s32 pending_sequence;
    s32 slot_index;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void *schema;
} NetSlot;

extern s32 (*net_schema_id_ops[])();
extern s32 (*net_rpc_function_table[])();
extern s32 net_slot_state_serialize(s32, s32, SlotStateRecord *);
extern Local_1ED9820 net_make_message_address(s32, s32, s32, s32, s32, s32);

/* Builds a stack message for the object's channel and, on success, returns the new id through out. */
s32 net_slot_send_state(NetSlot *slot, s32 operation, s32 *out_id)
{
    SlotStateRecord rec;
    Local_1ED9820 local;
    s32 (*fn)();
    void *message;
    s32 error;

    local = net_make_message_address(0, 0, 4, 0x21, -1, 1 << slot->slot_index);
    fn = net_rpc_function_table[7];
    message = __builtin_alloca(fn(0x10));
    net_rpc_function_table[1](message, fn(0x10));

    rec.f4 = slot->f0;
    rec.operation = operation;
    rec.slot_index = slot->slot_index;
    rec.field_mask = net_schema_id_ops[0](slot->schema);

    if (rec.field_mask == 0)
        return -0x15;
    error = net_slot_state_serialize(1, (s32)message, &rec);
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
