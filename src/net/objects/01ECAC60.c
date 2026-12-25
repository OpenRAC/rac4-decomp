/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/resident_data.h"


/* Validate the index against the object's 0x10C limit, look the slot up and mark
   it; 0x17 and 9 are the refusal codes. */
s32 func_01ECAC60(u32 index)
{
    u8 *obj = net_object_context;
    NetGroupIndexContext *q;
    Ent *slot;

    if (index >= ((NetTransferRecordTable *)obj)->f10C) {
        return 0x17;
    }
    q = net_context.f138;
    if (q == 0) {
        return 9;
    }
    slot = func_01EC9A08(index);
    if (slot == 0) {
        return 9;
    }
    if (slot->f0C != q->f404) {
        return 9;
    }
    slot->f04 = 1;
    return 0;
}
