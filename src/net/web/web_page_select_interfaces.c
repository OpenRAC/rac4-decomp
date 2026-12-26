/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_element_context[5];
extern s32 web_get_sound(void);
extern s32 web_get_renderer(void);
extern s32 web_get_heap(void);
extern s32 web_get_host(void);
extern s32 web_get_input(void);
extern s32 web_get_alt_sound(void);
extern s32 web_get_alt_renderer(void);
extern s32 web_get_alt_heap(void);
extern s32 web_get_alt_host(void);
extern s32 web_get_alt_input(void);
typedef struct { char _p0[0x3A2C]; s32 f3A2C; } WebPage;
/* Publishes the interface objects the page should use (renderer, input, heap and two others):
   the first set when the flag at 0x3A2C is set, otherwise the second. */
void web_page_select_interfaces(WebPage *page) {
    if (page->f3A2C) {
        web_element_context[3] = web_get_sound();
        web_element_context[0] = web_get_renderer();
        web_element_context[2] = web_get_heap();
        web_element_context[4] = web_get_host();
        web_element_context[1] = web_get_input();
    } else {
        web_element_context[3] = web_get_alt_sound();
        web_element_context[0] = web_get_alt_renderer();
        web_element_context[2] = web_get_alt_heap();
        web_element_context[4] = web_get_alt_host();
        web_element_context[1] = web_get_alt_input();
    }
}
