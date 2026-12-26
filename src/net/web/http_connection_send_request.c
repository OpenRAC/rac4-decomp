/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 http_request_write_text(void *, void *, void *, s32, s32, void *);
extern s32 http_connection_set_state(s32, s32);
extern void web_set_error(s32);
extern void assert_fail(const char *, s32);
extern u8 str_chttp_cpp[];

/* Builds the request text, sends it over the connection's socket and moves to state 11; sets
   error 15 if the send fails. */
void http_connection_send_request(void *connection) {
    s32 sp0[4];
    u8 request[0x1C00];
    s32 sp1C10;
    s32 sp1C14;
    s32 length;
    void *temp_a0;

    length = http_request_write_text(connection, (u8 *)connection + 0x550, request, *(s32 *)((u8 *)connection + 0x654), 0x1C00, (u8 *)connection + 0x86A4);
    if (libc_strlen(request) >= 0x1C00U) {
        assert_fail(str_chttp_cpp, 0x51B);
    }
    (*(void (**)(void *))((u8 *)*(void **)connection + 0x44))(connection);
    (*(void (**)(void *))((u8 *)*(void **)connection + 0x48))(connection);
    (*(void (**)(void *, u8 *, s32, s32 *, s32 *))((u8 *)*(void **)connection + 0x34))(connection, request, length, &sp1C10, &sp1C14);
    temp_a0 = *(void **)((u8 *)connection + 0x20);
    if ((*(s32 (**)(void *, s32, s32, s32 *))((u8 *)*(void **)((u8 *)temp_a0 + 8) + 0x2C))(temp_a0, sp1C10, sp1C14, sp0) == 0) {
        web_set_error(0xF);
    }
    http_connection_set_state((s32)connection, 0xB);
}
