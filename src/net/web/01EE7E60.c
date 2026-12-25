/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_element_context[5];
extern s32 func_01EEE39C(void);
extern s32 func_01EEE1FC(void);
extern s32 web_get_heap(void);
extern s32 func_01EEE45C(void);
extern s32 func_01EEE2DC(void);
extern s32 func_01EEE3FC(void);
extern s32 func_01EEE27C(void);
extern s32 func_01EEE19C(void);
extern s32 func_01EEE4BC(void);
extern s32 func_01EEE33C(void);
typedef struct { char _p0[0x3A2C]; s32 f3A2C; } WebPage;
/* Publishes the interface objects the page should use (renderer, input, heap and two others):
   the first set when the flag at 0x3A2C is set, otherwise the second. */
void func_01EE7E60(WebPage *page) {
    if (page->f3A2C) {
        web_element_context[3] = func_01EEE39C();
        web_element_context[0] = func_01EEE1FC();
        web_element_context[2] = web_get_heap();
        web_element_context[4] = func_01EEE45C();
        web_element_context[1] = func_01EEE2DC();
    } else {
        web_element_context[3] = func_01EEE3FC();
        web_element_context[0] = func_01EEE27C();
        web_element_context[2] = func_01EEE19C();
        web_element_context[4] = func_01EEE4BC();
        web_element_context[1] = func_01EEE33C();
    }
}
