/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 a; u32 b; } TargetAddress;
typedef struct { char _p0[0x14]; s32 (*get_local_index)(s32, u16 *); char _p18[0x2C]; s32 (*send_to_client)(s32, u16, u16, void *); s32 (*send_to_list)(s32, s32, u16, void *, u16, void *); } NetOps;
typedef struct { char _p0[0x4C]; s32 (*send_to_address)(s32, TargetAddress, u16, void *); char _p50[0x34]; u16 port; } Iface;
typedef struct { char _p0[0x14]; s32 driver_handle; } Ctx_2c;
extern s32 dme_peer_flags(s8 arg0, u16 *arg1);
extern s32 dme_recipient_mask_to_bytes(u8 *arg0, u32 *arg1, u32 arg2);
extern s32 dme_map_transport_error(s32);
extern TargetAddress dme_get_target_address(u8 *arg0);
extern Ctx_2c *dme_runtime[];
extern NetOps *net_transport_api[];
extern Iface *D_00167F40[];

/* Sends a message through the server connection: to the server, to a list of clients or to one
   client according to the target. Writes the status into the target record and returns it. */
s32 dme_send_server_message(s8 kind, u8 *connection, u8 *targets, void *data) {
    u8 buf[0x20];
    u16 wire_kind;
    u16 local_index;
    s32 var;
    s32 status;
    u32 v;
    NetOps **tbl;

    local_index = 0xFFFE;
    wire_kind = 0;
    var = dme_peer_flags(kind, &wire_kind);
    *(s32 *)targets = var;
    tbl = net_transport_api;
    if (var != 0) {
        return var;
    }
    status = tbl[0]->get_local_index(*(s32 *)(connection + 0x474), &local_index);
    v = *(u32 *)(targets + 4);
    if (v == 0xFFFF) {
        status = D_00167F40[0]->send_to_address(dme_runtime[0]->driver_handle, dme_get_target_address(connection), D_00167F40[0]->port, data);
    } else if (v == 0x100) {
        dme_recipient_mask_to_bytes(buf, (u32 *)(targets + 8), *(u32 *)(targets + 0x2C));
        status = tbl[0]->send_to_list(*(s32 *)(connection + 0x474), 0, *(u16 *)(targets + 0x2C), buf, wire_kind, data);
    } else if (v != local_index) {
        status = tbl[0]->send_to_client(*(s32 *)(connection + 0x474), *(u16 *)(targets + 4), wire_kind, data);
    }
    *(s32 *)targets = dme_map_transport_error(status);
    return status;
}
