/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_get_client(s32 *table, u32 index);
extern s32 net_client_send_info(void *, s32);

/* Once no other client is still pending, sends the local peer record to everyone, sets the ready
   flag and runs the ready callback. Returns 8 without a peer table, else 0 or the send error. */
s32 net_check_join_complete(void) {
    u8 *conn;
    s32 i;
    s32 event[2];
    s32 error;
    s32 callback;
    u8 *peer;

    i = 0;
    conn = (u8 *)net_context.session;
    if (conn == NULL) {
        return 0;
    }
    if (((NetTransferRecordTable *)net_object_context)->ready_sent == 0) {
        if (*(u8 **)(conn + 0x400) == NULL) {
            return 8;
        }
        if ((u32)(*(s32 *)(*(u8 **)(conn + 0x400) + 0xC) - 4) >= 2U) {
            return 0;
        }
        do {
            if (i != *(s32 *)(conn + 0x404)) {
                peer = (u8 *)dme_get_client((s32 *)conn, i);
                if (peer != NULL && *(s32 *)(peer + 0x20) == 1 && *(s32 *)(peer + 0xC) == 0) {
                    return 0;
                }
            }
            i += 1;
        } while (i < 0x100);
        error = net_client_send_info(conn, -1);
        if (error != 0) {
            return error;
        }
        callback = net_context.join_callback;
        ((NetTransferRecordTable *)net_object_context)->ready_sent = 1;
        if (callback != 0) {
            event[0] = 0;
            event[1] = net_context.join_callback_arg;
            ((void (*)(s32 *))callback)(event);
            net_context.join_callback = 0;
            net_context.join_callback_arg = 0;
        }
    }
    return 0;
}
