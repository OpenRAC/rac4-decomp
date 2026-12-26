/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_stream_copy_bytes(s32, s32, void *, s32);
extern s32 dme_stream_copy_byte(s32, s32, void *);
s32 net_rpc_header_serialize_body(s32 arg0, u8 *arg1, u8 *arg2);
/* Serializes the length, the byte at +0x28 and the rest of the RPC header. Returns 0, -10 or
   -21. */
s32 net_rpc_header_serialize(s32 mode, u8 *stream, u8 *header) {
    if (stream == 0) {
        return -0x15;
    }
    if (header == 0) {
        return -0x15;
    }
    if (dme_stream_copy_bytes(mode, (s32)stream, header + 0x2C, 4) == 0) {
        return -0xA;
    }
    if (dme_stream_copy_byte(mode, (s32)stream, header + 0x28) == 0) {
        return -0xA;
    }
    return net_rpc_header_serialize_body(mode, stream, header);
}
