/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Page Page;
typedef struct Provider Provider;

typedef struct {
    u8 pad00[0x2C];
    void (*open)(Provider *, char *);
} ProviderMethods;

struct Provider {
    u8 pad00[0x10];
    ProviderMethods *methods;
};

typedef struct {
    char *scheme;
    char *host;
    u16 *port;
    char *path;
    s32 capacity;
} AddressParts;

typedef struct {
    char *scheme;
    char *host;
    s32 port;
    char *path;
    void *fields;
    s32 option;
    const char *label;
    s32 zero;
} Request;

struct Page {
    u8 pad0000[0x3A40];
    s32 f3A40;
    char scheme[0x10];
    u16 port;
    char host[0x3AD8 - 0x3A56];
    u8 history[0x5B10 - 0x3AD8];
    s32 state;
    u8 pad5B14[0x5B20 - 0x5B14];
    void *request;
    u8 response_sink[0x6360 - 0x5B24];
    void (*main_document_callback)(void);
    void (*alt_document_callback)(void);
    void (*buffered_document_callback)(void);
    s32 f636C;
    s32 body_data;
    s32 body_size;
};

extern const char str_cpage_cpp[], web_url_authority_marker[], web_url_path_separator[];

extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern void *libc_memset(void *, s32, u32);
extern char *libc_strstr(const char *, const char *) __attribute__((pure));
extern s32 web_page_resolve_relative_path(Page *, char *, char *);
extern s32 web_page_find_link_prefix(Page *, char *);
extern s32 web_url_has_static_prefix(Page *, char *);
extern void web_page_set_state(Page *, s32);
extern void web_copy_string(char *, const char *, s32);
extern Provider *web_get_host(void);
extern void url_history_push(void *, char *);
extern char *url_history_get_current(void *);
extern void url_parse_address(char *, AddressParts *);
extern void *urischeme_mgr_get_instance(void);
extern void *urischeme_mgr_start_request(void *, Request *, void *, Page *);
extern void assert_fail(const char *, s32);
extern void web_page_on_svml_page_response(void), web_page_on_svml_message_response(void), web_page_on_xml_message_response(void);

static __inline__ char *current_address(Page *page)
{
    char *current = url_history_get_current(page->history);

    if (current)
        return current;
    return page->host ? page->host : NULL;
}

/* Open an address in a page: hand special schemes to their provider, make others absolute and send the request. */
s32 web_page_load_url(Page *page, char *address, void *fields, s32 option, s32 keep, const char *label)
{
    char path[0x101];
    char full[0x101];
    char base[0x101];
    char *slash;
    const char *current;
    char *opened;

    if (address == NULL)
        assert_fail(str_cpage_cpp, 0x327);
    web_copy_string(full, address, sizeof(full));
    if (web_url_has_static_prefix(page, address)) {
        Provider *provider;
        char *target = libc_strstr(address, web_url_authority_marker) + 2;

        provider = web_get_host();
        provider->methods->open(provider, target);
        return 1;
    }
    if (web_page_find_link_prefix(page, address)) {
        AddressParts parts;
        AddressParts *split = &parts;

        split->scheme = page->scheme;
        split->host = page->host;
        split->port = &page->port;
        split->path = path;
        split->capacity = sizeof(path);
        url_parse_address(address, split);
        opened = address;
    } else if (address[0] != '/') {
        s32 capacity = sizeof(path);

        libc_memset(base, 0, sizeof(base));
        web_copy_string(base, url_history_get_current(page->history), sizeof(base));
        if (!web_page_resolve_relative_path(page, base, full)) {
            assert_fail(str_cpage_cpp, 0x34B);
            return 0;
        }
        {
            AddressParts parts;
            AddressParts *split = &parts;

            split->scheme = page->scheme;
            split->host = page->host;
            split->port = &page->port;
            split->path = path;
            split->capacity = capacity;
            url_parse_address(base, split);
            opened = base;
        }
    } else {
        libc_memset(path, 0, sizeof(path));
        current = current_address(page);
        libc_strncpy(path, current, sizeof(path));
        slash = libc_strstr(libc_strstr(path, web_url_authority_marker) + 2, web_url_path_separator);
        if (slash == NULL)
            assert_fail(str_cpage_cpp, 0x372);
        libc_strncpy(slash, full, libc_strlen(full) + 1);
        opened = path;
        if ((u32)libc_strlen(path) > 0x100)
            assert_fail(str_cpage_cpp, 0x375);
    }
    if (page->state != 0)
        assert_fail(str_cpage_cpp, 0x37E);
    {
        Request request;

        request.scheme = page->scheme;
        request.host = page->host;
        request.port = page->port;
        request.path = path;
        request.fields = fields;
        request.option = option;
        request.label = label;
        request.zero = 0;
        if (page->request != NULL)
            assert_fail(str_cpage_cpp, 0x38B);
        page->request = urischeme_mgr_start_request(urischeme_mgr_get_instance(), &request, page->response_sink, page);
    }
    if (page->request == NULL)
        return 0;
    if (keep)
        url_history_push(page->history, opened);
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
