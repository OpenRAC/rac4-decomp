/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct Conn Conn;
typedef struct Req Req;

typedef struct {
    s32 buffer;
    s32 capacity;
    s32 f8;
} Reply;

typedef struct {
    u8 pad0[0xC];
    void (*on_headers)(Conn *, s32, s32, s32, s32);
    void (*on_redirect)(Conn *, s32, char *);
    u8 pad14[4];
    s32 (*get_receive_buffer)(Conn *, s32, Reply *);
} ConnVt;

struct Conn {
    ConnVt *vt;
};

typedef struct { char _p0[0x34]; void (*close)(Sub *, s32); } SubVt;
struct Sub { char _p0[8]; SubVt *vt; };
typedef struct { char _p0[0xC]; void (*start_request)(Obj *, Req *, Conn *, s32); } ObjVt;

struct Obj {
    ObjVt *vt;
    char _p4[4];
    char scheme[0x10];
    s32 is_socket_open;
    s32 host_address;
    Sub *socket;
    char *port;
    s32 buffered_size;
    s32 body_received;
    s32 content_length;
    char redirect_path[0x108];
    char form_fields[0x404];
    char request_timer[0x118];
    char host[0x40];
    char response_buffer[0x8000];
    s32 headers_done;
    s32 status_code;
    s32 idle_frames;
    char _p86A4[8];
    char redirect_fields[0x408];
    s32 redirect_has_fields;
    char _p8AB8[4];
    Conn *listener;
    s32 listener_context;
};

struct Req {
    char *scheme;
    char *host;
    char *port;
    char *path;
    char *form_fields;
    s32 f14;
    char *method_name;
    s32 f1C;
};

extern char http_connection_vtable[];
extern char str_chttp_cpp[];
extern char http_header_terminator[];
extern char http_url_format[];
extern char str_post_2[];
extern char str_get_2[];

extern void *libc_memcpy(void *, const void *, s32);
extern void *libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern char *libc_strstr(char *, char *);
extern void http_connection_free(Obj *);
extern void http_connection_on_data(Obj *, s32, s32, s32);
extern s32 func_01EF072C(s32);
extern void timer_delete(void *, s32);
extern void string_pair_list_destroy(void *, s32);
extern void http_connection_base_destruct(Obj *, s32);
extern void urischeme_unregister(Obj *);

/* Release the request buffers and optionally free the object. */
void http_connection_destroy(Obj *o, s32 flags) {
    o->vt = (ObjVt *)http_connection_vtable;
    if (o->socket != 0) {
        assert_fail(str_chttp_cpp, 0x58);
    }
    if (o->listener != 0) {
        assert_fail(str_chttp_cpp, 0x59);
    }
    urischeme_unregister(o);
    string_pair_list_destroy(o->redirect_fields, 2);
    timer_delete(o->request_timer, 2);
    string_pair_list_destroy(o->form_fields, 2);
    http_connection_base_destruct(o, 0);
    if (flags & 1) {
        http_connection_free(o);
    }
}

/* Copy the response body into the connection reply and clear the consumed bytes. */
void http_connection_deliver_body(Obj *o, s32 arg1) {
    Reply reply;
    char *body;
    s32 len;
    s32 ok;

    if (o->socket == 0) {
        assert_fail(str_chttp_cpp, 0x2CC);
    }
    if (o->listener == 0) {
        assert_fail(str_chttp_cpp, 0x2D0);
        return;
    }
    o->listener->vt->on_headers(o->listener, o->listener_context, arg1, o->status_code, o->content_length);
    if (o->status_code == 0x12E) {
        return;
    }
    body = libc_strstr(o->response_buffer, http_header_terminator);
    if (body == 0) {
        assert_fail(str_chttp_cpp, 0x2DA);
    }
    body += 4;
    len = o->buffered_size - (body - o->response_buffer);
    o->headers_done = 1;
    o->body_received = 0;
    ok = o->listener->vt->get_receive_buffer(o->listener, o->listener_context, &reply);
    func_01EF072C(web_get_heap());
    if (ok != 0) {
        if (reply.capacity < len) {
            assert_fail(str_chttp_cpp, 0x2EC);
        }
        libc_memcpy((void *)reply.buffer, body, len);
        http_connection_on_data(o, reply.f8, reply.buffer, len);
    } else {
        assert_fail(str_chttp_cpp, 0x2F4);
    }
    func_01EF072C(web_get_heap());
    libc_memset(body, 0, len);
    func_01EF072C(web_get_heap());
}

/* Reset the response state and send the request with any pending payload. */
void http_connection_resend_request(Obj *o)
{
    char buf[0x110];
    Req req;

    if (o->socket == NULL || o->host_address == 0 || o->port == NULL) {
        assert_fail(str_chttp_cpp, 0x30C);
    }
    o->is_socket_open = 0;
    o->socket->vt->close(o->socket, 0);
    libc_memset(o->response_buffer, 0, 0x8000);
    o->buffered_size = 0;
    o->body_received = 0;
    o->status_code = 0;
    o->content_length = 0;
    o->idle_frames = 0;
    libc_sprintf((s8 *)buf, (s8 *)http_url_format, o->scheme, o->host, o->port, o->redirect_path);
    req.scheme = o->scheme;
    req.host = o->host;
    req.port = o->port;
    req.path = o->redirect_path;
    req.f14 = 0;
    req.f1C = 0;
    if (o->redirect_has_fields != 0) {
        req.form_fields = o->redirect_fields;
        req.method_name = str_post_2;
        o->vt->start_request(o, &req, o->listener, o->listener_context);
        o->redirect_has_fields = 0;
    } else {
        req.form_fields = NULL;
        req.method_name = str_get_2;
        if (o->listener == NULL) {
            assert_fail(str_chttp_cpp, 0x341);
        } else {
            o->listener->vt->on_redirect(o->listener, o->listener_context, buf);
        }
        o->vt->start_request(o, &req, o->listener, o->listener_context);
    }
}
