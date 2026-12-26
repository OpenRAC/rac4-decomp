/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 dnas_write_server_token(s32);
s32 dnas_write_session_header_bytes(s32);
s32 dnas_set_header_type(s32, s32, s32);

/* Writes a 0x28-byte message header at the destination and returns its size. */
s32 dnas_write_message_header(s32 op, s32 request_value, s32 out) {
    dnas_write_session_header_bytes(out);
    dnas_set_header_type(op, request_value, out);
    dnas_write_server_token(out + 4);
    return 0x28;
}
