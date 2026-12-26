/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Sub Sub;
typedef struct {
    char _p0[0x34];
    void (*close)(Sub *, s32);
} SubVt;
struct Sub { char _p0[8]; SubVt *vt; };

typedef struct Listener Listener;
typedef struct {
    char _p0[8];
    void (*on_request_start)(Listener *, s32);
} ListenerVt;
struct Listener { ListenerVt *vt; };

typedef struct {
    char *scheme;
    char *host;
    s32 port;
    char *path;
    void *form_fields;
    s32 f14;
    char *method_name;
} Config;

typedef struct {
    void *vt;
    char _p4[4];
    char scheme[0x10];
    s32 is_socket_open;
    s32 host_address;
    Sub *socket;
    s32 port;
    s32 buffered_size;
    char _p2C[0x10C];
    s32 heap;
    char form_fields[0x404];
    char request_timer[0x10];
    char path[0x104];
    s32 f654;
    char host[0x8040];
    s32 headers_done;
    char _p869C[8];
    char method_name[0x418];
    Listener *listener;
    s32 listener_context;
} Obj;

extern char str_chttp_cpp[];
extern void assert_fail(char *, s32);
extern u32 libc_strlen(char *);
extern char *web_copy_string(char *dst, char *src, u32 size);
extern void libc_strcpy(char *, char *);
extern s32 web_string_size_with_terminator(char *);
extern void string_pair_list_append(void *, void *, s32);
extern void string_pair_list_clear(void *, s32);
extern s32 http_connection_begin_resolve(s32);
extern void timer_reset(void *);
extern void timer_start(void *);

/* Checks the config, copies its names into obj, stops a pending sub-call and notifies the listener. */
s32 http_connection_start_request(Obj *obj, Config *cfg, Listener *l, s32 arg3)
{
    if (cfg->path == 0 || libc_strlen(cfg->path) > 0x100) {
        assert_fail(str_chttp_cpp, 0xB8);
    }
    if (cfg->host == 0) {
        assert_fail(str_chttp_cpp, 0xB9);
    }
    if (obj->heap == 0) {
        assert_fail(str_chttp_cpp, 0xBB);
    }
    if (libc_strlen(cfg->scheme) >= 0xF) {
        assert_fail(str_chttp_cpp, 0xBC);
    }
    web_copy_string(obj->method_name, cfg->method_name, 5);
    if (obj->socket == 0) {
        return 0;
    }
    if (obj->heap == 0) {
        assert_fail(str_chttp_cpp, 0xC7);
    }
    if (libc_strlen(cfg->scheme) >= 0xF) {
        assert_fail(str_chttp_cpp, 0xC8);
    }
    if (l == 0) {
        assert_fail(str_chttp_cpp, 0xC9);
    }
    obj->listener = l;
    obj->listener_context = arg3;
    obj->buffered_size = 0;
    obj->headers_done = 0;
    if (obj->host_address != 0) {
        obj->host_address = 0;
        if (obj->is_socket_open != 0) {
            obj->socket->vt->close(obj->socket, 0);
            obj->is_socket_open = 0;
        }
    }
    obj->port = cfg->port;
    libc_strcpy(obj->scheme, cfg->scheme);
    web_copy_string(obj->path, cfg->path, web_string_size_with_terminator(cfg->path));
    if (cfg->form_fields != 0) {
        string_pair_list_append(obj->form_fields, cfg->form_fields, 0);
        string_pair_list_clear(cfg->form_fields, 0);
    }
    obj->f654 = cfg->f14;
    web_copy_string(obj->host, cfg->host, web_string_size_with_terminator(cfg->host));
    http_connection_begin_resolve((s32)obj);
    timer_reset(obj->request_timer);
    timer_start(obj->request_timer);
    obj->listener->vt->on_request_start(obj->listener, obj->listener_context);
    return 1;
}
