/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 size;
    s32 pad4;
    void *data;
    u8 padC[0xC];
} Pool;

typedef struct {
    u8 pad0[4];
    char file_name[0x20];
    char scheme[0x10];
    char server_host[0x80];
    u16 port;
    u8 pad_B6[2];
    u8 http_connection[0x8B7C - 0xB8];
    s32 state;
    s32 request_active;
    u8 pad8B84[0x8B90 - 0x8B84];
    Pool pools[2];
    u8 pad8BC0[4];
    u8 timer[0x10];
    char f8BD4[0x101];
} NetDownload;

typedef struct {
    char *scheme;
    char *host;
    u16 *port;
    char *path;
    s32 path_size;
} UrlTarget;

typedef struct {
    char *protocol;
    char *host;
    s32 port;
    char *path;
    s32 f10;
    s32 f14;
    char *method;
    s32 f1C;
} HttpRequestConfig;

extern char str_svdownload_manager_cpp[];
extern char str_http_3[];
extern char str_get_4[];

extern void assert_fail(char *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern void timer_reset(void *);
extern void timer_start(void *);
extern s32 libc_strlen(const char *);
extern s32 url_has_scheme(const char *);
extern void url_parse_address(const char *, UrlTarget *);
extern s32 web_get_heap(void);
extern void *heap_alloc(s32, s32, s32, s32, char *);
extern s32 http_connection_start_request(void *, HttpRequestConfig *, NetDownload *, NetDownload *);
extern void net_download_set_state(void *, s32);

/* Copies the part of url behind its last slash, at most 32 bytes, into host. */
static __inline__ void last_part(const char *url, char *host) {
    s32 length;
    s32 end;
    s32 i;

    length = libc_strlen(url);
    end = length;
    for (i = 0; i < length; i++) {
        const char *p = url + end;

        if (*p == '/' || end == 0) {
            web_copy_string(host, p + 1, 0x20);
            break;
        }
        end--;
    }
}

/* Opens the session on the address url and returns 1, or 0 when the address or the connection fails. */
s32 net_download_open(NetDownload *session, const char *url, s32 arg2, s32 arg3, const char *agent) {
    char path[0x101];
    char copy[0x101];
    UrlTarget parts;
    HttpRequestConfig config;
    char host[0x20];
    s32 i;

    if (url == NULL) {
        assert_fail(str_svdownload_manager_cpp, 0x146);
    }
    if (session->request_active != 0) {
        assert_fail(str_svdownload_manager_cpp, 0x147);
    }
    web_copy_string(session->f8BD4, agent, 0x101);
    timer_reset(session->timer);
    timer_start(session->timer);
    web_copy_string(copy, url, libc_strlen(url) + 1);
    if (url_has_scheme(url)) {
        {
            UrlTarget *out = &parts;

            out->scheme = session->scheme;
            out->host = session->server_host;
            out->port = &session->port;
            out->path = path;
            out->path_size = 0x101;
            url_parse_address(url, out);
        }
    } else {
        assert_fail(str_svdownload_manager_cpp, 0x161);
        return 0;
    }
    if (session->state != 0) {
        assert_fail(str_svdownload_manager_cpp, 0x16B);
    }
    for (i = 0; i < 2; i++) {
        if (session->pools[i].data != NULL) {
            assert_fail(str_svdownload_manager_cpp, 0x170);
        }
        session->pools[i].data = heap_alloc(web_get_heap(), session->pools[i].size, 4, 0x171, str_svdownload_manager_cpp);
        if (session->pools[i].data == NULL) {
            assert_fail(str_svdownload_manager_cpp, 0x172);
        }
    }
    config.protocol = str_http_3;
    config.host = session->server_host;
    config.port = session->port;
    config.path = path;
    config.f10 = arg2;
    config.f14 = arg3;
    config.method = str_get_4;
    config.f1C = 0;
    if (http_connection_start_request(session->http_connection, &config, session, session) == 0) {
        assert_fail(str_svdownload_manager_cpp, 0x185);
        return 0;
    }
    last_part(url, host);
    web_copy_string(session->file_name, host, 0x20);
    net_download_set_state(session, 1);
    session->request_active = 1;
    return 1;
}
