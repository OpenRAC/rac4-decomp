/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x3AD8];
    u8 url_history[0x2038];
    s32 f5B10;
} WebPage;

extern u8 str_cpage_cpp[];
extern u8 web_url_authority_marker[];
extern u8 web_url_path_separator[];

extern void assert_fail(void *, s32);
extern u8 *web_request_get_url(s32);
extern s32 libc_strlen(u8 *);
extern void web_copy_string(u8 *, u8 *, s32);
extern s32 web_page_find_link_prefix(WebPage *, u8 *);
extern s32 libc_strncpy(u8 *, u8 *, s32);
extern void *libc_memset(u8 *, s32, s32);
extern u8 *url_history_get_current(void *);
extern s32 web_page_resolve_relative_path(WebPage *, u8 *, u8 *);
extern u8 *libc_strstr(u8 *, u8 *);
extern void web_request_set_url(s32, u8 *);

/* Resolves the address an action names against the page's current address (absolute, host
   relative or relative) and stores the result in the action. */
void web_page_resolve_link(WebPage *page, s32 action) {
    s8 link[0x110];
    u8 url[0x110];
    u8 *text;

    if (action == 0) {
        assert_fail(str_cpage_cpp, 0x78C);
    }

    text = web_request_get_url(action);
    web_copy_string(link, text, libc_strlen(web_request_get_url(action)) + 1);

    if (web_page_find_link_prefix(page, link) != 0) {
        libc_strncpy(url, link, 0x101);
    } else if (link[0] != '/') {
        libc_memset(url, 0, 0x101);
        libc_strncpy(url, url_history_get_current(&page->url_history), 0x101);
        if (web_page_resolve_relative_path(page, url, link) == 0) {
            assert_fail(str_cpage_cpp, 0x7A1);
            return;
        }
    } else {
        libc_memset(url, 0, sizeof(url) - 0xF);
        libc_strncpy(url, url_history_get_current(&page->url_history), sizeof(url) - 0xF);
        text = libc_strstr(libc_strstr(url, web_url_authority_marker) + 2, web_url_path_separator);
        if (text == NULL) {
            assert_fail(str_cpage_cpp, 0x7AD);
        }
        libc_strncpy(text, link, libc_strlen(link));
    }

    if (page->f5B10 != 1) {
        assert_fail(str_cpage_cpp, 0x7B3);
    }
    web_request_set_url(action, url);
}

typedef struct {
    u32 type;
    s32 value;
} Action;

typedef struct {
    u8 pad00[0x14];
    void *owner;
} HandlerContext;

typedef struct {
    u8 pad0[0x18];
    s32 (*matches)(void *, s32);
    void (*unused1C)(void);
    void (*unused20)(void);
    void (*handle)(void *, s32, s32, HandlerContext *, Action *);
} HandlerTable;

typedef struct {
    HandlerTable *vtable;
} Handler;

extern HandlerContext web_element_context;
extern Handler **ui_factory_registry_get_instance(void);
extern void web_page_set_state(void *, s32);

/* Clears the actions from the first to number last. */
static inline void clear_actions(Action *action, s32 last) {
    do {
        last--;
        action->type = 0;
        action->value = 0;
        action++;
    } while (last > -1);
}

/* Give the message to the first handler that accepts it and carry out the actions it asks for. */
void web_page_dispatch_message(u8 *page, s32 message) {
    s32 n = 0;
    Handler **first = ui_factory_registry_get_instance();
    Handler **factories;
    Handler *factory;
    s32 i;

    if (*first == NULL) {
        return;
    }
    factories = first;
    do {
        factory = *factories++;
        if (factory->vtable->matches(factory, message) != 0) {
            Action actions[2];

            clear_actions(actions, 1);

            web_element_context.owner = page;
            factory->vtable->handle(factory, message, *(s32 *)(page + 0x6358) + 8, &web_element_context, actions);
            for (i = 0; i < 2; i++) {
                switch (actions[i].type) {
                case 1:
                    web_page_resolve_link((WebPage *)page, actions[i].value);
                    break;
                case 0:
                    break;
                case 2:
                    web_page_resolve_link((WebPage *)page, actions[i].value);
                    break;
                case 3:
                    web_page_set_state(page, 1);
                    break;
                default:
                    assert_fail(str_cpage_cpp, 0x84E);
                    break;
                }
            }
            return;
        }
        if (++n >= 0x80) {
            break;
        }
    } while (*factories != NULL);
}
