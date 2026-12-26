/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void hidden_input_tag_init(void *, s32, s32, s32);
extern char str_hidden_input_tag_module_cpp[];
/* Allocates a 444-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void hidden_input_tag_module_create(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg1 == 0 || arg3 == 0) {
        assert_fail(str_hidden_input_tag_module_cpp, 0x1F);
    }
    widget = ui_widget_alloc(0x1BC);
    hidden_input_tag_init(widget, arg1, arg3, arg4);
    *out_widget = widget;
}
