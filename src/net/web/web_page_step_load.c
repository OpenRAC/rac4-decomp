/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebConnection {
    struct {
        u8 pad0[0x68];
        s32 (*f68)(struct WebConnection *);
        s32 (*f6C)(struct WebConnection *);
    } *methods;
} WebConnection;

typedef struct WebPage {
    u8 pad0[0x3514];
    s32 second_queue_count;
    u8 pad3518[0x3A08 - 0x3518];
    s32 pending_queue_count;
    u8 pad3A0C[0x3A3C - 0x3A0C];
    s32 http_status;
    u32 f3A40;
    u8 pad3A44[0x5B10 - 0x3A44];
    s32 state;
    u8 pad5B14[0x5B24 - 0x5B14];
    u8 response_sink[0x6368 - 0x5B24];
    void (*buffered_document_callback)(s32, s32, s32, struct WebPage *, s32);
    u8 pad636C[4];
    s32 body_data;
    s32 body_size;
} WebPage;

typedef struct {
    WebConnection *connection;
    s32 f4, f8, fC, f10, f14;
} WebElementContext;

extern WebElementContext web_element_context;
extern char str_cpage_cpp[];
extern s32 web_page_start_next_request(WebPage *, s32);
extern void web_page_finish_load(WebPage *);
extern void web_page_set_state(WebPage *, s32);
extern void assert_fail(char *, s32);
extern void http_memory_sink_reset(void *);

/* Takes the page loader one step further: asks the connection for the result of the state it waits in, and
 * at the end of a transfer hands the page to its callback and moves to the next state. */
void web_page_step_load(WebPage *page) {
    switch (page->state) {
    case 12:
        web_element_context.connection->methods->f68(web_element_context.connection);
        break;
    case 6:
        if (web_element_context.connection->methods->f6C(web_element_context.connection) == 1) {
            web_page_set_state(page, 10);
        }
        break;
    case 3:
        if (web_element_context.connection->methods->f6C(web_element_context.connection) == 1) {
            web_page_set_state(page, 0);
        }
        break;
    case 2:
        if (web_element_context.connection->methods->f68(web_element_context.connection) == 1) {
            web_page_set_state(page, 11);
        }
        break;
    case 11:
        switch (page->f3A40) {
        case 0:
        case 1:
            page->buffered_document_callback(page->http_status, page->body_data, page->body_size, page, 1);
            http_memory_sink_reset(page->response_sink);
            web_page_finish_load(page);
            if (page->pending_queue_count == 0 && page->second_queue_count != 0) {
                if (web_page_start_next_request(page, 2) == 1) {
                    web_page_set_state(page, 1);
                } else {
                    web_page_set_state(page, 6);
                }
            } else {
                web_page_set_state(page, 3);
            }
            break;
        case 4:
            page->f3A40 = 1;
            break;
        case 2:
            break;
        case 8:
            assert_fail(str_cpage_cpp, 0x519);
            break;
        case 0xFFFFFFFF:
            assert_fail(str_cpage_cpp, 0x51C);
            break;
        default:
            assert_fail(str_cpage_cpp, 0x51F);
            break;
        }
        break;
    }
}
