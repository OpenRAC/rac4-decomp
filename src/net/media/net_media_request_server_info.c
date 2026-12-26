/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad[0x474];
    void *handle;
} Context;
typedef struct {
    Context *ctx;
    u8 type;
    s32 code;
    u8 data[44];
    s32 size;
    u32 ptr;
} Request;
typedef struct {
    u8 pad[20];
    s32 (*get)(void *, u16 *);
} Ops;
extern Ops *net_transport_api;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_get_connected_recipients(Context *, u8 *);
extern s32 dme_route_message(Request *, u8 *, s32);

/* Sends message 0x23 with a one-byte flag: 0 when the local member id equals `member_id`, 1 when the
   local id is unset. Returns 0 or the send error. */
s32 net_media_request_server_info(Context *conn, u16 member_id) {
    Request request;
    u8 buf[48];
    u16 local_id;
    u8 flag[1];
    s32 result;
    local_id = 0xfffe;
    libc_memset(&request, 0, sizeof(request));
    request.ctx = conn;
    request.type = 80;
    dme_get_connected_recipients(conn, request.data);
    request.ptr = (u32)flag;
    request.code = 35;
    request.size = 1;
    net_transport_api->get(conn->handle, &local_id);
    if (local_id != 0xfffe && local_id == member_id) {
        flag[0] = 0;
        result = dme_route_message(&request, buf, 0);
        if (result)
            return result;
    } else if (local_id == 0xfffe) {
        flag[0] = 1;
        result = dme_route_message(&request, buf, 0);
        if (result)
            return result;
    }
    return 0;
}
