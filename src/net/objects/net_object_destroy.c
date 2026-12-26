/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 connection; u8 f4; s32 message_type; s32 targets; char _p10[0x24]; s32 max_clients; s32 payload_size; u16 *payload; } Req;
typedef struct { s32 w[12]; } Out;
extern s32 net_object_free(s32);
extern void *libc_memset(void *, s32, u32);
extern void dme_route_message(Req *, Out *, s32);
/* Frees the object locally and sends a removal message (type 10) with its id to everyone. */
s32 net_object_destroy(u32 id) {
    Req req;
    Out result;
    u16 removed_id[1];
    if (id >= ((NetTransferRecordTable *)net_object_context)->object_capacity) {
        return 0x17;
    }
    if (net_context.session == 0) {
        return 8;
    }
    net_object_free(id);
    removed_id[0] = id;
    libc_memset(&req, 0, sizeof(req));
    req.connection = (s32)net_context.session;
    req.f4 = 0x50;
    req.targets = -1;
    req.max_clients = 0x100;
    req.message_type = 10;
    req.payload_size = 2;
    req.payload = removed_id;
    dme_route_message(&req, &result, 0);
    return 0;
}
