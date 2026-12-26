/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 web_page_load_url();
extern s32 web_page_is_idle(void *arg0);
extern s32 web_page_update_text_input(u8 *arg0);
extern s32 web_page_update_text_area(u8 *arg0);
extern s32 web_page_check_refresh(u8 *arg0);
extern s32 web_page_close(u8 *arg0);
extern void *web_page_get_element(void *arg0, s32 arg1);
extern u8 *web_get_manager(void);
extern u8 *web_get_input(void);
extern u8 *web_get_alt_input(void);
extern char *web_get_prefixed_element_value();
extern void url_history_push();
extern s32 url_history_back();
extern s32 url_history_get_current();
extern void ui_widget_handle_input(u8 *arg0);
extern char str_get[];
extern char str_page_id_home_page[];

/* Updates every element of the page, then handles input, refresh timer and pending requests.
   Returns 0 when an element or a history step stops the frame. */
s32 web_page_update_elements(u8 *page) {
    s32 keep_going;
    s32 i;
    u8 *element;
    u8 *s;
    char *q;

    keep_going = 1;
    if (web_page_is_idle(page) != 0) {
        i = 0;
        while (i < 0x100 && web_page_get_element(page, i) != NULL && keep_going != 0) {
            element = web_page_get_element(page, i);
            i++;
            ui_widget_handle_input(element);
            keep_going = (*(s32 (**)(u8 *, u8 *))(*(u8 **)(element + 0xB0) + 0xC))(element, page);
        }
        if (keep_going != 0) {
            if (*(s32 *)(page + 0x3A2C) == 0) {
                element = web_get_input();
            } else {
                element = web_get_alt_input();
            }
            if ((*(s32 (**)(u8 *))(*(u8 **)(element + 0xD8) + 0x38))(element) != 0
                && *(s32 *)(web_get_manager() + 0x24) == 0
                && *(s32 *)(web_get_manager() + 0x28) == 0) {
                s = page + 0x3AD8;
                i = url_history_get_current(s);
                if (url_history_back(s) == 0 && *(s32 *)(page + 0x3A2C) != 0) {
                    web_page_close(page);
                    return 0;
                }
                q = web_get_prefixed_element_value(web_get_manager());
                if (q == NULL || libc_strcmp(q, str_page_id_home_page) != 0) {
                    if (web_page_load_url(page, url_history_get_current(s), 0, 0, 0, str_get) == 0) {
                        url_history_push(s, i);
                    }
                }
            } else {
                if ((*(s32 (**)(u8 *))(*(u8 **)(element + 0xD8) + 0x3C))(element) != 0 || web_page_check_refresh(page) != 0) {
                    web_page_load_url(page, url_history_get_current(page + 0x3AD8), 0, 0, 0, str_get);
                }
            }
            web_page_update_text_input(page);
            web_page_update_text_area(page);
        }
    }
    return keep_going;
}
