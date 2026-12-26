/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct {
    char _p0[0x40];
    void (*set_heap)(Obj *, s32);
} Vt;
struct Obj {
    char _p0[8];
    Vt *methods;
};

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x8];
    u8 scheme;
    char _p9[0xF];
    s32 is_socket_open;
    s32 host_address;
    Obj *socket;
    s32 port;
    s32 buffered_size;
    s32 body_received;
    s32 content_length;
    u8 redirect_path[0x104];
    void *heap;
    char _p13C[0x55C];
    u8 response_buffer[0x8004];
    s32 status_code;
    s32 idle_frames;
};

extern void libc_memset(void *, s32, s32);
extern Obj *rtcomm_sock_create(void *);
extern void http_connection_set_heap(void *, s32);
extern s32 http_connection_get_heap(void *);

/* Resets the connection state and buffers, creates the handler object if needed and hands it the current size. */
void http_connection_reset(HttpConnection *arg0, s32 arg1) {
    Obj *obj;

    arg0->is_socket_open = 0;
    if (arg0->host_address != 0) {
        arg0->host_address = 0;
    }
    libc_memset(arg0->response_buffer, 0, 0x8000);
    libc_memset(arg0->redirect_path, 0, 0x101);
    arg0->port = 0;
    arg0->scheme = 0;
    arg0->buffered_size = 0;
    arg0->body_received = 0;
    arg0->status_code = 0;
    arg0->content_length = 0;
    arg0->idle_frames = 0;
    if (arg0->heap != 0 && arg0->socket == 0) {
        arg0->socket = rtcomm_sock_create(arg0->heap);
    }
    http_connection_set_heap(arg0, arg1);
    obj = arg0->socket;
    obj->methods->set_heap(obj, http_connection_get_heap(arg0));
}
