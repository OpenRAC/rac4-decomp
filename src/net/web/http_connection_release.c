/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Handle Handle;
typedef struct {
    char _p0[0x1C];
    void (*on_close)(Handle *, s32, s32);
} HandleVt;
struct Handle {
    HandleVt *methods;
};

typedef struct Conn Conn;
typedef struct {
    char _p0[0x8];
    void (*destroy)(Conn *, s32);
} ConnVt;
struct Conn {
    char _p0[0x8];
    ConnVt *methods;
};

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x1C];
    s32 host_address;
    Conn *socket;
    char _p24[0x8A98];
    Handle *listener;
    s32 listener_context;
};

extern void http_connection_close_socket(void *);
extern s32 http_connection_get_heap(void *);
extern void http_connection_reset(void *, s32);

/* Releases the handle at +0x8ABC and the connection at +0x20, clears +0x1C, and unless arg1 is set resets the state via `http_connection_reset`. */
void http_connection_release(HttpConnection *arg0, s32 arg1) {
    if (arg0->listener != 0) {
        arg0->listener->methods->on_close(arg0->listener, arg0->listener_context, 0);
        arg0->listener = 0;
        arg0->listener_context = 0;
    }
    http_connection_close_socket(arg0);
    if (arg0->socket != 0) {
        arg0->socket->methods->destroy(arg0->socket, 3);
        arg0->socket = 0;
    }
    if (arg0->host_address != 0) {
        arg0->host_address = 0;
    }
    if (arg1 == 0) {
        http_connection_reset(arg0, http_connection_get_heap(arg0));
    }
}
