/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"


/* Validate the index against the object's 0x10C limit, look the slot up and mark
   it; 0x17 and 9 are the refusal codes. */
s32 net_stream_close(u32 index)
{
    u8 *obj = net_object_context;
    NetGroupIndexContext *q;
    NetStreamRecord *slot;

    if (index >= ((NetTransferRecordTable *)obj)->stream_capacity) {
        return 0x17;
    }
    q = net_context.session;
    if (q == 0) {
        return 9;
    }
    slot = net_stream_record_get(index);
    if (slot == 0) {
        return 9;
    }
    if (slot->owner_client != q->local_client) {
        return 9;
    }
    slot->close_pending = 1;
    return 0;
}
