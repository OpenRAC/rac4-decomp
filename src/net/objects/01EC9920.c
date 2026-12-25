/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xA]; u8 fA; char _pB[5]; u32 f10; } StatusEntry;
extern s32 func_01EC98E8(u32 arg0);

/* Counts the objects in state 3 or 4 that the local client owns. Returns 8 without a local index
   and 0x17 without an output. */
s32 func_01EC9920(u16 *count) {
    u32 i;
    NetGroupIndexContext *connection;
    StatusEntry *object;

    i = 0;
    if (count == 0) {
        return 0x17;
    }
    *count = 0;
    connection = net_context.f138;
    if (connection == 0) {
        return 0;
    }
    if (connection->f404 == 0x100) {
        return 8;
    }
    while (i < ((NetTransferRecordTable *)net_object_context)->f100) {
        object = (StatusEntry *) func_01EC98E8(i);
        i += 1;
        if (object != 0 && (u8) (object->fA + 0xFD) < 2) {
            if (connection->f404 == object->f10) {
                *count += 1;
            }
        }
    }
    return 0;
}
