/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void submit_input_tag_init(void *, s32, s32, s32);
extern char str_submit_input_tag_module_cpp[];
/* Allocates a 344-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void submit_input_tag_module_create(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg3 == 0 || arg1 == 0) {
        assert_fail(str_submit_input_tag_module_cpp, 0x1F);
    }
    widget = ui_widget_alloc(0x158);
    submit_input_tag_init(widget, arg1, arg3, arg4);
    *out_widget = widget;
}
