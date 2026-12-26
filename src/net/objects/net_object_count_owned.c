/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xA]; u8 state; char _pB[5]; u32 owner; } StatusEntry;
extern s32 net_object_get(u32 arg0);

/* Counts the objects in state 3 or 4 that the local client owns. Returns 8 without a local index
   and 0x17 without an output. */
s32 net_object_count_owned(u16 *count) {
    u32 i;
    NetGroupIndexContext *connection;
    StatusEntry *object;

    i = 0;
    if (count == 0) {
        return 0x17;
    }
    *count = 0;
    connection = net_context.session;
    if (connection == 0) {
        return 0;
    }
    if (connection->local_client == 0x100) {
        return 8;
    }
    while (i < ((NetTransferRecordTable *)net_object_context)->object_capacity) {
        object = (StatusEntry *) net_object_get(i);
        i += 1;
        if (object != 0 && (u8) (object->state + 0xFD) < 2) {
            if (connection->local_client == object->owner) {
                *count += 1;
            }
        }
    }
    return 0;
}
