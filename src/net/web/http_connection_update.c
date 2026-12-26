/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 http_connection_set_state(s32, s32);

/* Sets the state of a stream. */
static inline s32 set_state(s32 stream, s32 state) {
    return http_connection_set_state(stream, state);
}

/* Sets the stream to state 13. */
s32 http_connection_on_recv_enter(s32 connection) {
    return set_state(connection, 0xD);
}

typedef struct HttpResponseConnection HttpResponseConnection;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(HttpResponseConnection *);
    void (*f40)(HttpResponseConnection *);
    char _p44[0xC];
    void (*f50)(HttpResponseConnection *);
} HttpConnectionMethods;
struct HttpResponseConnection {
    HttpConnectionMethods *methods;
    char _p4[0x1C];
    void *socket;
    char _p24[0x51C];
    s32 request_timer;
    char _p544[0x8154];
    s32 headers_done;
    s32 status_code;
    s32 idle_frames;
};

extern void assert_fail(char *, s32);
extern char str_chttp_cpp[];
extern s32 web_get_error(void);
extern s32 http_connection_read_body(HttpResponseConnection *);
extern s32 http_connection_read_header(HttpResponseConnection *);
extern void web_set_error(s32 arg0);
extern void http_connection_resend_request(HttpResponseConnection *);
extern void timer_pause(void *a0);

/* Receives the response: handles the status code (following a 302 redirect), times out after
   3600 idle frames with error 2, and sets state 1 when finished. */
void http_connection_receive(HttpResponseConnection *connection) {
    s32 finished;

    if (connection->socket == 0) {
        assert_fail(str_chttp_cpp, 0x4CF);
    }
    if (web_get_error() != 0) {
        return;
    }
    if (connection->headers_done != 0) {
        finished = http_connection_read_body(connection);
    } else {
        finished = http_connection_read_header(connection);
    }
    if (finished != 0) {
        connection->methods->f3C(connection);
        if (connection->status_code != 200 && connection->status_code != 0x12E) {
            web_set_error(9);
        }
        connection->methods->f40(connection);
        if (connection->status_code == 0x12E) {
            finished = 0;
            http_connection_resend_request(connection);
        }
        timer_pause(&connection->request_timer);
    }
    if (connection->idle_frames > 0xE10) {
        web_set_error(2);
        return;
    }
    connection->idle_frames++;
    if (finished != 0) {
        connection->methods->f50(connection);
        http_connection_set_state(connection, 1);
    }
}

/* Sets the stream to state 12. */
s32 http_connection_on_send_update(s32 connection) {
    return set_state(connection, 0xC);
}

typedef struct Socket {
    u8 pad0[8];
    struct {
        u8 pad0[0x24];
        s32 (*f24)(struct Socket *, s32, s32);
        u8 pad28[0x14];
        s32 (*f3C)(struct Socket *);
    } *methods;
} Socket;

typedef struct HttpConnection {
    struct {
        u8 pad0[0x4C];
        s32 (*f4C)(struct HttpConnection *);
    } *methods;
    u8 pad4[0x14];
    s32 is_socket_open;
    s32 host_address;
    Socket *socket;
    s32 port;
} HttpConnection;

/* Opens the source of a stream and starts it, or sets the error that the step gave. The do while (0) keeps the last call
 * a call: written plainly it becomes a jump. */
void http_connection_connect(HttpConnection *connection) {
    if (connection->socket->methods->f24(connection->socket, connection->host_address, connection->port) == 0) {
        web_set_error(15);
        return;
    }
    connection->is_socket_open = 1;
    if (connection->socket->methods->f3C(connection->socket) == 0) {
        if (connection->methods->f4C(connection) == 0) {
            http_connection_set_state(connection, 10);
            return;
        }
        http_connection_set_state(connection, 7);
        return;
    } else {
        do {
            http_connection_set_state(connection, 6);
        } while (0);
    }
}

/* Sets the stream to state 2. */
s32 http_connection_on_idle_enter(s32 connection) {
    return set_state(connection, 2);
}

typedef struct LookupSocket LookupSocket;
typedef struct { char _p0[0xC]; s32 (*start_host_lookup)(LookupSocket *, void *, s32, s32 *); } LookupSocketMethods;
struct LookupSocket { char _p0[8]; LookupSocketMethods *vt; };

/* Starts the host lookup of a stream: state 5 when it completes at once, 4 when it is pending,
   and an error when it fails. */
void http_connection_start_resolve(u8 *connection) {
    s32 is_done = 0;
    LookupSocket *socket = *(LookupSocket **)(connection + 0x20);
    s32 r = socket->vt->start_host_lookup(socket, connection + 0x658, *(s32 *)(connection + 0x138), &is_done);
    *(s32 *)(connection + 0x1C) = r;
    if (r == 0) {
        web_set_error(0x12);
        return;
    }
    if (is_done != 0) {
        http_connection_set_state(connection, 5);
    } else {
        http_connection_set_state(connection, 4);
    }
}

extern s32 http_connection_get_state(void *arg0);
extern void http_connection_send_request(void *);
extern void http_connection_poll_connect(void *);
extern void http_connection_on_idle_update(void *);
extern void http_connection_poll_resolve(void *);

/* Runs one step of a connection according to its state. Returns 1 only in state 2. */
s32 http_connection_update(void **connection)
{
    s32 done;
    s32 state;

    done = 0;
    state = http_connection_get_state(connection);
    switch (state) {
    case 8:
        assert_fail(str_chttp_cpp, 0x662);
        break;
    case 4:
        http_connection_poll_resolve(connection);
        break;
    case 1:
        http_connection_on_idle_enter((s32)connection);
        break;
    case 2:
        done = 1;
        http_connection_on_idle_update(connection);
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
    case 10:
        http_connection_send_request(connection);
        break;
    case 11:
        http_connection_on_send_update((s32)connection);
        break;
    case 12:
        http_connection_on_recv_enter((s32)connection);
        break;
    case 13:
        http_connection_receive(connection);
        break;
    case 0:
        assert_fail(str_chttp_cpp, 0x65C);
        break;
    case 7:
        assert_fail(str_chttp_cpp, 0x65F);
        break;
    case 9:
        assert_fail(str_chttp_cpp, 0x665);
        break;
    case 0x7FFFFFFF:
        assert_fail(str_chttp_cpp, 0x668);
        break;
    default:
        assert_fail(str_chttp_cpp, 0x66B);
        break;
    }
    return done;
}
