/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Transport Transport;

typedef struct {
    u8 pad0[0x10];
    void (*update)(Transport *);
    s32 (*is_pending)(Transport *);
} TransportMethods;

struct Transport {
    TransportMethods *methods;
};

typedef struct {
    u8 pad0[0x4D0];
    s32 count;
} Forward;

typedef struct {
    u8 pad0[0x1A78];
    s32 first_queue_count;
    u8 pad1A7C[0x3514 - 0x1A7C];
    s32 second_queue_count;
    u8 pad3518[0x3538 - 0x3518];
    Forward pending_queue;
    u8 pad3A0C[0x5B10 - 0x3A0C];
    s32 state;
    u8 pad5B14[0x5B20 - 0x5B14];
    Transport *request;
    u8 pad5B24[0x6370 - 0x5B24];
    s32 body_data;
    s32 body_size;
} Page;

extern char str_cpage_cpp[];
extern s32 rt_socket_update(void);
extern void web_page_reset(Page *, s32);
extern s32 web_page_start_next_request(Page *, s32);
extern s32 web_page_handle_response(Page *, s32 *, s32 *);
extern void web_page_set_state(Page *, s32);
extern void *web_page_get_element(void *, s32);
extern s32 web_get_error(void);
extern s32 web_get_heap(void);
extern s32 func_01EF072C(s32);
extern void assert_fail(char *, s32);

static __inline__ s32 busy(Forward *f) {
    return f->count;
}
/* Whether a request is waiting. */
static inline s32 is_waiting(Page *page)
{
    return page->first_queue_count != 0;
}

/* Runs the page loader once: lets the transport work, acts on the state the page is in and
   returns the new state, or -1 when there is a network error. */
s32 web_page_update(Page *page) {
    s32 state;
    s32 data;
    s32 length;

    rt_socket_update();
    state = page->state;
    if (web_get_error() != 0) {
        web_page_set_state(page, -1);
        return -1;
    }
    func_01EF072C(web_get_heap());
    if (page->request != NULL) {
        page->request->methods->update(page->request);
    }
    func_01EF072C(web_get_heap());
    switch (state) {
    case -1:
    case 0:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
        break;
    case 1:
        web_page_reset(page, 1);
        if (page->request == NULL) {
            assert_fail(str_cpage_cpp, 0x169);
        }
        if (page->request->methods->is_pending(page->request) == 0) {
            web_page_handle_response(page, &page->body_data, &page->body_size);
            if (web_page_get_element(page, 0) != NULL) {
                if (busy(&page->pending_queue) == 0 && is_waiting(page)) {
                    if (web_page_start_next_request(page, 1) != 1) {
                        web_page_set_state(page, 9);
                    }
                }
            } else if (busy(&page->pending_queue) == 0 && is_waiting(page)) {
                if (web_page_start_next_request(page, 1) != 1) {
                    web_page_set_state(page, 8);
                }
            } else if (page->body_data == 0) {
                web_page_set_state(page, 0);
            }
        }
        break;
    case 10:
        if (page->request->methods->is_pending(page->request) == 0) {
            web_page_handle_response(page, &data, &length);
            if (page->pending_queue.count == 0 && page->second_queue_count != 0) {
                if (web_page_start_next_request(page, 2) == 1) {
                    web_page_set_state(page, 1);
                }
            } else {
                web_page_set_state(page, 0);
            }
        }
        break;
    case 6:
        if (page->request->methods->is_pending(page->request) == 0) {
            web_page_handle_response(page, &data, &length);
            if (page->pending_queue.count == 0 && page->second_queue_count != 0) {
                if (web_page_start_next_request(page, 2) == 1) {
                    web_page_set_state(page, 1);
                }
            } else {
                web_page_set_state(page, 3);
            }
        }
        break;
    case 9:
        if (page->request->methods->is_pending(page->request) == 0) {
            web_page_handle_response(page, &data, &length);
            if (page->pending_queue.count == 0 && is_waiting(page)) {
                if (web_page_start_next_request(page, 1) == 1) {
                    web_page_set_state(page, 1);
                }
            } else {
                web_page_set_state(page, 2);
            }
        }
        break;
    case 8:
        if (page->request->methods->is_pending(page->request) == 0) {
            web_page_handle_response(page, &data, &length);
            if (state == page->state && (page->pending_queue.count != 0 || page->first_queue_count == 0)) {
                web_page_set_state(page, 11);
            } else if (web_page_start_next_request(page, 1) == 1) {
                web_page_set_state(page, 1);
            }
        }
        break;
    default:
        assert_fail(str_cpage_cpp, 0x212);
        break;
    }
    if (web_get_error() != 0) {
        web_page_set_state(page, -1);
    }
    return page->state;
}
