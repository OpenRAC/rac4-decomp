/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_update(void);
extern s32 rt_socket_receive(void *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern void web_set_error(s32 a0);
extern s32 http_reply_has_end_marker(void *, s32, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_rtcomm_sock_cpp[];

/* Fetches a chunk of the reply, storing its size in *arg3 and setting *out_done when the reply is
   complete. Returns 0 on an error, after asking for module 0x15. */
s32 rtcomm_sock_receive(u8 *connection, s32 arg1, s32 arg2, s32 *out_size, s32 *out_done) {
    s32 size;
    s32 status;

    *out_done = 0;
    if (rt_socket_update() != 0) {
        assert_fail(str_rtcomm_sock_cpp, 0x225);
    }
    status = rt_socket_receive(*(void **)(connection + 0xC), arg1, arg2, &size);
    *out_size = size;
    if (status == 0xC356) {
        *out_done = 1;
    } else if (http_reply_has_end_marker(connection, arg1, size) != 0) {
        *out_done = 1;
    } else if (status != 0) {
        web_set_error(0x15);
        return 0;
    }
    return 1;
}
