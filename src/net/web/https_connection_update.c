/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 http_connection_get_state(void *arg0);
extern s32 http_connection_on_recv_enter(s32 a0);
extern void http_connection_receive(void *);
extern void http_connection_send_request(void *);
extern s32 http_connection_on_send_update(s32 a0);
extern void http_connection_connect(void *);
extern void http_connection_poll_connect(void *);
extern s32 http_connection_on_idle_enter(s32 a0);
extern void http_connection_on_idle_update(void);
extern void http_connection_start_resolve(void *);
extern void http_connection_poll_resolve(void *);
extern void assert_fail(char *, s32);
extern u8 str_http_secure_cpp[];

/* Runs one step of a secure connection according to its state. Returns 1 only in state 2. */
s32 https_connection_update(void **connection)
{
    s32 done;
    s32 state;

    done = 0;
    state = http_connection_get_state(connection);
    switch (state) {
    case 0:
        assert_fail((char *)str_http_secure_cpp, 0x278);
        break;
    case 0x7FFFFFFF:
        assert_fail((char *)str_http_secure_cpp, 0x27B);
        break;
    case 1:
        http_connection_on_idle_enter((s32)connection);
        break;
    case 2:
        done = 1;
        ((void (*)(void *))http_connection_on_idle_update)(connection);
        break;
    case 3:
        http_connection_start_resolve(connection);
        break;
    case 5:
        http_connection_connect(connection);
        break;
    case 6:
        http_connection_poll_connect(connection);
        break;
    case 0xA:
        http_connection_send_request(connection);
        break;
    case 0xB:
        http_connection_on_send_update((s32)connection);
        break;
    case 0xC:
        http_connection_on_recv_enter((s32)connection);
        break;
    case 0xD:
        http_connection_receive(connection);
        break;
    case 7:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x64))(connection);
        break;
    case 4:
        http_connection_poll_resolve(connection);
        break;
    case 8:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x68))(connection);
        break;
    case 9:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x6C))(connection);
        break;
    }
    return done;
}
