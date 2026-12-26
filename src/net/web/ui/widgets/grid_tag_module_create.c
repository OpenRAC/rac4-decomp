/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void ui_table_init(void *, s32, s32);
extern char str_grid_tag_module_cpp[];
/* Allocates a 388-byte widget object, constructs it and returns it through out_widget; probably one
   widget factory's create step. Does nothing when a required argument is null. */
void grid_tag_module_create(s32 arg0, s32 arg1, void **out_widget, s32 arg3, s32 arg4) {
    void *widget;
    if (arg1 == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(str_grid_tag_module_cpp, 0x1B);
    }
    widget = ui_widget_alloc(0x184);
    ui_table_init(widget, arg1, arg4);
    *out_widget = widget;
}
