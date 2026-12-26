/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct StreamCursor StreamCursor;
struct StreamCursor {
    u8 *start;
    u8 *end;
    u8 *position;
    s32 fC;
    s32 status;
};

typedef struct RpcMessage RpcMessage;
struct RpcMessage {
    StreamCursor stream;
    s32 f14;
    s32 f18;
    u8 *payload_start;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 packet_length;
};

typedef struct MessageAddress MessageAddress;
struct MessageAddress {
    s32 f0;
    s32 f4;
    s32 message_class;
    s32 message_type;
};

extern s32 net_rpc_header_serialize(s32 ctx, u8 *buf, u8 *o);
extern s32 dme_stream_copy_bytes(s32 mode, StreamCursor *c, u8 *buf, u32 n);
extern void *libc_memmove(u8 *dst, u8 *src, s32 n);
extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes the 20-byte header of rpc with `net_rpc_header_serialize`, writes the total length at +0x2C, places the header before any pending data and sends it with `net_send_message`. */
s32 net_rpc_packet_send(RpcMessage *rpc, MessageAddress *dest) {
    StreamCursor header_stream;
    s32 header_len;
    s32 data_len;
    u8 *p;
    s32 ret;

    if (rpc == NULL) {
        return -0x15;
    }
    if (dest == NULL) {
        return -0x15;
    }
    header_stream = rpc->stream;
    header_stream.position = header_stream.start;
    ret = net_rpc_header_serialize(1, (u8 *)&header_stream, (u8 *)rpc);
    if (ret != 0) {
        return ret;
    }
    data_len = rpc->stream.position - rpc->payload_start;
    header_len = header_stream.position - header_stream.start;
    header_stream.position = header_stream.start;
    rpc->packet_length = data_len + header_len + (rpc->stream.fC > 0);
    if (dme_stream_copy_bytes(1, &header_stream, (u8 *)&rpc->packet_length, 4) == 0) {
        return -0xA;
    }
    if (data_len != 0) {
        p = rpc->payload_start - header_len;
        libc_memmove(p, header_stream.start, header_len);
    } else {
        p = rpc->stream.start;
    }
    if (net_send_message(dest->message_class, dest->message_type, rpc->packet_length, (s32)p) != 0) {
        return -5;
    }
    return 0;
}
