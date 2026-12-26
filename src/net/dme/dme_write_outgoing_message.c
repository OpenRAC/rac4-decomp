/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s8 unk0;
    u8 pad[3];
    void *connection;
    s32 target;
} OutgoingMessage;

s32 dme_send_server_message(s8, void *, s32, s32);
s32 dme_send_session_message(s8, void *, s32, s32);

/* Send callback for a queued message: sends it through the server or peer path according to the
   connection type. Returns 0 or the error. */
s32 dme_write_outgoing_message(s32 data, OutgoingMessage *request) {
    void *connection;
    s32 status;

    connection = request->connection;
    if (connection == 0 || *(s32 *)((char *)connection + 0x468) == 2) {
        status = dme_send_server_message(request->unk0, connection, request->target, data);
        if (status != 0) {
            return status;
        }
    } else {
        status = dme_send_session_message(request->unk0, connection, request->target, data);
        if (status != 0) {
            return status;
        }
    }
    return 0;
}
