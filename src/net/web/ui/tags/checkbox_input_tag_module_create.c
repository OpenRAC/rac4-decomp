/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void checkbox_input_tag_init(void *, s32, s32, s32);
extern char str_checkbox_input_tag_module_cpp[];
/* Allocates a 0x194-byte checkbox input tag, builds it from the node and returns it through the
   third argument; asserts that the required arguments are given. */
void checkbox_input_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 forms, s32 arg4) {
    void *tag;
    if (node == 0 || forms == 0) {
        assert_fail(str_checkbox_input_tag_module_cpp, 0x1F);
    }
    tag = ui_widget_alloc(0x194);
    checkbox_input_tag_init(tag, node, forms, arg4);
    *out_tag = tag;
}
