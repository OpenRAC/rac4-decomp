/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void rectangle_tag_init(void *, s32, s32);
extern char str_rectangle_tag_module_cpp[];
/* Factory creation: allocates a 0xD0-byte widget, constructs it from the element and stores it
   through the third argument. */
void rectangle_tag_module_create(s32 arg0, s32 element, void **out_widget, s32 parent, s32 context) {
    void *widget;
    if (element == 0 || parent == 0) {
        assert_fail(str_rectangle_tag_module_cpp, 0x1B);
    }
    widget = ui_widget_alloc(0xD0);
    rectangle_tag_init(widget, element, context);
    *out_widget = widget;
}
