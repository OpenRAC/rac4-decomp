/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x400]; char *f400; s32 f404; char _p408[0x58]; s32 max_clients; char _p464[0x14]; s32 f478; s32 f47C; s32 f480; s32 f484; } Obj_488;
typedef struct { s32 connection; u8 f4; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 payload_length; s8 *payload; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern void *libc_memset(void *, s32, s32);
extern void dme_send_peer_description(void *, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern void func_01EA3B10(void *, s32);
extern s32 dme_connection_at(u32 index);
extern s32 dme_client_byte(s32 arg0);
extern void net_client_records_free_all(void *arg0);
extern s32 net_object_list_reset(void);
extern s32 net_object_free_all(void);
extern s32 net_set_host_index(void *arg0, s32 arg1);
extern s32 net_free_transfer_records(void);

/* Leaves the session: tells the other clients, frees records, objects and peers, and clears the
   context. Returns 0, 0x17 for a bad argument or 0x10 when not started. */
s32 net_stop(Obj_488 *conn) {
    Req_40 request;
    Res_30 response;
    s8 local_client;
    s32 i;
    s32 v;

    if (conn == 0) {
        return 0x17;
    }
    if (net_context.session == 0) {
        return 0x10;
    }
    func_01EA3B10(conn, 0);
    local_client = dme_client_byte(conn->f404);
    libc_memset(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.fC = -1;
    request.f34 = conn->max_clients;
    request.f8 = 0x12;
    request.payload_length = 1;
    request.payload = &local_client;
    request.connection = (s32)conn;
    dme_route_message(&request, &response, 0);
    net_free_transfer_records();
    net_object_free_all();
    net_client_records_free_all(conn);
    net_context.session = 0;
    ((NetTransferRecordTable *)net_object_context)->ranges_assigned = 0;
    ((NetTransferRecordTable *)net_object_context)->ready_sent = 0;
    if (conn->f400 == 0) {
        return 0x17;
    }
    ((s32 *)conn->f400)[4] = 0;
    ((s32 *)conn->f400)[3] = 2;
    ((s32 *)conn->f400)[5] = 0;
    dme_send_peer_description(conn, -1);
    i = 0;
    do {
        v = dme_connection_at(i);
        i++;
        if (v != 0) {
            net_set_host_index((void *)v, 0x100);
            conn->f478 = 0;
            conn->f47C = 0;
            conn->f480 = 0;
            conn->f484 = 0;
        }
    } while (i < 4);
    net_object_list_reset();
    net_context.join_callback_arg = 0;
    net_context.f120 = 0;
    ((NetTransferRecordTable *)net_object_context)->f154 = 0;
    net_context.join_callback = 0;
    ((NetTransferRecordTable *)net_object_context)->client_change_arg = 0;
    ((NetTransferRecordTable *)net_object_context)->f150 = 0;
    ((NetTransferRecordTable *)net_object_context)->client_change_callback = 0;
    return 0;
}
