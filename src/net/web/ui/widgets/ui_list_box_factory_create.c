/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void ui_list_box_init(void *, s32, s32);
extern char str_generic_list_box_tag_module_cpp[];
/* Creates a list box from an XML element and returns it through `out_widget`. */
void ui_list_box_factory_create(s32 arg0, s32 node, void **out_widget, s32 arg3, s32 arg4) {
    void *list;
    if (arg3 == 0 || node == 0) {
        assert_fail(str_generic_list_box_tag_module_cpp, 0x1A);
    }
    list = ui_widget_alloc(0xE4);
    ui_list_box_init(list, node, arg4);
    *out_widget = list;
}
