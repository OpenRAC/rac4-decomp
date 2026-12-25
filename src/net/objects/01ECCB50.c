/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x400]; char *f400; s32 f404; char _p408[0x58]; s32 f460; char _p464[0x14]; s32 f478; s32 f47C; s32 f480; s32 f484; } Obj_488;
typedef struct { s32 f0; u8 f4; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s8 *f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern void *libc_memset(void *, s32, s32);
extern void func_01EA0368(void *, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern void func_01EA3B10(void *, s32);
extern s32 dme_connection_at(u32 index);
extern s32 dme_client_byte(s32 arg0);
extern void func_01EC8FF0(void *arg0);
extern s32 func_01EC97B8(void);
extern s32 func_01ECA098(void);
extern s32 func_01ECC958(void *arg0, s32 arg1);
extern s32 net_free_transfer_records(void);

/* Leaves the session: tells the other clients, frees records, objects and peers, and clears the
   context. Returns 0, 0x17 for a bad argument or 0x10 when not started. */
s32 func_01ECCB50(Obj_488 *conn) {
    Req_40 request;
    Res_30 response;
    s8 local_client;
    s32 i;
    s32 v;

    if (conn == 0) {
        return 0x17;
    }
    if (net_context.f138 == 0) {
        return 0x10;
    }
    func_01EA3B10(conn, 0);
    local_client = dme_client_byte(conn->f404);
    libc_memset(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.fC = -1;
    request.f34 = conn->f460;
    request.f8 = 0x12;
    request.f38 = 1;
    request.f3C = &local_client;
    request.f0 = (s32)conn;
    dme_route_message(&request, &response, 0);
    net_free_transfer_records();
    func_01ECA098();
    func_01EC8FF0(conn);
    net_context.f138 = 0;
    ((NetTransferRecordTable *)net_object_context)->f124 = 0;
    ((NetTransferRecordTable *)net_object_context)->f128 = 0;
    if (conn->f400 == 0) {
        return 0x17;
    }
    ((s32 *)conn->f400)[4] = 0;
    ((s32 *)conn->f400)[3] = 2;
    ((s32 *)conn->f400)[5] = 0;
    func_01EA0368(conn, -1);
    i = 0;
    do {
        v = dme_connection_at(i);
        i++;
        if (v != 0) {
            func_01ECC958((void *)v, 0x100);
            conn->f478 = 0;
            conn->f47C = 0;
            conn->f480 = 0;
            conn->f484 = 0;
        }
    } while (i < 4);
    func_01EC97B8();
    net_context.f144 = 0;
    net_context.f120 = 0;
    ((NetTransferRecordTable *)net_object_context)->f154 = 0;
    net_context.f140 = 0;
    ((NetTransferRecordTable *)net_object_context)->f14C = 0;
    ((NetTransferRecordTable *)net_object_context)->f150 = 0;
    ((NetTransferRecordTable *)net_object_context)->f148 = 0;
    return 0;
}
