/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_ring_append(void *arg0);
extern void dme_ring_consume(void *arg0, s32 arg1);
extern s32 dme_ring_normalize(void *arg0, s32 arg1);
extern s32 dme_ring_read_span(void *arg0, s32 *arg1);
extern s32 dme_ring_read_pointer(void *arg0, s32 *arg1);
extern s32 rt_socket_update();
extern s32 rt_socket_send(u8 *arg0, s32 arg1, s32 arg2, u32 *arg3);
extern void web_set_error(s32 arg0);
extern void assert_fail(char *, s32);
extern char str_rtcomm_sock_cpp[];

/* Advances a transfer on the connection: when data is pending, passes it to the handler and
   acknowledges it, storing the byte count in *arg3. Returns 1 when the step completes. */
s32 rtcomm_sock_send(u8 *connection, s32 arg1, s64 arg2, s64 *out_count) {
    s32 pending;
    s32 data;
    u32 handled;
    s32 temp_v0;
    u8 *socket;

    socket = connection + 0x10;
    if (dme_ring_append(socket) != 0) {
        *out_count = 0;
        web_set_error(0x21);
        return 0;
    }
    *out_count = arg2;
    if (dme_ring_read_span(socket, &pending) != 0) {
        return 0;
    }
    if (pending != 0) {
        data = 0;
        if (dme_ring_read_pointer(socket, &data) != 0) {
            return 1;
        }
        handled = 0;
        temp_v0 = rt_socket_send(*(u8 **)(connection + 0xC), data, pending, &handled);
        *out_count = handled;
        if (temp_v0 == 0) {
            dme_ring_consume(socket, (s32) *out_count);
            dme_ring_normalize(socket, 1);
            if (rt_socket_update() == 0) {
                return 1;
            }
            assert_fail(str_rtcomm_sock_cpp, 0x207);
            return 1;
        }
    } else {
        if (arg2 > 0) {
            assert_fail(str_rtcomm_sock_cpp, 0x20D);
        }
        return 1;
    }
    return 0;
}
