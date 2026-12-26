/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Socket Socket;

typedef struct {
    u8 pad0[0x20];
    void (*format_address)(Socket *, s32, char *, s32);
} SocketVt;

struct Socket {
    u8 pad0[8];
    SocketVt *vt;
};

typedef struct {
    u8 pad0[0x1C];
    s32 address;
    Socket *socket;
    u8 pad24[0x138 - 0x24];
    s32 heap;
    char body[1];
} Request;

typedef struct {
    s32 f0;
    char f4[0x44];
    s32 f48;
} Account;

typedef struct {
    u8 pad0[0x2C];
    Account account;
} Session;

typedef struct {
    char *user, *name, *key, *extra;
} Fields;

extern char str_chttp_cpp[];
extern char http_request_line_format[];
extern char http_svo_version_header_format[];
extern char http_svo_client_version[];
extern char D_0019B918[];
extern char D_0019B930[];
extern char D_0019B948[];
extern char http_svo_mac_login_header_format[];
extern char http_svo_mac_header_format[];
extern char http_content_length_body_format[];
extern char http_request_end_line[];
extern void libc_memset(void *, s32, s32);
extern char *libc_strchr(char *, s32);
extern s32 libc_strlen(const char *) __attribute__((pure));
extern void http_digest_hash_request(Request *, char *, char *, char *, char *);
extern void http_digest_hash_credentials(Request *, char *, char *, char *, char *);
extern s32 web_copy_string(char *, char *, s32);
extern s32 web_format_string_bounded(char *, s32, char *, ...);
extern Session *web_get_manager(void);
extern void web_manager_get_credentials(Session *, char **, char **, char **, char **);
extern void *cookie_jar_get_instance(s32);
extern s32 cookie_jar_format_header(void *, char *, s32);
extern s32 string_pair_list_write_query(void *, char *, s32);
extern s32 string_pair_list_has_entries(void *);
extern void assert_fail(char *, s32);

/* Writes the whole request with its header lines, digest and body text, and returns its length. */
s32 http_request_write_text(Request *request, char *method, char *out, s32 kind, s32 size, char *path) {
    char host[0x80];
    char body[0x1800];
    char digest[0x30];
    Fields fields;
    Session *session;
    Account *account;
    char *p;
    s32 has_body;

    if (out == NULL || method == NULL) {
        assert_fail(str_chttp_cpp, 0x11C);
    }
    request->socket->vt->format_address(request->socket, request->address, host, 0x80);
    p = out + web_format_string_bounded(out, size, http_request_line_format, path, method, host);
    if (cookie_jar_format_header(cookie_jar_get_instance(request->heap), p, 0x1C00 - (p - out)) == 0) {
        assert_fail(str_chttp_cpp, 0x128);
    }
    libc_memset(body, 0, 0x1800);
    has_body = string_pair_list_has_entries(request->body);
    if (has_body != 0) {
        if (string_pair_list_write_query(request->body, body, 0x1800) == 0) {
            assert_fail(str_chttp_cpp, 0x131);
        }
    }
    if (kind == 1) {
        fields.user = NULL;
        fields.name = NULL;
        fields.key = NULL;
        fields.extra = NULL;
        web_manager_get_credentials(web_get_manager(), &fields.user, &fields.name, &fields.extra, &fields.key);
        http_digest_hash_credentials(request, fields.user, fields.name, fields.key, digest);
    } else {
        http_digest_hash_request(request, method, p, body, digest);
    }
    p = libc_strchr(p, 0);
    if (p == NULL) {
        assert_fail(str_chttp_cpp, 0x14E);
    }
    p += web_format_string_bounded(p, 0x1C00 - (p - out), http_svo_version_header_format, http_svo_client_version);
    session = web_get_manager();
    account = &session->account;
    p += web_format_string_bounded(p, 0x1C00 - (p - out), D_0019B918, account->f0);
    p += web_format_string_bounded(p, 0x1C00 - (p - out), D_0019B930, account->f4);
    p += web_format_string_bounded(p, 0x1C00 - (p - out), D_0019B948, account->f48);
    if (kind == 1) {
        p += web_format_string_bounded(p, 0x1C00 - (p - out), http_svo_mac_login_header_format, digest);
    } else {
        p += web_format_string_bounded(p, 0x1C00 - (p - out), http_svo_mac_header_format, digest);
    }
    if (has_body != 0 && body[0] != 0) {
        p += web_format_string_bounded(p, 0x1C00 - (p - out), http_content_length_body_format, libc_strlen(body), body);
    }
    web_copy_string(p, http_request_end_line, 0x1C00 - (p - out));
    p += 2;
    return p - out;
}
