/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct HttpResponseConnection HttpResponseConnection;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(HttpResponseConnection *);
    void (*f40)(HttpResponseConnection *);
    char _p44[0xC];
    void (*f50)(HttpResponseConnection *);
} Vt;
struct HttpResponseConnection {
    Vt *methods;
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
extern void http_connection_set_state(HttpResponseConnection *, s32);

/* Receives the response: handles the status code (following a 302 redirect), times out after
   3600 idle frames with error 2, and sets state 1 when finished. */
void http_connection_receive(HttpResponseConnection *connection) {
    s32 r;

    if (connection->socket == 0) {
        assert_fail(str_chttp_cpp, 0x4CF);
    }
    if (web_get_error() != 0) {
        return;
    }
    if (connection->headers_done != 0) {
        r = http_connection_read_body(connection);
    } else {
        r = http_connection_read_header(connection);
    }
    if (r != 0) {
        connection->methods->f3C(connection);
        if (connection->status_code != 200 && connection->status_code != 0x12E) {
            web_set_error(9);
        }
        connection->methods->f40(connection);
        if (connection->status_code == 0x12E) {
            r = 0;
            http_connection_resend_request(connection);
        }
        timer_pause(&connection->request_timer);
    }
    if (connection->idle_frames > 0xE10) {
        web_set_error(2);
        return;
    }
    connection->idle_frames++;
    if (r != 0) {
        connection->methods->f50(connection);
        http_connection_set_state(connection, 1);
    }
}
