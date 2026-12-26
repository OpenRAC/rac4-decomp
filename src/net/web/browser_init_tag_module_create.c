/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void browser_init_tag_construct(void *, s32, s32);
extern char str_browser_init_tag_module_cpp[];
/* Creates a 0xB4-byte widget from an XML element and returns it through `out_widget`. */
void browser_init_tag_module_create(s32 arg0, s32 node, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (node == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(str_browser_init_tag_module_cpp, 0x1B);
    }
    widget = ui_widget_alloc(0xB4);
    browser_init_tag_construct(widget, node, arg4);
    *out_widget = widget;
}
