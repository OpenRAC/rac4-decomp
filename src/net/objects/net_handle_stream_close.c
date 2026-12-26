/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_free_slot(s32 *);

/* Looks up the record for the byte at message; for a type-2 record it runs the hook from its table and either flags the record active or resets it. */
s32 net_handle_stream_close(NetGroupIndexContext *conn, s32 arg1, s32 arg2, u8 *message) {
    s32 host_index;
    NetStreamRecord *record;
    u8 **pd;
    void (**hook_table)(s32, u8);
    void (*hook)(s32, u8);

    host_index = 0x100;
    if (conn == NULL) {
        return -1;
    }
    record = net_stream_table_get(*message);
    if (record == NULL) {
        return 1;
    }
    if (record->f0 == 2) {
        pd = &net_object_context;
        hook_table = *(void (***)(s32, u8))(*pd + 0x174);
        hook = hook_table[record->stream_type];
        if (hook != NULL) {
            hook(arg2, *message);
        }
        net_get_host_index(&host_index, conn);
        if (conn->local_client == host_index && record->has_no_target != 0 && (*(s32 **)(*pd + 0x178))[record->stream_type] != 0) {
            record->close_pending = 1;
        } else {
            record->f0 = 1;
            if (record->is_buffered != 0) {
                dme_free_slot(&record->f10);
                dme_ring_destroy(&record->queue);
                record->f10 = 0;
                record->data_end = 0;
            }
        }
    }
    return 1;
}
