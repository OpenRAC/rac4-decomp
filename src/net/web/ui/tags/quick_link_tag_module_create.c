/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void quick_link_tag_init(void *, s32, s32);
extern char str_quick_link_tag_module_cpp[];
/* Factory creation: allocates a 0xC0-byte widget, constructs it from the element and stores it
   through the third argument. */
void quick_link_tag_module_create(s32 arg0, s32 element, void **out_widget, s32 parent, s32 context) {
    void *widget;
    if (parent == 0 || element == 0) {
        assert_fail(str_quick_link_tag_module_cpp, 0x1A);
    }
    widget = ui_widget_alloc(0xC0);
    quick_link_tag_init(widget, element, context);
    *out_widget = widget;
}
