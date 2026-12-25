/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_free_slot(s32 *);

/* Looks up the record for the byte at message; for a type-2 record it runs the hook from its table and either flags the record active or resets it. */
s32 func_01ECED98(NetGroupIndexContext *conn, s32 arg1, s32 arg2, u8 *message) {
    s32 host_index;
    Ent *record;
    u8 **pd;
    void (**hook_table)(s32, u8);
    void (*hook)(s32, u8);

    host_index = 0x100;
    if (conn == NULL) {
        return -1;
    }
    record = func_01EC9A28(*message);
    if (record == NULL) {
        return 1;
    }
    if (record->f0 == 2) {
        pd = &net_object_context;
        hook_table = *(void (***)(s32, u8))(*pd + 0x174);
        hook = hook_table[record->f03];
        if (hook != NULL) {
            hook(arg2, *message);
        }
        func_01EC9B08(&host_index, conn);
        if (conn->f404 == host_index && record->f05 != 0 && (*(s32 **)(*pd + 0x178))[record->f03] != 0) {
            record->f04 = 1;
        } else {
            record->f0 = 1;
            if (record->f02 != 0) {
                dme_free_slot(&record->f10);
                func_01EA6D00(&record->queue);
                record->f10 = 0;
                record->f14 = 0;
            }
        }
    }
    return 1;
}
