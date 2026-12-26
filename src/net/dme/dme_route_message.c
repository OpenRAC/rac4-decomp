/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x468]; s32 connection_type; } DmeConnection;
typedef struct { s32 w[11]; } Sub_2c;
typedef struct { DmeConnection *obj; u8 kind; char _p5[3]; s32 message_id; Sub_2c sub; s32 size; s32 payload; } DmeSendRequest;
typedef struct { s32 status; Sub_2c sub; } DmeSendResult;
typedef struct { u8 kind; char _p1[3]; DmeConnection *obj; DmeSendResult *res; } DmeSendContext;
extern s32 dme_send_fragmented(s32, s32, s32, s32, void (*)(), DmeSendContext *);
extern void dme_write_outgoing_message();
extern s32 dme_map_transport_error(s32);
/* Queues a message of the given group with a callback that sends it, choosing the fragmented
   kind for payloads of 0x1FF bytes or more. Returns the status stored in the result record. */
s32 dme_route_message(DmeSendRequest *request, DmeSendResult *result, s32 group) {
    DmeSendContext cb;
    DmeConnection *connection = request->obj;
    s32 r;
    u8 k;
    s32 size;
    if (connection == 0) {
        return 0x17;
    }
    if (connection->connection_type == 4) {
        return 0xF;
    }
    result->sub = request->sub;
    size = request->size;
    if (size >= 0x1FF) {
        cb.kind = request->kind | 0x50;
    } else {
        cb.kind = request->kind;
    }
    cb.obj = connection;
    cb.res = result;
    r = dme_send_fragmented(group, request->message_id, request->payload, size, dme_write_outgoing_message, &cb);
    if (r != 0 && result->status == 0) {
        result->status = dme_map_transport_error(r);
    }
    return result->status;
}
