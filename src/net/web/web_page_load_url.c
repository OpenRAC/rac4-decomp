/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char *scheme;
    u8 *host;
    u16 *port;
    char *path;
    s32 capacity;
} Parse;

typedef struct {
    char *scheme;
    char *host;
    s32 port;
    char *path;
    s32 first;
    s32 second;
    char *label;
    s32 zero;
} Request;

typedef struct Client Client;
typedef struct {
    u8 pad0[0x2C];
    void (*open)(Client *, char *);
} ClientOps;
struct Client {
    u8 pad0[0x10];
    ClientOps *ops;
};

typedef struct {
    u8 pad0[0x3A40];
    s32 f3A40;
    char scheme[0x10];
    u16 port;
    char host[0x82];
    u8 history[0x2038];
    s32 state;
    u8 pad5B14[0xC];
    void *request;
    u8 response_sink[0x83C];
    void (*main_document_callback)(s32, s32, s32, s32, s32);
    void (*alt_document_callback)(s32, s32, s32, s32);
    void (*buffered_document_callback)(s32, s32, s32, s32, s32);
    s32 f636C;
    s32 body_data;
    s32 body_size;
} Page;

extern char str_cpage_cpp[];
extern char web_url_authority_marker[];
extern char web_url_path_separator[];
extern char *libc_strstr(char *, char *) __attribute__((pure));
extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *) __attribute__((pure));
extern char *libc_strncpy(char *, char *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_url_has_static_prefix(Page *, char *);
extern s32 web_page_find_link_prefix(Page *, char *);
extern Client *web_get_host(void);
extern s32 web_page_resolve_relative_path(Page *, char *, char *);
extern void url_parse_address(char *, Parse *);
extern char *url_history_get_current(void *);
extern void url_history_push(void *, char *);
extern void *urischeme_mgr_get_instance(void);
extern void *urischeme_mgr_start_request(void *, Request *, void *, Page *);
extern void web_page_on_svml_message_response(s32, s32, s32, s32, s32);
extern void web_page_on_svml_page_response(s32, s32, s32, s32, s32);
extern void web_page_on_xml_message_response(s32, s32, s32, s32);
extern void web_page_set_state(Page *, s32);
extern void assert_fail(const char *, s32);

/* Starts loading an address in a page: hands a script link to its client, else splits the address and queues the request. */
s32 web_page_load_url(Page *page, char *source, s32 first, s32 second, s32 keep, char *label) {
    char path[0x101];
    char input[0x101];
    char base[0x101];
    Parse parsed;
    Parse relative;
    Request request;
    char *address;
    s32 size;
    char *current;
    char *sep;
    char *slash;
    char *name;
    char *rest;
    Client *client;

    if (source == NULL) {
        assert_fail(str_cpage_cpp, 0x327);
    }
    web_copy_string(input, source, 0x101);
    if (web_url_has_static_prefix(page, source) != 0) {
        sep = libc_strstr(source, web_url_authority_marker);
        rest = sep + 2;
        client = web_get_host();
        client->ops->open(client, rest);
        return 1;
    }
    if (web_page_find_link_prefix(page, source) != 0) {
        address = source;
        {
            Parse *out = &parsed;
            u8 *host;

            out->scheme = page->scheme;
            host = (u8 *)page->host;
            out->port = &page->port;
            out->host = host;
            out->path = path;
            out->capacity = 0x101;
            url_parse_address(address, out);
        }
    } else if (source[0] != '/') {
        size = 0x101;
        libc_memset(base, 0, 0x101);
        web_copy_string(base, url_history_get_current(page->history), 0x101);
        if (web_page_resolve_relative_path(page, base, input) == 0) {
            assert_fail(str_cpage_cpp, 0x34B);
            return 0;
        }
        address = base;
        {
            Parse *out = &relative;

            out->scheme = page->scheme;
            out->host = (u8 *)page->host;
            out->port = &page->port;
            out->path = path;
            out->capacity = size;
            url_parse_address(address, out);
        }
    } else {
        libc_memset(path, 0, 0x101);
        name = url_history_get_current(page->history);
        if (name != NULL) {
            current = name;
        } else {
            if (page->host != NULL) {
                current = page->host;
            } else {
                current = NULL;
            }
        }
        libc_strncpy(path, current, 0x101);
        slash = libc_strstr(path, web_url_authority_marker);
        slash = libc_strstr(slash + 2, web_url_path_separator);
        if (slash == NULL) {
            assert_fail(str_cpage_cpp, 0x372);
        }
        libc_strncpy(slash, input, libc_strlen(input) + 1);
        address = path;
        if (libc_strlen(path) >= 0x101U) {
            assert_fail(str_cpage_cpp, 0x375);
        }
    }
    if (page->state != 0) {
        assert_fail(str_cpage_cpp, 0x37E);
    }
    {
        request.scheme = page->scheme;
        request.host = page->host;
        request.port = page->port;
        request.first = first;
        request.second = second;
        request.label = label;
        request.path = path;
        request.zero = 0;
        if (page->request != 0) {
            assert_fail(str_cpage_cpp, 0x38B);
        }
        page->request = urischeme_mgr_start_request(urischeme_mgr_get_instance(), &request, page->response_sink, page);
        if (page->request == 0) {
            return 0;
        }
    }
    if (keep != 0) {
        url_history_push(page->history, address);
    }
    page->main_document_callback = web_page_on_svml_message_response;
    page->buffered_document_callback = web_page_on_svml_page_response;
    page->alt_document_callback = web_page_on_xml_message_response;
    page->f636C = 0;
    page->body_data = 0;
    page->body_size = 0;
    page->f3A40 = 0;
    web_page_set_state(page, 1);
    return 1;
}
