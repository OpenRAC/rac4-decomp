/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void *web_page_get_element(void *arg0, s32 arg1);
extern s32 ui_widget_is_visible(void *arg0);

/* Walks up to 256 entries and runs a virtual call on those that pass a check. */
void web_page_draw_elements(void *arg0, s32 arg1) {
    s32 i;
    void *obj;

    if (*(s32 *)((u8 *)arg0 + 0x3A30) != 0) {
        if (arg1 != 0) {
            for (i = 0; i < 0x100; i++) {
                if (web_page_get_element(arg0, i) == 0) {
                    break;
                }
                if (ui_widget_is_visible(web_page_get_element(arg0, i)) != 0) {
                    obj = web_page_get_element(arg0, i);
                    (*(void (**)(void *))(*(s32 *)((u8 *)obj + 0xB0) + 0x10))(obj);
                }
            }
        }
    }
}
